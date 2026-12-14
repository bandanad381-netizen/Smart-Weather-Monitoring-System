
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <DHT.h>

#define DHT_PIN 2
#define DHT_TYPE DHT11
#define LDR_PIN A0

hd44780_I2Cexp lcd;
DHT dht(DHT_PIN,DHT_TYPE);

void setup() {
  
  lcd.begin(16,2);
  lcd.backlight();
  dht.begin();

  lcd.setCursor(0,0);
  lcd.print("Weather");
  lcd.setCursor(0,1);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {
  
  float Temp = dht.readTemperature();
  float humidity = dht.readHumidity();
  int ldr = analogRead(LDR_PIN);

  if(isnan(Temp) || isnan (humidity))
  {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Sensor Error");
    lcd.setCursor(0,1);
    lcd.print("Check Wiring");
    delay(2000);
    return;
  }

  int Humidity = (int)humidity;
  int lightPercent = map(ldr,0,1023,0,100);
  lightPercent = constrain(lightPercent,0,100);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("T: ");
  lcd.print(Temp);
  lcd.print("C H:");
  lcd.print(Humidity);
  lcd.print("%");

  lcd.setCursor(0,1);
  lcd.print("Light: ");
  lcd.print(lightPercent);
  lcd.print("%");

  delay(2000);
}
