#include <Servo.h>

Servo myServo;

float temperature;

void setup() {
  Serial.begin(9600);

  myServo.attach(9);
  myServo.write(0);

  Serial.println("Enter Temperature:");
}

void loop() {

  if (Serial.available() > 0) {

    temperature = Serial.parseFloat();

    Serial.print("Temperature Entered: ");
    Serial.println(temperature);

    if (temperature > 38.0) {

      myServo.write(90);

      Serial.println("Servo Rotated to 90 Degrees");
    }
    else {

      myServo.write(0);

      Serial.println("Servo Returned to 0 Degrees");
    }
  }
}