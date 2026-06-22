#define TRIG_PIN 9
#define ECHO_PIN 10
#define BUZZER_PIN 6

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {

  long duration;
  float distance;

  // Trigger ultrasonic
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  distance = duration * 0.0343 / 2;

  String status = "NORMAL";

  // HIGH PITCH ALARM CONDITION
  if (distance > 0 && distance < 3) {
    status = "HIGH";

    // 🔊 HIGH PITCH SOUND (increase frequency)
    tone(BUZZER_PIN, 4000);   // 4kHz = higher pitch
  } 
  else {
    noTone(BUZZER_PIN);
  }

  // Send JSON to Raspberry Pi
  Serial.print("{\"distance\":");
  Serial.print(distance);
  Serial.print(",\"status\":\"");
  Serial.print(status);
  Serial.println("\"}");

  delay(300);
}