#define PIR_PIN 27
#define LIGHT_PIN 25
#define FAN_PIN 26

unsigned long lastMotionTime = 0;
const unsigned long timeout = 120000; // 2 minutes

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);

  digitalWrite(LIGHT_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);

  Serial.println("Smart Classroom System Started");
}

void loop() {

  int motion = digitalRead(PIR_PIN);

  if (motion == HIGH) {

    lastMotionTime = millis();

    digitalWrite(LIGHT_PIN, HIGH);
    digitalWrite(FAN_PIN, HIGH);

    Serial.println("Person Detected - Lights and Fan ON");
  }

  else if (millis() - lastMotionTime >= timeout) {

    digitalWrite(LIGHT_PIN, LOW);
    digitalWrite(FAN_PIN, LOW);

    Serial.println("Room Empty - Lights and Fan OFF");
  }

  delay(200);
}
