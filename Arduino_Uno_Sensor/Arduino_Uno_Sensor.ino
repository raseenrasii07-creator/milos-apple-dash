// HC-SR04 on Arduino Uno: TRIG D9, ECHO D10, VCC 5V, GND GND.
const int TRIG = 9;
const int ECHO = 10;
bool armed = true;
int farReadings = 0;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  digitalWrite(TRIG, LOW);
  Serial.begin(115200);
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 30000UL);
  float cm = us * 0.0343f / 2.0f;

  if (us && cm >= 2 && cm < 10) {
    farReadings = 0;
    if (armed) {
      Serial.println("JUMP");
      armed = false;
    }
  } else if (!us || cm >= 12) {
    // Require three readings away from the sensor before rearming.
    if (++farReadings >= 3) { armed = true; farReadings = 0; }
  } else {
    farReadings = 0;
  }
  delay(60);
}

