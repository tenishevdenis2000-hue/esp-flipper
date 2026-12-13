#include <TFT_eSPI.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRsend.h>
#include <SPI.h>
#include <SD.h>

// --- Пины ---
#define IR_RECEIVE_PIN 26
#define IR_SEND_PIN    25

// Пины для SD-модуля (HSPI)
#define SD_CS    13
#define SD_SCK   14
#define SD_MOSI  15
#define SD_MISO  27

// Объекты
TFT_eSPI tft = TFT_eSPI();
IRrecv irrecv(IR_RECEIVE_PIN);
IRsend irsend(IR_SEND_PIN);
decode_results results;

// Отдельная шина SPI для SD, чтобы не мешать экрану
SPIClass sdSPI(HSPI);

void setup() {
  Serial.begin(115200);
  delay(1000); // Даем время порту открыться

  // 1. Инициализация экрана
  tft.init();
  tft.setRotation(1); // Альбомная ориентация
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("ESP32 Flipper");

  tft.setTextSize(1);
  tft.setCursor(10, 40);
  tft.println("Initializing...");

  // 2. Инициализация SD-карты
  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS, sdSPI)) {
    Serial.println("SD Card Mount Failed");
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.setCursor(10, 60);
    tft.println("SD Card: FAILED");
  } else {
    Serial.println("SD Card Initialized");
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setCursor(10, 60);
    tft.println("SD Card: OK");
  }

  // 3. Инициализация ИК
  irrecv.enableIRIn();
  irsend.begin();
  
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(10, 100);
  tft.println("IR Ready.");
  tft.setCursor(10, 115);
  tft.println("Point remote at sensor...");
}

void loop() {
  // Обработка ИК-сигнала
  if (irrecv.decode(&results)) {
    // Очищаем нижнюю часть экрана
    tft.fillRect(0, 140, 240, 100, TFT_BLACK); 
    
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setCursor(10, 140);
    tft.print("Protocol: ");
    tft.println(results.decode_type);
    
    tft.setCursor(10, 160);
    tft.print("Code: 0x");
    tft.println(results.value, HEX);

    // Вывод в Serial для отладки
    Serial.print("Received: 0x");
    Serial.println(results.value, HEX);
    Serial.print("Bits: ");
    Serial.println(results.bits);

    irrecv.resume(); // Принимаем следующий сигнал
  }
}
