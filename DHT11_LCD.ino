#include <Wire.h> // giao tiếp I2C SDA, SCL
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// =============== OLED ===============
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ============== DHT11 ===============
#define DHT11_Pin 15
#define DHT_TYPE DHT11

DHT dht(DHT11_Pin, DHT_TYPE);

// ============== SETUP ===============
void setup() {
  Serial.begin(115200);
  // Khoi tao I2C
  // SDA Pin 21
  // SCL Pin 22
  Wire.begin(21, 22);
  // Khoi tao OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Khong tìm thay OLED!");

    while(1);
  }

  // Khoi tao DHT11
  dht.begin();

  // Man hinh khoi dong
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(20, 25);
  display.println("ESP STARTING");
  display.display();

  delay(5000);

}

void loop() {
  float tem = dht.readTemperature();
  float hum = dht.readHumidity();
  if (isnan(tem) || isnan(hum)) {
    Serial.println("Loi cam bien DHT11");

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(20, 25);
    display.println("DHT11 ERROR!");
    display.display();

    delay(2000);
    return;
  }

  // Xuat du lieu
  Serial.print("Nhiet Do: ");
  Serial.print(tem);
  Serial.println(" C");

  Serial.print("Do Am: ");
  Serial.print(hum);
  Serial.print(" %");

  // Xoa man hinh

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Tieu de
  display.setTextSize(1);
  display.setCursor(20, 0);
  display.println("ESP32 - DHT11");

  display.drawLine(0, 12, 128, 12, SSD1306_WHITE);

  // Nhiet do
  display.setCursor(0, 20);
  display.setTextSize(1);
  display.println("Nhiet Do: ");
  display.setCursor(0, 32);
  display.setTextSize(2);
  display.print(tem, 1);
  display.print(" C");

  display.setCursor(0, 55);
  display.setTextSize(1);
  display.print("Do Am: ");
  display.print(hum, 0);
  display.print(" %");

  display.display();
  delay(2000);
}
