/*
  🌡️📅 ESP32 Mini Weather Clock with OLED, AHT10 & DS3231
  ---------------------------------------------------------
  This project creates a mini weather clock that displays:
    - Real-time clock (hour, minute, second)
    - Date (day/month/year)
    - Temperature and humidity using AHT10 sensor
  Data is shown on a 0.96" OLED display (128x64).

  💡 Components:
  - ESP32 / ESP32-C3
  - OLED Display 0.96" I2C (SSD1306)
  - AHT10 Temperature & Humidity Sensor
  - RTC DS3231 (Real Time Clock module)

  🧩 Wiring (I2C connection):
  SDA (ESP32 pin 21) -> SDA (OLED + AHT10 + DS3231)
  SCL (ESP32 pin 20) -> SCL (OLED + AHT10 + DS3231)
  3V3 -> VCC
  GND -> GND

  Baud rate: 115200
*/

#include <Wire.h>
#include <Adafruit_AHT10.h>      // Temperature & humidity sensor library
#include <Adafruit_SSD1306.h>    // OLED display library
#include "RTClib.h"              // Real-Time Clock (DS3231) library

#define SDA_PIN 21
#define SCL_PIN 20
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_AHT10 aht;
RTC_DS3231 rtc;

// ===== Function: Draw centered text =====
void drawCenteredText(const char *text, int y, int size = 1) {
  display.setTextSize(size);
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  int x = (SCREEN_WIDTH - w) / 2;
  display.setCursor(x, y);
  display.print(text);
}

// ===== Simple icons (8x8 pixels) =====
const unsigned char iconTemp[] PROGMEM = {
  0x18,0x24,0x24,0x24,0x24,0x3C,0x24,0x18
}; // Thermometer icon

const unsigned char iconHum[] PROGMEM = {
  0x08,0x14,0x22,0x22,0x36,0x1C,0x1C,0x08
}; // Water drop icon

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  // ===== Initialize AHT10 =====
  if (!aht.begin()) {
    Serial.println("⚠️ AHT10 not detected! Check wiring or I2C address.");
  } else {
    Serial.println("✅ AHT10 ready.");
  }

  // ===== Initialize DS3231 RTC =====
  if (!rtc.begin()) {
    Serial.println("⚠️ DS3231 not detected! Check wiring or module.");
    while (1);
  } else {
    Serial.println("✅ DS3231 ready.");

    // 👉 Uncomment one of the following lines if the time is incorrect.
    //    Run once to set the correct time, then comment it out again.

    // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));   // Set time from computer compile time
    // rtc.adjust(DateTime(2025, 10, 7, 18, 11, 00));    // Manual time set (year, month, day, hour, minute, second)
  }

  // ===== Initialize OLED =====
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("⚠️ OLED not found (check I2C address 0x3C or 0x3D).");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  // Startup screen
  drawCenteredText("Mini Weather Clock", 20, 1);
  display.display();
  delay(2000);
}

void loop() {
  // ==== Read sensors ====
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp);

  // ==== Read real-time clock ====
  DateTime now = rtc.now();

  // ==== Clear display ====
  display.clearDisplay();

  // ===== Display Time =====
  char timeStr[10];
  sprintf(timeStr, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());
  drawCenteredText(timeStr, 0, 2);

  // ===== Display Date =====
  char dateStr[20];
  sprintf(dateStr, "%02d/%02d/%04d", now.day(), now.month(), now.year());
  drawCenteredText(dateStr, 26, 1);

  // ===== Display Temperature =====
  display.drawBitmap(16, 46, iconTemp, 8, 8, SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(28, 46);
  display.print(temp.temperature, 1);
  display.write(247);  // Degree symbol
  display.print("C");

  // ===== Display Humidity =====
  display.drawBitmap(82, 46, iconHum, 8, 8, SSD1306_WHITE);
  display.setCursor(94, 46);
  display.print(humidity.relative_humidity, 0);
  display.print("%");

  display.display();
  delay(1000);  // Update every second
}

/*
  🧠 Notes:
  - AHT10 uses the I2C protocol to send temperature and humidity data.
  - DS3231 has a backup battery that keeps time even when power is off.
  - OLED SSD1306 provides a 128x64 pixel display.

  🔧 Tips:
  - If time is incorrect after reboot: check the backup battery on DS3231.
  - If the OLED shows nothing: try changing I2C address 0x3C to 0x3D.
  - Use Serial Monitor (115200 baud) to view status messages.

  🎨 Customization ideas:
  - Add a logo or splash screen animation on startup.
  - Add scrolling text or fading transitions for a more dynamic look.
  - Display min/max temperature and humidity records.

  ✅ Project complete!
*/
