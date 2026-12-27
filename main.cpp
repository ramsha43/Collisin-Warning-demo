#include <Arduino.h>

// Pins
const int TRIG = 5, ECHO = 18;
const int GREEN = 25, YELLOW = 26, RED = 27, BUZZER = 14;

// Warning limits
const float DANGER_CM = 30, CAUTION_CM = 100;
const float DANGER_TTC = 1.5, CAUTION_TTC = 3.0;   // seconds
const float MIN_SPEED = 10;                        // cm/s, ignore small noise

enum State { SAFE, CAUTION, DANGER, FAULT };
const char* NAMES[] = {"SAFE", "CAUTION", "DANGER", "FAULT"};

State state = SAFE;
float hist[3];
int count = 0, fails = 0;
float lastDist = -1, speed = 0;
unsigned long lastSample = 0;

// Returns distance in cm, or -1 if there is no valid echo
float readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 30000);
  if (us == 0) return -1;
  float cm = us / 58.0;
  return (cm >= 2 && cm <= 410) ? cm : -1;
}

float median3(float a, float b, float c) {
  return max(min(a, b), min(max(a, b), c));
}

State decide(float d, float v) {
  float ttc = (v > MIN_SPEED) ? d / v : 999;       // time to collision
  if (d <= DANGER_CM || ttc <= DANGER_TTC) return DANGER;
  if (d <= CAUTION_CM || ttc <= CAUTION_TTC) return CAUTION;
  return SAFE;
}

void updateOutputs() {
  unsigned long t = millis();
  bool slow = (t / 300) % 2;
  bool fast = (t / 100) % 2;

  digitalWrite(GREEN, state == SAFE);
  digitalWrite(YELLOW, state == CAUTION || (state == FAULT && slow));
  digitalWrite(RED, state == DANGER || (state == FAULT && !slow));

  if (state == CAUTION && slow) tone(BUZZER, 1000);
  else if (state == DANGER && fast) tone(BUZZER, 2000);
  else if (state == FAULT && slow) tone(BUZZER, 400);
  else noTone(BUZZER);
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(RED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  if (millis() - lastSample >= 100) {
    unsigned long now = millis();
    float dt = (now - lastSample) / 1000.0;
    lastSample = now;

    float raw = readDistance();
    if (raw < 0) {
      if (++fails >= 5) {                          // sensor cannot be trusted
        state = FAULT;
        count = 0;
        lastDist = -1;
        speed = 0;
        Serial.println("FAULT: no valid echo");
      }
    } else {
      fails = 0;
      hist[count % 3] = raw;
      count++;
      float d = (count >= 3) ? median3(hist[0], hist[1], hist[2]) : raw;
      if (lastDist >= 0) speed = 0.7 * speed + 0.3 * (lastDist - d) / dt;
      lastDist = d;
      state = decide(d, speed);
      Serial.printf("Dist: %.1f cm  Speed: %.1f cm/s  State: %s\n", d, speed, NAMES[state]);
    }
  }
  updateOutputs();
}
