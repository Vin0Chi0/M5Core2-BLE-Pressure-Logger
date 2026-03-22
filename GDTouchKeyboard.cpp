// Copyright (c) GWENDESIGN. All rights reserved.
// Licensed under the MIT license. See LICENSE file in the project root for full license information.

#include "GDTouchKeyboard.h"
#include "Fonts/EVA_20px.h" //字形
#include "Fonts/EVA_11px.h" //''


#define KEYBOARD_X (2)
#define KEYBOARD_Y (126)

#define KEY_W (45)
#define KEY_H (50)

#define COLS (7)
#define ROWS (2)

#define COLOR_OCHER (0xC460)

const char keymap[ROWS][COLS] =
{
	{'0', '1', '2', '3', '4', '5', '6'},
	{'7', '8', '9', ' ', '\002', '\003', ' '}
};

Button *_button_list[ROWS][COLS];
String _input_text = "";
String _old_input_text = "";
bool _keyboard_done = false;
uint32_t _cursor_last;
bool _cursor_state = false;
ButtonColors _bc_on = {BLUE, GREEN, COLOR_OCHER};
ButtonColors _bc_off = {BLACK, GREEN, COLOR_OCHER};

static void _updateInputText(void);
static void _initKeyboard(String text = "");
static void _deinitKeyboard(void);
static void _buttonEvent(Event& e);
static void _drawKeyboard(void);

GDTouchKeyboard::GDTouchKeyboard()
{
}

GDTouchKeyboard::~GDTouchKeyboard()
{
}

String GDTouchKeyboard::run(String text)
{
  _initKeyboard(text);
  _drawKeyboard();
  _keyboard_done = false;
  while(_keyboard_done == false)
  {
    M5.update();

    // Blinking cursor
    if(millis() > _cursor_last)
    {
      _cursor_last = millis() + 500;
      _cursor_state = !_cursor_state;
      _updateInputText();
    }
  }
  _deinitKeyboard();
  delay(150);
  return _input_text;
}

static void _updateInputText()
{
  int oitw = M5.Lcd.textWidth(_old_input_text);
  int itw = M5.Lcd.textWidth(_input_text);

  // Hack to work around incorrect width returned by textWidth()
  //  when space char is at the end of input text
  if(_input_text.endsWith(" ") != 0)
  {
    itw += 14;
  }

  M5.Lcd.setFreeFont(&EVA_20px);
  if(_old_input_text != _input_text)
  {
    _old_input_text = _input_text;
    M5.Lcd.fillRect(0, 0, max(oitw, itw) + 40, KEYBOARD_Y - 1, TFT_BLACK);
    M5.Lcd.drawString(_input_text, 0, 60);
  }
  else
  {
    if(_cursor_state == true)
    {
      M5.Lcd.fillRect(itw + 2, 50, 12, 24, COLOR_OCHER);
    }
    else
    {
      M5.Lcd.fillRect(itw + 2, 50, 12, 24, TFT_BLACK);
    }
  }
}

static void _initKeyboard(String text)
{
  M5.Lcd.fillScreen(TFT_BLACK);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(TFT_GREEN, TFT_BLACK);
  M5.Lcd.setFreeFont(&EVA_20px);
  M5.Lcd.setTextDatum(TC_DATUM);

  for(int r = 0; r < ROWS; r++)
  {
    for(int c = 0; c < COLS; c++)
    {
      _button_list[r][c] = new Button(0, 0, 0, 0, false, "", _bc_off, _bc_on);
      _button_list[r][c]->setTextSize(1);
    }
  }

  M5.Buttons.addHandler(_buttonEvent, E_TOUCH);

  _input_text = text;
}

static void _deinitKeyboard()
{
  M5.Buttons.delHandlers(_buttonEvent, nullptr, nullptr);

  for(int r = 0; r < ROWS; r++)
  {
    for(int c = 0; c < COLS; c++)
    {
      _button_list[r][c] = nullptr;
      delete _button_list[r][c];
    }
  }
}

static void _drawKeyboard()
{
  int x, y;

  for(int r = 0; r < ROWS; r++)
  {
    for(int c = 0; c < COLS; c++)
    {
      x = (KEYBOARD_X + (c * KEY_W));
      y = (KEYBOARD_Y + (r * KEY_H));
      _button_list[r][c]->set(x, y, KEY_W, KEY_H);

      String key;
      char ch = keymap[r][c];

      if(ch == '\002')  // delete
      {
        _button_list[r][c]->setFreeFont(&EVA_11px);
        key = "del";
      }
      else if(ch == '\003')  // next
      {
        _button_list[r][c]->setFreeFont(&EVA_11px);
        key = "next";
      }
      else
      {
        _button_list[r][c]->setFreeFont(&EVA_20px);
        key = String(ch);
      }
      _button_list[r][c]->setLabel(key.c_str());
      _button_list[r][c]->draw();
    }
  }
}

static void _buttonEvent(Event& e)
{
  Button& b = *e.button;
  
  if(String(b.label()) == "del")
  {
    if(e.duration > 500)
    {
      _input_text = "";
    }
    else
    {
      _input_text = _input_text.substring(0, _input_text.length() - 1);
    }
    Serial.print("del!!!");
    _updateInputText();
    return;
  }

  else if(String(b.label()) == "next"){
    _keyboard_done = true;
    Serial.print("next!!!");
    return;
  }
  else if(String(b.label()) == "background"){
    Serial.print("background!!!");
    return;
  }
  _input_text += b.label();

  _updateInputText();
}

GDTouchKeyboard GDTK;