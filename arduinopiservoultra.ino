#include <Servo.h>

#define TRIG_PIN 9
#define ECHO_PIN 10
#define SERVO_PIN 6

Servo myServo;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(0);   // initial position
}

void loop() {

  long duration;
  float distance;

  // Trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // Convert to cm
  distance = duration * 0.0343 / 2;

  // Servo control
  int servoAngle = 0;

  if (distance > 0 && distance < 10) {
    servoAngle = 90;
    myServo.write(90);
  } else {
    servoAngle = 0;
    myServo.write(0);
  }

  // Send JSON to Raspberry Pi
  Serial.print("{\"distance\":");
  Serial.print(distance);
  Serial.print(",\"servo\":");
  Serial.print(servoAngle);
  Serial.println("}");

  delay(200);
}