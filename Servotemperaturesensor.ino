#include <OneWire.h>
#include <DallasTemperature.h>
#include <Servo.h>

#define ONE_WIRE_BUS 2
#define SERVO_PIN 9

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

Servo myServo;

void setup() {
  Serial.begin(9600);

  sensors.begin();

  myServo.attach(SERVO_PIN);
  myServo.write(0);   // Initial position

  Serial.print("Devices Found: ");
  Serial.println(sensors.getDeviceCount());
}

void loop() {

  sensors.requestTemperatures();

  float tempC = sensors.getTempCByIndex(0);

  if (tempC == DEVICE_DISCONNECTED_C) {

    Serial.println("DS18B20 Not Connected");

  } else {

    Serial.print("Temperature: ");
    Serial.print(tempC);
    Serial.println(" C");

    if (tempC >= 30.0) {

      myServo.write(90);   // Rotate servo to 90°

      Serial.println("Servo = 90 Degrees");

    } else {

      myServo.write(0);    // Return servo to 0°

      Serial.println("Servo = 0 Degrees");
    }
  }

  delay(1000);
}