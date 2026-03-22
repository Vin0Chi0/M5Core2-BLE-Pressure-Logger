#include <M5Core2.h>
#include <Wire.h>
#include <math.h>
#include <string>
#include <driver/i2s.h>
#include "Fonts/EVA_20px.h"    // 字形
#include "Fonts/EVA_11px.h"
#include "Fonts/EVA_24px.h"
#include "Adafruit_MPRLS.h"     // sensor
#include "GDTouchKeyboard.h"    // keyboard
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <SD.h>

// ----------------------- 新增：mpr 宣告 -----------------------
#define RESET_PIN  -1  // 沒有接 reset 腳位
#define EOC_PIN    -1  // 沒有接 EOC 腳位
Adafruit_MPRLS mpr(RESET_PIN, EOC_PIN);

// ----------------------- BLE UUID 定義 -----------------------
#define CHARACTERISTIC_UUID  "87654321-4321-4321-4321-210987654321"  // 實時數據用
#define FILE_LIST_UUID       "87654321-4321-4321-4321-210987654321"  // 檔案列表用
#define FILE_CONTENT_UUID    "11223344-5566-7788-99AA-BBCCDDEEFF00"  // 檔案內容用
#define REALTIME_SERVICE_UUID     "11111111-1111-1111-1111-111111111111"
#define FILE_TRANSFER_SERVICE_UUID "22222222-2222-2222-2222-222222222222"

// ----------------------- 新增：RTC 同步 UUID -----------------------
#define RTC_SYNC_CHAR_UUID     "44444444-4444-4444-4444-444444444444"

// ----------------------- BLE 全域變數 ---------------------------
BLEServer *rt_server = nullptr;
BLEAdvertising *rt_advertising = nullptr;
BLECharacteristic *rt_characteristic = nullptr;
bool rt_advertisingActive = false;

BLEServer *ft_server = nullptr;
BLECharacteristic *ft_fileListCharacteristic = nullptr;
BLECharacteristic *ft_fileContentCharacteristic = nullptr;
bool ft_transferActive = false;
String ft_selectedFileName = "";
File ft_fileToTransfer;

// BLE 模式列舉
enum BLE_Mode { BLE_NONE, BLE_REALTIME, BLE_FILE_TRANSFER };
BLE_Mode currentBLEMode = BLE_NONE;

// 新增：RTC 同步旗標
bool rtcSynced = false;

// ----------------------- 其他全域變數 ---------------------------
unsigned long btnCHoldStart = 0;
bool btnCHolding = false;

RTC_TimeTypeDef RTCtime_Now;
RTC_DateTypeDef RTCDate;
char timeStrbuff[64];
String Filename;
File TFile, dataFile;
int Threshold = 30;
bool btnstatus = false;
bool status_fsr = false;
int batt[20];
unsigned long breaktime = 300;
unsigned long Ktimes = 0;
int totalCount = 0;
int num = 1;
int fre = 0;
int Y, M, m, s;
bool SET = false;
bool clientConnected = false;

uint32_t banana = M5.Lcd.color565(227, 207, 87);
uint16_t colorvalue = M5.Lcd.color565(158, 148, 95);
uint32_t bkColor16 = M5.Lcd.color565(255, 227, 132);
uint32_t tomato = M5.Lcd.color565(255, 99, 71);

TFT_eSprite clock_img = TFT_eSprite(&M5.Lcd);
TFT_eSprite count_img = TFT_eSprite(&M5.Lcd);
TFT_eSprite sets_img = TFT_eSprite(&M5.Lcd);
TFT_eSprite DisBatbuff =  TFT_eSprite(&M5.Lcd);
TFT_eSprite DisFFTbuff =  TFT_eSprite(&M5.Lcd);
TFT_eSprite DisPowerbuff = TFT_eSprite(&M5.Lcd);
extern const unsigned char batPowerImage[13769];
extern const unsigned char image_DigNumber_0000_0[504];
extern const unsigned char image_DigNumber_0001_1[504];
extern const unsigned char image_DigNumber_0002_2[504];
extern const unsigned char image_DigNumber_0003_3[504];
extern const unsigned char image_DigNumber_0004_4[504];
extern const unsigned char image_DigNumber_0005_5[504];
extern const unsigned char image_DigNumber_0006_6[504];
extern const unsigned char image_DigNumber_0007_7[504];
extern const unsigned char image_DigNumber_0008_8[504];
extern const unsigned char image_DigNumber_0009_9[504];
extern const unsigned char image_DigNumber_0010_10[504];

extern const unsigned char image_DigNumber_35px_0000_0[315];
extern const unsigned char image_DigNumber_35px_0001_1[315];
extern const unsigned char image_DigNumber_35px_0002_2[315];
extern const unsigned char image_DigNumber_35px_0003_3[315];
extern const unsigned char image_DigNumber_35px_0004_4[315];
extern const unsigned char image_DigNumber_35px_0005_5[315];
extern const unsigned char image_DigNumber_35px_0006_6[315];
extern const unsigned char image_DigNumber_35px_0007_7[315];
extern const unsigned char image_DigNumber_35px_0008_8[315];
extern const unsigned char image_DigNumber_35px_0009_9[315];
extern const unsigned char image_DigNumber_35px_0010_10[315];

extern const unsigned char image_number8x7_01[35];
extern const unsigned char image_number8x7_02[35];
extern const unsigned char image_number8x7_03[35];
extern const unsigned char image_number8x7_04[35];
extern const unsigned char image_number8x7_05[35];
extern const unsigned char image_number8x7_06[35];
extern const unsigned char image_number8x7_07[35];
extern const unsigned char image_number8x7_08[35];
extern const unsigned char image_number8x7_09[35];
extern const unsigned char image_number8x7_10[35];
extern const unsigned char image_number8x7_11[35];
extern const unsigned char image_number8x7_12[35];
extern const unsigned char image_number8x7_13[35];
extern const unsigned char image_number8x7_14[35];
extern const unsigned char image_number8x7_15[35];
extern const unsigned char image_number8x7_16[35];

extern const unsigned char image_chaging_0001[149];
extern const unsigned char image_chaging_0002[149];
extern const unsigned char image_chaging_0003[149];
extern const unsigned char image_chaging_0004[149];
extern const unsigned char image_chaging_0005[149];
extern const unsigned char image_chaging_0006[149];
extern const unsigned char image_chaging_0007[149];

uint8_t *DigNumber_35px[11] = 
{
    (uint8_t*)image_DigNumber_35px_0000_0,
    (uint8_t*)image_DigNumber_35px_0001_1,
    (uint8_t*)image_DigNumber_35px_0002_2,
    (uint8_t*)image_DigNumber_35px_0003_3,
    (uint8_t*)image_DigNumber_35px_0004_4,
    (uint8_t*)image_DigNumber_35px_0005_5,
    (uint8_t*)image_DigNumber_35px_0006_6,
    (uint8_t*)image_DigNumber_35px_0007_7,
    (uint8_t*)image_DigNumber_35px_0008_8,
    (uint8_t*)image_DigNumber_35px_0009_9,
    (uint8_t*)image_DigNumber_35px_0010_10,
};
uint8_t *Number_7x10px[16] = 
{
    (uint8_t*)image_number8x7_01, // 0
    (uint8_t*)image_number8x7_02, // 1
    (uint8_t*)image_number8x7_03, // 2
    (uint8_t*)image_number8x7_04, // 3
    (uint8_t*)image_number8x7_05, // 4
    (uint8_t*)image_number8x7_06, // 5
    (uint8_t*)image_number8x7_07, // 6
    (uint8_t*)image_number8x7_08, // 7
    (uint8_t*)image_number8x7_09, // 8
    (uint8_t*)image_number8x7_10, // 9
    (uint8_t*)image_number8x7_11, // V
    (uint8_t*)image_number8x7_12, // X
    (uint8_t*)image_number8x7_13, // Y
    (uint8_t*)image_number8x7_14, // :
    (uint8_t*)image_number8x7_15, // CHARGING
    (uint8_t*)image_number8x7_16, // G
};

uint8_t *DigNumber[11] = 
{
    (uint8_t*)image_DigNumber_0000_0,
    (uint8_t*)image_DigNumber_0001_1,
    (uint8_t*)image_DigNumber_0002_2,
    (uint8_t*)image_DigNumber_0003_3,
    (uint8_t*)image_DigNumber_0004_4,
    (uint8_t*)image_DigNumber_0005_5,
    (uint8_t*)image_DigNumber_0006_6,
    (uint8_t*)image_DigNumber_0007_7,
    (uint8_t*)image_DigNumber_0008_8,
    (uint8_t*)image_DigNumber_0009_9,
    (uint8_t*)image_DigNumber_0010_10,
};
uint8_t *batRect[7] = 
{
    (uint8_t*)image_chaging_0001,
    (uint8_t*)image_chaging_0002,
    (uint8_t*)image_chaging_0003,
    (uint8_t*)image_chaging_0004,
    (uint8_t*)image_chaging_0005,
    (uint8_t*)image_chaging_0006,
    (uint8_t*)image_chaging_0007,
};
typedef enum {
    kPOWER_EXTERNAL = 0,
    kPOWER_INTERNAL,
    kPOWER_MAX
}system_power_t;
struct systemState
{
    RTC_TimeTypeDef Rtctime;
    system_power_t power = kPOWER_MAX;
    uint16_t clockCount = 0;
    uint16_t timeCount = 0;
    uint16_t batCount = 0;

    uint8_t  batVoltageBuff[15];
    uint8_t  batVoltageWriteptr = 11;
    uint8_t  batVoltageReadptr = 0;
    uint16_t batVoltageWriteCount = 0;

    bool     touchState = false;
    bool    SDCardState = false;

    uint16_t SDCardscaneCount = 0;

    HotZone_t* App1Zone[6];
    HotZone_t* MPU6886;

    bool    soundFlag = true;

}sytState;

// ----------------------- 新增：RTC Update Callback -----------------------
class RTCUpdateCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pCharacteristic) override {
    std::string value = pCharacteristic->getValue();
    if (value.length() > 0) {
      String timeStr = String(value.c_str());
      Serial.println("Received RTC time string: " + timeStr);

      int year, month, day, hour, minute, second;
      if (sscanf(timeStr.c_str(), "%d-%d-%d %d:%d:%d",
                 &year, &month, &day, &hour, &minute, &second) == 6) {
        RTC_DateTypeDef newDate;
        RTC_TimeTypeDef newTime;
        newDate.Year   = year;  // 範例：2025 -> 25
        newDate.Month  = month;
        newDate.Date   = day;
        newTime.Hours   = hour;
        newTime.Minutes = minute;
        newTime.Seconds = second;

        // 更新 RTC
        bool okDate = M5.Rtc.SetDate(&newDate);
        bool okTime = M5.Rtc.SetTime(&newTime);
        if (okDate && okTime) {
          Serial.println("RTC updated successfully");
          rtcSynced = true;

          // **馬上重新讀一次日期到 RTCDate 變數**
          M5.Rtc.GetDate(&RTCDate);  
          // (如果你希望立即在畫面上看到新日期，就要在下一個 loop呼叫 Clock() 才會畫出來)
        }
        else {
          Serial.println("RTC update failed");
        }
      }
      else {
        Serial.println("Invalid time format received");
      }
    }
  }
};


// ----------------------- BLE Server 回呼 -----------------------
class RealTimeServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    clientConnected = true;
    rtcSynced = false; // 每次連線都要求同步 RTC
    Serial.println("RealTime client connected");
    // 提醒客戶端請傳送 RTC 時間字串
    if(rt_characteristic) {
      String prompt = "Sync RTC: send 'YYYY-MM-DD HH:MM:SS'";
      rt_characteristic->setValue(prompt.c_str());
      rt_characteristic->notify();
    }
  }
  
  void onDisconnect(BLEServer* pServer) override {
    clientConnected = false;
    Serial.println("RealTime client disconnected, restarting advertising");
    BLEAdvertising *advertising = BLEDevice::getAdvertising();
    advertising->start();
  }
};

class FileContentCallbacks : public BLECharacteristicCallbacks {
  void onRead(BLECharacteristic *pCharacteristic) override {
    if (ft_selectedFileName != "") {
      char filePath[50];
      snprintf(filePath, sizeof(filePath), "/%s", ft_selectedFileName.c_str());
      File file = SD.open(filePath, FILE_READ);
      if (file) {
        String content = "";
        while (file.available()) {
          content += (char)file.read();
        }
        file.close();
        pCharacteristic->setValue(content.c_str());
        Serial.println("File content loaded for read.");
      } else {
        pCharacteristic->setValue("Failed to open file");
        Serial.println("Failed to open file for read.");
      }
    } else {
      pCharacteristic->setValue("No file selected");
      Serial.println("No file selected for read.");
    }
  }
};

// ----------------------- 將長字串分段傳送 -----------------------
void sendLongData(BLECharacteristic* characteristic, const String &data) {
  const size_t chunkSize = 517;
  size_t len = data.length();
  for (size_t i = 0; i < len; i += chunkSize) {
    String chunk = data.substring(i, min(i + chunkSize, len));
    characteristic->setValue(chunk.c_str());
    characteristic->notify();
    delay(10);
  }
}

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *characteristic) override {
    std::string value = characteristic->getValue();
    String receivedValue = String(value.c_str());
    Serial.printf("📩 BLE 收到請求: %s\n", receivedValue.c_str());
    
    if (receivedValue == "list") {
      Serial.println("📥 來自手機的請求: 列出所有 .txt 檔案");
      String fileList = getFileList();
      ft_fileListCharacteristic->setValue(fileList.c_str());
      return;
    }
    
    ft_selectedFileName = receivedValue;
    Serial.printf("📥 選擇的檔案: %s\n", ft_selectedFileName.c_str());
    char filePath[50];
    snprintf(filePath, sizeof(filePath), "/%s", ft_selectedFileName.c_str());
    ft_fileToTransfer = SD.open(filePath);
    if (ft_fileToTransfer) {
      ft_transferActive = true;
      Serial.printf("✅ 成功開啟檔案: %s\n", filePath);
    } else {
      Serial.printf("❌ 開啟檔案失敗: %s\n", filePath);
    }
  }
};

String getFileList() {
  File root = SD.open("/");
  String fileList = "";
  Serial.println("📂 SD 卡內的 .txt 檔案:");
  while (true) {
    File entry = root.openNextFile();
    if (!entry) break;
    if (!entry.isDirectory() && String(entry.name()).endsWith(".txt")) {
      fileList += entry.name();
      fileList += "\n";
      Serial.printf(" - %s\n", entry.name());
    }
    entry.close();
  }
  Serial.println("✅ 檔案列表已準備好");
  return fileList;
}

void transferFileContent() {
  if (ft_fileToTransfer && ft_fileToTransfer.available()) {
    uint8_t buffer[517];
    size_t bytesRead = ft_fileToTransfer.read(buffer, sizeof(buffer));
    ft_fileContentCharacteristic->setValue(buffer, bytesRead);
    ft_fileContentCharacteristic->notify();
    Serial.printf("📤 已發送 %d 字節\n", bytesRead);
    delay(4);
    if (bytesRead < sizeof(buffer)) {
      ft_fileToTransfer.close();
      ft_transferActive = false;
      Serial.println("✅ 檔案傳輸完成！");
    }
  }
}

bool fileListScreenDisplayed = false;
bool fileTransferScreenDisplayed = false;

void updateFileTransferStatusUI() {
  M5.Lcd.clear(BLACK);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(20, 50);
  M5.Lcd.setTextColor(WHITE, BLACK);
  M5.Lcd.print("File Transfer Mode");
  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(20, 100);
  if (clientConnected) {
    M5.Lcd.setTextColor(GREEN, BLACK);
    M5.Lcd.print("Connected");
  } else {
    M5.Lcd.setTextColor(RED, BLACK);
    M5.Lcd.print("Not Connected");
  }
}

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override {
    clientConnected = true;
    Serial.println("Client connected");
    updateFileTransferStatusUI();
  }
  void onDisconnect(BLEServer* pServer) override {
    clientConnected = false;
    Serial.println("Client disconnected");
    BLEAdvertising *advertising = BLEDevice::getAdvertising();
    advertising->start();
    updateFileTransferStatusUI();
  }
};

void initRealTimeBLE() {
  BLEDevice::deinit();
  delay(200);
  BLEDevice::init("RealTime_Device");
  
  rt_server = BLEDevice::createServer();
  rt_server->setCallbacks(new RealTimeServerCallbacks());
  
  BLEService *rt_service = rt_server->createService(REALTIME_SERVICE_UUID);
  
  rt_characteristic = rt_service->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY
  );
  rt_characteristic->addDescriptor(new BLE2902());
  
  // 新增：RTC 同步特徵（只需 WRITE 權限）
  BLECharacteristic *rtcSyncCharacteristic = rt_service->createCharacteristic(
      RTC_SYNC_CHAR_UUID,
      BLECharacteristic::PROPERTY_WRITE
  );
  rtcSyncCharacteristic->setCallbacks(new RTCUpdateCallbacks());
  
  rt_service->start();
  
  rt_advertising = BLEDevice::getAdvertising();
  rt_advertising->addServiceUUID(REALTIME_SERVICE_UUID);
  rt_advertising->start();
  rt_advertisingActive = true;
  currentBLEMode = BLE_REALTIME;
  
  rtcSynced = false;
  
  M5.Lcd.clear(BLACK);
  M5.Lcd.setTextColor(GREEN, BLACK);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setCursor(40, 100);
  M5.Lcd.print("RealTime BLE Started");
  delay(1000);
  M5.Lcd.clear();
  UI_set();
  Serial.println("RealTime BLE Advertising Started");
}

void initFileTransferBLE() {
  BLEDevice::deinit();
  delay(200);
  BLEDevice::init("FileTransfer_Device");
  
  ft_server = BLEDevice::createServer();
  ft_server->setCallbacks(new MyServerCallbacks());
  BLEService *ft_service = ft_server->createService(FILE_TRANSFER_SERVICE_UUID);
  ft_fileListCharacteristic = ft_service->createCharacteristic(
      FILE_LIST_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_NOTIFY
  );
  ft_fileListCharacteristic->setCallbacks(new MyCallbacks());
  ft_fileListCharacteristic->setValue("Ready");
  ft_fileContentCharacteristic = ft_service->createCharacteristic(
    FILE_CONTENT_UUID,
    BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_READ
  );
  ft_fileContentCharacteristic->addDescriptor(new BLE2902());
  ft_fileContentCharacteristic->setCallbacks(new FileContentCallbacks());
  ft_service->start();
  
  rt_advertising = BLEDevice::getAdvertising();
  rt_advertising->addServiceUUID(FILE_TRANSFER_SERVICE_UUID);
  rt_advertising->start();
  
  ft_transferActive = false;
  currentBLEMode = BLE_FILE_TRANSFER;
  
  updateFileTransferStatusUI();
  
  Serial.println("File Transfer BLE Mode Selected");
}

void displayBLEMenu() {
  M5.Lcd.clear(BLACK);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(WHITE, BLACK);
  M5.Lcd.setCursor(20, 20);
  M5.Lcd.print("Select BLE Mode:");
  
  M5.Lcd.setCursor(30, 70);
  M5.Lcd.print("1. RealTime Data");
  
  M5.Lcd.setCursor(30, 120);
  M5.Lcd.print("2. File Transfer");
  
  M5.Lcd.setCursor(30, 170);
  M5.Lcd.print("3. BLE Off");
  
  bool selectionMade = false;
  while (!selectionMade) {
    M5.update();
    if (M5.BtnA.wasPressed()) {
      initRealTimeBLE();
      selectionMade = true;
    } else if (M5.BtnB.wasPressed()) {
      initFileTransferBLE();
      selectionMade = true;
    } else if (M5.BtnC.wasPressed()) {
      if (currentBLEMode == BLE_REALTIME) {
        if (rt_advertising && rt_advertisingActive) {
          rt_advertising->stop();
          rt_advertisingActive = false;
        }
      } else if (currentBLEMode == BLE_FILE_TRANSFER) {
        if (rt_advertising) {
          rt_advertising->stop();
        }
        ft_transferActive = false;
      }
      currentBLEMode = BLE_NONE;
      M5.Lcd.clear(BLACK);
      M5.Lcd.setTextSize(2);
      M5.Lcd.setTextColor(RED, BLACK);
      M5.Lcd.setCursor(40, 100);
      M5.Lcd.print("BLE Off");
      delay(1000);
      M5.Lcd.clear();
      UI_set();
      Serial.println("BLE turned off");
      selectionMade = true;
    }
    delay(100);
  }
}

void handleBtCPress() {
  if (M5.BtnC.isPressed()) {
    if (!btnCHolding) {
      btnCHolding = true;
      btnCHoldStart = millis();
    } else if (millis() - btnCHoldStart >= 2000) {
      displayBLEMenu();
      btnCHolding = false;
    }
  } else {
    btnCHolding = false;
  }
}

void sendBLEData() {
  // 只有完成 RTC 同步後才開始傳送數據
  if (!rtcSynced) {
    Serial.println("Waiting for RTC sync...");
    return;
  }
  
  char timeStrbuff[64];
  sprintf(timeStrbuff, "%02d:%02d:%02d", RTCtime_Now.Hours, RTCtime_Now.Minutes, RTCtime_Now.Seconds);
  
  float rawPressure = mpr.readPressure();
  int adjustedPressure = static_cast<int>((0.2485 * rawPressure - 40.62625) / 0.1995);
  adjustedPressure = adjustedPressure / 10 - 100;
  
  char dataBuffer[64];
  sprintf(dataBuffer, "T:%s,P:%d,%d/%d", timeStrbuff, adjustedPressure, fre, num);
  
  if (rt_advertisingActive && rt_characteristic) {
    rt_characteristic->setValue(dataBuffer);
    rt_characteristic->notify();
    Serial.println("BLE Data Sent: " + String(dataBuffer));
  } else {
    Serial.println("BLE Not Active. Data Not Sent.");
  }
}

void manageTotalLog(int total) {
    String today = String(RTCDate.Year) + "-" + String(RTCDate.Month) + "-" + String(RTCDate.Date);
    bool found = false;

    File logFile = SD.open("/TotalLog.txt", FILE_READ);
    String newContent = "";

    if (logFile) {
        while (logFile.available()) {
            String line = logFile.readStringUntil('\n');
            if (line.startsWith(today)) {
                newContent += today + " total:" + String(total) + "\n";
                found = true;
            } else {
                newContent += line + "\n";
            }
        }
        logFile.close();
    }

    if (!found) {
        newContent += today + " total:" + String(total) + "\n";
    }

    logFile = SD.open("/TotalLog.txt", FILE_WRITE);
    if (logFile) {
        logFile.print(newContent);
        logFile.close();
    }
}

void setup() {
  M5.begin(true, true, true, false);
  M5.Axp.SetLcdVoltage(3300);
  M5.Axp.SetBusPowerMode(0);
  M5.Axp.SetCHGCurrent(AXP192::kCHG_190mA);
  delay(150);
  batPowerSetup();
  Serial.begin(115200);
  M5.Lcd.begin();
  M5.Rtc.GetDate(&RTCDate);
  M5.Lcd.clear();
  Serial.println("Found MPRLS sensor");
  SD_setup();
  
  if (!mpr.begin()) {
    Serial.println("Failed to communicate with MPRLS sensor, check wiring?");
    M5.Lcd.setTextSize(2);
    M5.Lcd.setFreeFont(&EVA_11px);
    M5.Lcd.drawString("Pressure sensor failed", 20, 100);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setFreeFont(&EVA_20px);
    while (1) {
      delay(10);
      Serial.println("MPRLS sensor failed");
      if (mpr.begin()) {
        Serial.println("MPRLS sensor successful");
        break;
      }
    }
  } else {
    M5.Lcd.setTextSize(2);
    M5.Lcd.setFreeFont(&EVA_11px);
    M5.Lcd.drawString("Pressure sensor succeed", 20, 100);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setFreeFont(&EVA_20px);
  }
  
  BLEDevice::init("M5Core2_Device");
  BLEDevice::setMTU(517);
  M5.Lcd.clear();
  UI_set();
  count_set();
  sets_img.createSprite(40, 30);    // 40×30 大小足夠存 num
  sets_img.fillSprite(BLACK);
}
int Sleep_buff = 0;
int atime = millis()/1000;

void loop() {
  M5.update();

  if (M5.BtnA.wasPressed()) {
      set_time();
      delay(1000);
      ESP.restart();
  } else if (M5.BtnB.wasPressed()) {
      if (currentBLEMode != BLE_FILE_TRANSFER) {
          M5.Lcd.clear();
          btnstatus = !btnstatus;
          UI_set();
      }
  }

  handleBtCPress();

  if (currentBLEMode == BLE_FILE_TRANSFER) {
      static unsigned long lastUIUpdate = 0;
      if (millis() - lastUIUpdate > 1000) {
          updateFileTransferStatusUI();
          lastUIUpdate = millis();
      }
  } else {
      M5.Rtc.GetTime(&RTCtime_Now);
      Clock();
      int Sleep_buff = activate_time();
      static int atime = millis() / 1000;
      if (Sleep_buff != 0) {
          int intime = millis() / 1000;
          if ((intime - atime) == breaktime) {
              atime = 0;
              M5.shutdown();
          }
          Serial.println("atime:" + String(atime));
          Serial.println("intime:" + String(intime));
          Serial.println("sleep_time:" + String(intime - atime));
      } else {
          atime = millis() / 1000;
      }
      Serial.println("Sleep_num:" + String(Sleep_buff));
  }

  static unsigned long lastSendTime = 0;
  unsigned long currentMillis = millis();
  if (currentBLEMode == BLE_REALTIME && rt_advertisingActive && (currentMillis - lastSendTime >= 50)) {
      sendBLEData();
      lastSendTime = currentMillis;
  }

  if (currentBLEMode == BLE_FILE_TRANSFER && ft_transferActive) {
      transferFileContent();
  }
}

bool Charging_lock = false;
uint16_t timecount = 0;

int activate_time() {
  M5.Lcd.setTextSize(1);
  if(timecount >= 2) {
    timecount = 0;
    batpowerFlush();
  }
  timecount++;
  delay(50);
  float pre = mpr.readPressure();
  pre = (0.2485 * pre - 40.62625) / 0.1995;
  pre = pre / 10 - 100;
  int count = int((pre - 15) / 5);
  if (isnan(pre)) {
    Serial.println("Failed to communicate with MPRLS sensor, check wiring?");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setFreeFont(&EVA_24px);
    M5.Lcd.setTextColor(BLACK, YELLOW);
    M5.Lcd.drawString("Pressure sensor failed", 20, 100);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setFreeFont(&EVA_20px);
    delay(5000);
    M5.Lcd.clear();
    UI_set();
  }
  else {
    btnstatus == true ? record_model(pre, count) : train_model(pre, count);
    Serial.println("Pressure: " + String(pre));
    secline(pre);
  }
  if (count < 1) { return 1; }
  else { return 0; }
}

void train_model(int pre, int count) {
  // 1. 清掉 Record 模式留下的「Sets/Times」區塊
  //    這個區塊在 UI_set_record() 是從 y=155, 高度約80 的地方畫的
  M5.Lcd.fillRect(0, 155, 90, 80, BLACK);

  // 2. 重新初始化 count_img，確保不跟 Record 的 sprite 疊到一起
  count_img.deleteSprite();
  count_img.createSprite(220, 80);
  count_img.fillSprite(BLACK);

  // （以下同你原本的 train_model 內容）
  num = 1;
  fre = 0;
  Y = 0; M = 0; m = 0; s = 0;
  SET = false;
  if (pre > Threshold && status_fsr == false) {
    Ktimes = millis() / 1000;
    status_fsr = true;
  }
  if (pre < Threshold && status_fsr == true) {
    status_fsr = false;
  }
  unsigned long sec = lcdtime(pre);
  count_img.drawColorBitmap(10,20,18,35,DigNumber_35px[(int)sec/10],0xff9c00, BLACK);
  count_img.drawColorBitmap(30,20,18,35,DigNumber_35px[(int)sec%10],0xff9c00, BLACK);
  count_img.pushSprite(120,150,RED);
  Serial.println("pre_time:");
  Serial.println(sec);
  M5.Lcd.setTextSize(1);
}

void record_model(int pre, int count) {
    // 1. SD 卡資料記錄（完全照你原本的邏輯）
    if (pre > Threshold) {
        if (!status_fsr) {
            Ktimes = millis() / 1000;
            status_fsr = true;
        }
        File dataFile = SD.open(Filename, FILE_APPEND);
        if (dataFile) {
            sprintf(timeStrbuff, "%02d:%02d:%02d",
                    RTCtime_Now.Hours,
                    RTCtime_Now.Minutes,
                    RTCtime_Now.Seconds);
            dataFile.print("#" + String(num) + "  ");
            dataFile.print(String(timeStrbuff));
            dataFile.print("  " + String(fre + 1) + "/10  ");
            dataFile.println(pre);
            dataFile.close();
        }
    }
    unsigned int sec = lcdtime(pre);
    if (pre < Threshold && status_fsr) {
        status_fsr = false;
        File dataFile = SD.open(Filename, FILE_APPEND);
        if (dataFile) {
            unsigned int st = millis() / 1000 - Ktimes;
            if (st >= 5) {
                fre++;
                dataFile.println("Time:  " + String(st));
                dataFile.println("--------------------");
                if (fre == 10) {
                    num++;
                    fre = 0;
                }
            } else {
                dataFile.println("Time less than 5s");
                dataFile.println("--------------------");
            }
            dataFile.close();
        }
    }
    if (num > 5 && !status_fsr) {
        totalCount++;
        manageTotalLog(totalCount);
        M5.Lcd.clear();
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawString("Finish", 150, 115);
        M5.Lcd.setTextSize(1);
        SET = false;
        delay(5000);
        M5.Lcd.clear();
        UI_set();
        num = 1;
        fre = 0;
    }

    // 2. 離屏 sprite 畫「Sets」並透明推送
    sets_img.fillSprite(BLACK);
    sets_img.setTextColor(bkColor16, BLACK);
    sets_img.setTextSize(2);
    sets_img.drawNumber(num, 0, 0);
    // 第三個參數 BLACK 做為透明色
    sets_img.pushSprite(30, 185, BLACK);

    // 3. 離屏 sprite 畫「秒數」並透明推送
    count_img.fillSprite(BLACK);
    count_img.drawColorBitmap(100, 20, 24, 42,
                              DigNumber[sec / 10],
                              0xff9c00, BLACK);
    count_img.drawColorBitmap(120, 20, 24, 42,
                              DigNumber[sec % 10],
                              0xff9c00, BLACK);
    count_img.drawLine(18, 58, 58, 18, bkColor16);
    if (fre == 10) {
        count_img.drawColorBitmap(0, 8, 18, 35,
                                  DigNumber_35px[1],
                                  0xff9c00, BLACK);
        count_img.drawColorBitmap(12, 8, 18, 35,
                                  DigNumber_35px[0],
                                  0xff9c00, BLACK);
    } else {
        count_img.drawColorBitmap(11, 9, 18, 35,
                                  DigNumber_35px[fre % 10],
                                  0xff9c00, BLACK);
    }
    count_img.drawColorBitmap(40, 37, 18, 35,
                              DigNumber_35px[1],
                              0xff9c00, BLACK);
    count_img.drawColorBitmap(57, 37, 18, 35,
                              DigNumber_35px[0],
                              0xff9c00, BLACK);
    // 同樣用 BLACK 做透明色
    count_img.pushSprite(120, 150, BLACK);

    Serial.println("pre_time:");
    Serial.println(sec);
    M5.Lcd.setTextSize(1);
}



void clock_set(){
  clock_img.createSprite(145,120);
}
void count_set(){
  count_img.createSprite(220,80);
}
void Clock() {
  int Hour = RTCtime_Now.Hours; int MIN = RTCtime_Now.Minutes;
  if (Hour == 0 && MIN == 0){
    M5.Rtc.GetDate(&RTCDate);
  }
  int YEAR = RTCDate.Year; int MONTH = RTCDate.Month; int DATE = RTCDate.Date;
  String M_Str; String D_Str;
  if (MONTH < 10){ M_Str = "0" + (String)MONTH; } else { M_Str = (String)MONTH; }
  if (DATE < 10){ D_Str = "0" + (String)DATE; } else { D_Str = (String)DATE; }
  String YY = (String)YEAR + "/" + M_Str + "/" + D_Str;
  clock_img.setTextSize(1);
  clock_img.setFreeFont(&EVA_24px);
  clock_img.setTextColor(bkColor16, BLACK);
  clock_img.drawString(YY,6,20);
  Serial.print((String)Hour + ":" + (String)MIN);
  clock_img.drawColorBitmap(35,60,18,35,DigNumber_35px[RTCtime_Now.Hours/10],bkColor16,BLUE);
  clock_img.drawColorBitmap(52,60,18,35,DigNumber_35px[RTCtime_Now.Hours%10],bkColor16,BLUE);
  clock_img.fillRect(73, 67, 6, 6, bkColor16);
  clock_img.fillRect(73, 82, 6, 6, bkColor16);
  clock_img.drawColorBitmap(82,60,18,35,DigNumber_35px[RTCtime_Now.Minutes/10],bkColor16,BLUE);
  clock_img.drawColorBitmap(99,60,18,35,DigNumber_35px[RTCtime_Now.Minutes%10],bkColor16,BLUE);
  clock_img.pushSprite(95,2,BLUE);
}
unsigned long lcdtime(int pre) {
  unsigned long s;
  if (pre > Threshold) {
    s = millis() / 1000 - Ktimes;
  }
  else {
    s = 0;
  }
  if (s > 60) {
    s = 0;
  }
  return s;
}
void secline(int num) {
  if (num < 15) {
    num = 0;
  }
  M5.Lcd.fillRect(147, 220, 306, 20, BLACK);
  if (num > Threshold) {
    M5.Lcd.fillRect(120, 220, 27 + 2 * num, 20, GREEN);
  }
  else {
    M5.Lcd.fillRect(120, 220, 27 + 2 * num, 20, ORANGE);
  }
}
void UI_set() {
  M5.Lcd.drawRect(0, 0, 90, 65, banana);
  M5.Lcd.drawRect(0, 155, 90, 80, banana);
  M5.Lcd.drawRect(95, 0, 145, 120, banana);
  M5.Lcd.drawRect(245, 0, 75, 40, banana);
  M5.Lcd.drawRect(245, 45, 75, 30, banana);
  M5.Lcd.drawRect(245, 80, 75, 40, banana);
  M5.Lcd.fillRect(1, 69, 20, 82, M5.Lcd.color565(0xff, 0x9c, 0x00));

  M5.Lcd.setFreeFont(&EVA_20px);
  M5.Lcd.setTextSize(1);
  
  M5.Lcd.setTextColor(bkColor16, BLACK);
  M5.Lcd.drawString("SD CARD", 5, 5);
  M5.Lcd.setTextColor(BLACK, colorvalue);
  M5.Lcd.fillRect(4, 40, 82, 20, colorvalue);
  M5.Lcd.drawString("FILE", 45, 40);

  if (currentBLEMode == BLE_REALTIME) {
    M5.Lcd.setTextColor(GREEN, BLACK);
  } else if (currentBLEMode == BLE_FILE_TRANSFER) {
    M5.Lcd.setTextColor(WHITE, BLACK);
  } else {
    M5.Lcd.setTextColor(RED, BLACK);
  }
  M5.Lcd.drawString("MODE", 260, 50);
  
  M5.Lcd.fillRect(100, 130, 10, 120, bkColor16);
  M5.Lcd.setTextColor(bkColor16, BLACK);
  btnstatus == true ? UI_set_record() : UI_set_train();
  count_set();
  clock_set();
}
void UI_set_train() {
  M5.Lcd.setFreeFont(&EVA_20px);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(BLACK, tomato);
  M5.Lcd.drawString("TRAIN", 255, 10);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(BLACK, colorvalue);
  M5.Lcd.drawString("Duration:", 120, 130);
  M5.Lcd.setTextColor(bkColor16, BLACK);
  M5.Lcd.drawString("RECORD", 248, 90);
}
void UI_set_record() {
  M5.Lcd.setFreeFont(&EVA_20px);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(BLACK, tomato);
  M5.Lcd.drawString("RECORD", 248, 90);
  M5.Lcd.setTextColor(bkColor16, BLACK);
  M5.Lcd.drawString("TRAIN", 255, 10);
  M5.Lcd.drawString("Sets:", 5, 160);
  M5.Lcd.drawLine(30, 225, 70, 185, GREEN);
  M5.Lcd.drawNumber(5, 60, 210);
  M5.Lcd.setTextColor(BLACK, colorvalue);
  M5.Lcd.drawString("Times:", 120, 130);
  M5.Lcd.setTextColor(bkColor16, BLACK);
  M5.Lcd.drawLine(145, 195, 175, 160, GREEN);
  M5.Lcd.drawNumber(10, 160, 185);
  M5.Lcd.drawString("Duration:", 200, 130);
}

void SD_setup() {
  delay(150);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setFreeFont(&EVA_24px);
  if (!SD.begin()) {
    M5.Lcd.println("Card failed, or not present");
    while(1){
      if(SD.begin()){
        Serial.println(SD.begin());
        break;
      }
    }
  }
  else {
    M5.Lcd.drawString("TF card initialized.", 0, 0);
  }
  if (SD.exists("/Tset.txt")) {
    Serial.println("/Tset.txt exist");
  }
  else {
    dataFile = SD.open("/Tset.txt", "a");
    dataFile.println("[30]Threshold");
    dataFile.close();
    M5.Lcd.drawString("setup error!!   ", 0, 0);
    delay(5000);
  }
  dataFile = SD.open("/Tset.txt");
  Serial.println("T_set.txt");
  Serial.println(dataFile.available());
  int buf[dataFile.available() * 8];
  buf[0] = dataFile.read();
  buf[1] = dataFile.read();
  buf[2] = dataFile.read();
  char b1 = {buf[1]};
  char b2 = {buf[2]};
  int r1 = (int)b1;
  int r2 = (int)b2;
  dataFile.close();
  Serial.println("Threshold:");
  String c = String((r1 - 48) * 10 + r2 - 48);
  Serial.println(c);
  Serial.println("=====================");
  delay(100);
  if (c.toInt() <= 90 && c.toInt() >= 0) {
    Threshold = c.toInt();
    M5.Lcd.drawString("Threshold=", 0, 40);
    M5.Lcd.drawString(String(Threshold), 0, 60);
    delay(2000);
  }
  else {
    Threshold = 30;
    M5.Lcd.print("Threshold=30");
    delay(2000);
  }

  totalCount = 0;
  File logFile = SD.open("/TotalLog.txt", FILE_READ);
  if (logFile) {
      String today = String(RTCDate.Year) + "-" + String(RTCDate.Month) + "-" + String(RTCDate.Date);
      while (logFile.available()) {
          String line = logFile.readStringUntil('\n');
          if (line.startsWith(today)) {
             totalCount = line.substring(line.indexOf("total:") + 6).toInt();
             break;
          }
      }
    logFile.close();
  }
  Serial.println("Initial total count: " + String(totalCount));

  Filename = "/" + String(RTCDate.Year) + String(RTCDate.Month) + String(RTCDate.Date) + ".txt";
  Serial.print(Filename);
  dataFile = SD.open(Filename, "a");
  dataFile.println("Start to save: ");
  dataFile.println(Filename);
  dataFile.close();
}

void batPowerSetup() {
    DisBatbuff.createSprite(64,82);
    DisBatbuff.drawJpg(batPowerImage,13769,0,0,64,82);
    DisBatbuff.pushSprite(25,69);
}
void batpowerFlush() {
    uint32_t colorY = DisFFTbuff.color565(0xff,0x9c,0x00);
    uint32_t color = ( M5.Axp.isACIN()) ? 0x66ff00 : 0x6c6c6c;

    DisBatbuff.drawColorBitmap(3,37,60,10,
                    Number_7x10px[14],
                    color,
                    0x000000);

    DisBatbuff.fillRect(10,27,2,2,banana);
    DisBatbuff.fillRect(55,4,6,10,banana);
    
    float batVoltage = M5.Axp.GetBatVoltage();
    float batPercentage = ( batVoltage < 3.2 ) ? 0 : ( batVoltage - 3.2 ) * 100;
    int   rectwidth = 27 - 27 * ( int )batPercentage / 100;
    uint8_t batVoltage1 = (uint16_t)batVoltage % 10;
    uint8_t batVoltage2 = (uint16_t)(batVoltage*10) % 10;

    DisBatbuff.drawColorBitmap(3,20,7,10,
                                Number_7x10px[batVoltage1],
                                banana,
                                BLUE);

    DisBatbuff.drawColorBitmap(13,20,7,10,
                                Number_7x10px[batVoltage2],
                                banana,
                                BLUE);

    DisBatbuff.drawColorBitmap(20,20,7,10,
                                Number_7x10px[10],
                                banana,
                                BLUE);
    
    DisBatbuff.drawRect(29,17,31,15,banana);

    if( M5.Axp.isACIN())
    {
        sytState.batCount ++;
        sytState.batCount %= 7;
    }

    DisBatbuff.drawColorBitmap(31,19,27,11,
            batRect[sytState.batCount],
            0xff9c00,
            0x000000);

    DisBatbuff.fillRect(58 - rectwidth,19,rectwidth,11,TFT_BLACK);

    if( sytState.batVoltageWriteCount > 50 )
    {
        sytState.batVoltageWriteCount = 0;
        sytState.batVoltageBuff[sytState.batVoltageWriteptr] = ( batPercentage / 20 ) + 1;
        sytState.batVoltageWriteptr++;
        sytState.batVoltageReadptr++;

        sytState.batVoltageWriteptr %= 15;
        sytState.batVoltageReadptr %= 15;

        DisBatbuff.fillRect(6,50,55,29,DisBatbuff.color565(0x33, 0x20, 0x00));

        for( int i = 0; i < 11; i++ )
        {
            int lim = sytState.batVoltageBuff[(sytState.batVoltageReadptr + i) % 15 ];
            for( int y = 0; y < lim; y++ )
            {
                DisBatbuff.fillRect(6 + i * 5 ,74 - y * 5,4,4,colorY);
            }
        }
    }
    sytState.batVoltageWriteCount++;

    DisBatbuff.pushSprite(25,69);
}

void set_time(){
  String year = GDTK.run("Year: ");
  delay(500);
  year = year.substring(6);

  String month = GDTK.run("Month: ");
  delay(500);
  month = month.substring(7);

  String date = GDTK.run("Date: ");
  delay(500);
  date = date.substring(6);

  String hour = GDTK.run("Hour: ");
  delay(500);
  hour = hour.substring(6);

  String min = GDTK.run("Minute: ");
  delay(500);
  min = min.substring(8);

  String sec = GDTK.run("Second: ");
  delay(500);
  sec = sec.substring(8);

  RTCtime_Now.Hours   = atoi(hour.c_str()); 
  RTCtime_Now.Minutes = atoi(min.c_str());
  RTCtime_Now.Seconds = atoi(sec.c_str());
  RTCDate.Year  = atoi(year.c_str());  
  RTCDate.Month = atoi(month.c_str());
  RTCDate.Date  = atoi(date.c_str());
  if (M5.Rtc.SetTime(&RTCtime_Now) && M5.Rtc.SetDate(&RTCDate)){
    M5.Lcd.setTextSize(1);
    M5.Lcd.setFreeFont(&EVA_24px);
    M5.Lcd.setTextColor(BLACK, ORANGE);
    M5.Lcd.drawString("Successfully set RTC",20, 100);
  } 
  else{
    M5.Lcd.setTextSize(1);
    M5.Lcd.setFreeFont(&EVA_24px);
    M5.Lcd.setTextColor(BLACK, RED);
    M5.Lcd.drawString("Fail to set RTC",20, 100);
  }
  delay(1000);
}
