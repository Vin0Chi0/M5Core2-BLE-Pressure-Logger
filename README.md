# M5Core2 BLE Pressure Sensor & Logger

這是一款以 **M5Stack Core2 (ESP32)** 為核心的壓力感測與記錄系統。整合了 MPRLS 壓力感測器，不僅能在裝置螢幕上即時顯示次數與壓力狀態，更能將訓練資料寫入 SD 卡，並透過 **BLE (藍牙低功耗)** 將即時數據或歷史檔案傳送至手機端。

## 主要功能 (Features)

*   **訓練與記錄雙模式 (Train & Record)**：
    *   `TRAIN 模式`：單純作為即時顯示壓力與所花時間的螢幕。
    *   `RECORD 模式`：當偵測到的壓力超過預設門檻 (Threshold) 時，會將達成次數、組數、花費時間記錄成純文字檔 (`.txt`) 並存入 SD 卡。
*   **多重藍牙通訊 (BLE Modes)**：
    *   `RealTime`：傳送即時的壓力值、組數與次數給連線的設備，並支援 RTC (Real-Time Clock) 時間同步校正。
    *   `File Transfer`：允許遠端設備讀取 SD 卡內的歷史日誌檔名與內容。
*   **本機 SD 卡儲存**：依照每天的日期建立獨立的日誌檔案 (如 `20250322.txt`)，並會統計每日總次數至 `TotalLog.txt`。
*   **自訂圖形化使用者介面 (UI)**：包含客製化的數字字體 (Sprites)、觸控鍵盤設定選單與電池電量動態顯示。

## 硬體需求 (Hardware Requirements)

*   [M5Stack Core2](https://m5stack.com/collections/m5-core/products/m5stack-core2-esp32-iot-development-kit)
*   Adafruit MPRLS Ported Pressure Sensor (壓力感測器)
*   MicroSD 卡 (FAT32 格式，用於儲存日誌檔)

## 軟體依賴 (Dependencies)

請確保您的 Arduino IDE 安裝了以下函式庫：
*   `M5Core2` (v0.1.0 或更新版本)
*   `Adafruit_MPRLS`
*   ESP32 內建藍牙函式庫 (`BLEDevice`, `BLEServer`, `BLEUtils`, `BLE2902`)

## 使用說明 (Usage)

1.  **Button A**：開啟螢幕上的小鍵盤，可手動設定並校正 M5Core2 內部的時鐘 (RTC)。
2.  **Button B**：在 `TRAIN` (訓練) 與 `RECORD` (記錄) 兩種工作模式之間切換。
3.  **Button C (長按 2 秒)**：喚出藍牙模式選單，可選擇開啟 `RealTime`, `File Transfer` 或關閉藍牙 (`BLE Off`)。

## 專案架構 (Project Structure)
*   `20250225_withBLE.ino`: 主程式進入點，負責所有的硬體初始化與主要邏輯迴圈。
*   `GDTouchKeyboard.cpp / .h`: 觸控鍵盤的實作碼。
*   `batPower.c / batRect.c`: 電池電量圖示。
*   `digNumber*.c / Number*.c`: 數字與時間顯示的字型圖檔。
