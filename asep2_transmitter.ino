
#include <Wire.h>
#include <MPU6050.h>
#include <RH_ASK.h>
#include <SPI.h>
#include <math.h>

MPU6050 mpu;

// RF transmitter DATA = D12
RH_ASK driver(2000, 11, 12, 2);

float neutralPitch = 0;
float neutralRoll = 0;

void readAngles(float &pitch, float &roll) {
  int16_t ax, ay, az;
  int16_t gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  pitch = atan2(-ax, sqrt((float)ay * ay +
                          (float)az * az)) * 180.0 / PI;

  roll = atan2(ay, az) * 180.0 / PI;
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 CONNECTION FAILED");
    while (1);
  }

  if (!driver.init()) {
    Serial.println("RF INIT FAILED");
    while (1);
  }

  Serial.println("Keep your hand steady for calibration");

  float pitchSum = 0;
  float rollSum = 0;

  for (int i = 0; i < 50; i++) {
    float pitch, roll;
    readAngles(pitch, roll);

    pitchSum += pitch;
    rollSum += roll;

    delay(50);
  }

  neutralPitch = pitchSum / 50.0;
  neutralRoll = rollSum / 50.0;

  Serial.println("Calibration complete");
}

void loop() {
  float pitch, roll;
  readAngles(pitch, roll);

  float adjustedPitch = pitch - neutralPitch;
  float adjustedRoll = roll - neutralRoll;

  char command = 'S';

  if (adjustedPitch > 15) {
    command = 'F';
  }
  else if (adjustedPitch < -15) {
    command = 'B';
  }
  else if (adjustedRoll > 15) {
    command = 'R';
  }
  else if (adjustedRoll < -15) {
    command = 'L';
  }

  driver.send((uint8_t *)&command, 1);
  driver.waitPacketSent();

  Serial.print("Pitch: ");
  Serial.print(adjustedPitch);
  Serial.print(" Roll: ");
  Serial.print(adjustedRoll);
  Serial.print(" Command: ");
  Serial.println(command);

  delay(100);
}
