#include <OneWire.h>
#include <DallasTemperature.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>
#include <LiquidCrystal_I2C.h>

#define ONE_WIRE_BUS 2
#define MOTOR_PIN 9
#define BUZZER_PIN 8

#define TRIG_PIN 6
#define ECHO_PIN 7

// GPS
SoftwareSerial gpsSerial(4, 3);

// GSM
SoftwareSerial gsm(10, 11);

TinyGPSPlus gps;

LiquidCrystal_I2C lcd(0x27, 16, 2);

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

String phoneNumber = "+919048341502";

bool alertSent = false;

void setup()
{
  Serial.begin(9600);

  gpsSerial.begin(9600);
  gsm.begin(9600);

  sensors.begin();

  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();
}

float getHeight()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);

  return duration * 0.0343 / 2.0;
}

void sendSMS(String msg)
{
  gsm.println("AT+CMGF=1");
  delay(1000);

  gsm.print("AT+CMGS=\"");
  gsm.print(phoneNumber);
  gsm.println("\"");

  delay(1000);

  gsm.print(msg);

  delay(500);

  gsm.write(26);

  delay(5000);
}

void loop()
{
  while (gpsSerial.available())
  {
    gps.encode(gpsSerial.read());
  }

  sensors.requestTemperatures();

  float tempC = sensors.getTempCByIndex(0);

  float height = getHeight();

  double latitude = 0.0;
  double longitude = 0.0;

  if (gps.location.isValid())
  {
    latitude = gps.location.lat();
    longitude = gps.location.lng();
  }

  // Send data to Raspberry Pi
  Serial.print(tempC);
  Serial.print(",");
  Serial.print(height);
  Serial.print(",");
  Serial.print(latitude, 6);
  Serial.print(",");
  Serial.println(longitude, 6);

  // LCD Screen 1
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Temp:");
  lcd.print(tempC,1);
  lcd.print("C");

  lcd.setCursor(0,1);
  lcd.print("Lat:");
  lcd.print(latitude,2);

  delay(2000);

  // LCD Screen 2
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Lon:");
  lcd.print(longitude,2);

  lcd.setCursor(0,1);
  lcd.print("H:");
  lcd.print(height,1);
  lcd.print("cm");

  delay(2000);

  if(tempC > 38.0)
  {
    digitalWrite(MOTOR_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);

    if(!alertSent && gps.location.isValid())
    {
      String sms =
      "ALERT!\n"
      "Temp: " + String(tempC,1) + " C\n" +
      "Height: " + String(height,1) + " cm\n" +
      "Lat: " + String(latitude,6) + "\n" +
      "Lon: " + String(longitude,6) + "\n" +
      "https://maps.google.com/?q=" +
      String(latitude,6) + "," +
      String(longitude,6);

      sendSMS(sms);

      alertSent = true;
    }
  }
  else
  {
    digitalWrite(MOTOR_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    alertSent = false;
  }

  delay(1000);
}