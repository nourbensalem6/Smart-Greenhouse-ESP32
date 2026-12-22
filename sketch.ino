
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHTesp.h"

#define DHT_PIN 15
#define SOIL_PIN 34
#define RELAY_PIN 26
#define LED_PIN 27

#define DRY_LIMIT 30

DHTesp dhtSensor;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Greenhouse");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();
}

void loop() {
  // Read temperature and humidity
  TempAndHumidity data = dhtSensor.getTempAndHumidity();

  // Read soil moisture
  int soilValue = analogRead(SOIL_PIN);
  int moisture = map(soilValue, 0, 4095, 0, 100);

  // Check soil condition
  bool drySoil = (moisture < DRY_LIMIT);

  // Automatic irrigation control
  if (drySoil) {
    digitalWrite(RELAY_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }

  // Display data on LCD
  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 0);

  lcd.print("T:");
  lcd.print(data.temperature, 1);
  lcd.print("C H:");
  lcd.print(data.humidity, 0);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);

  lcd.print("Soil:");
  lcd.print(moisture);
  lcd.print("% P:");

  if (drySoil) {
    lcd.print("ON ");
  } else {
    lcd.print("OFF");
  }

  // Display system status on Serial Monitor
  Serial.println("---- GREENHOUSE STATUS ----");

  Serial.print("Temperature: ");
  Serial.print(data.temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(data.humidity);
  Serial.println(" %");

  Serial.print("Soil Moisture: ");
  Serial.print(moisture);
  Serial.println(" %");

  Serial.print("Pump: ");
  Serial.println(drySoil ? "ON" : "OFF");

  Serial.println("---------------------------");

  delay(2000);
}
