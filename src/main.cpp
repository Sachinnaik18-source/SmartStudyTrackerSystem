#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

// Pin Definitions
const int ldrPin = 34;
const int buzzerPin = 25;

// Thresholds
const int lightThreshold = 1500;
const int postureThreshold = 6000;

// Variables
unsigned long startTime;
unsigned long studyTime;

void setup() {
  Serial.begin(115200);

  Wire.begin();
  mpu.initialize();

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  if (mpu.testConnection()) {
    Serial.println("MPU6050 Connected");
  } else {
    Serial.println("MPU6050 Connection Failed");
  }

  startTime = millis();

  Serial.println("==================================");
  Serial.println(" SMART STUDY TRACKER STARTED");
  Serial.println("==================================");
}

void loop() {

  int ldrValue = analogRead(ldrPin);

  int16_t ax, ay, az;
  int16_t gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  studyTime = (millis() - startTime) / 1000;

  bool alert = false;

  Serial.println("------------------------------");

  Serial.print("Study Time: ");
  Serial.print(studyTime);
  Serial.println(" sec");

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  Serial.print("Acceleration X: ");
  Serial.println(ax);

  Serial.print("Acceleration Y: ");
  Serial.println(ay);

  Serial.print("Acceleration Z: ");
  Serial.println(az);

  if (ldrValue < lightThreshold) {
    Serial.println("Low Light Detected");
    alert = true;
  } else {
    Serial.println("Light Level Good");
  }

  if (abs(ax) > postureThreshold || abs(ay) > postureThreshold) {
    Serial.println("Poor Posture Detected");
    alert = true;
  } else {
    Serial.println("Posture Good");
  }

  if (alert) {
    digitalWrite(buzzerPin, HIGH);
    delay(500);
    digitalWrite(buzzerPin, LOW);
  }

  delay(1000);
}