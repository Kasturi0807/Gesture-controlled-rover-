
#include <Wire.h>
#include <I2Cdev.h>
#include <MPU6050.h>

#include <RH_ASK.h>
#include <SPI.h>

MPU6050 mpu;

// RF: speed, RX pin, TX pin
RH_ASK driver(2000, 11, 12);

int16_t ax, ay, az;
int16_t gx, gy, gz;

float neutralPitch = 0;
float neutralRoll = 0;

float pitch, roll;

const float GESTURE_THRESHOLD = 15.0;
const float STOP_THRESHOLD = 8.0;

char command = 'S';

void setup()
{
  Serial.begin(9600);
  Wire.begin();

  mpu.initialize();

  if (!mpu.testConnection())
  {
    Serial.println("MPU6050 NOT CONNECTED");
    while (1);
  }

  if (!driver.init())
  {
    Serial.println("RF INITIALIZATION FAILED");
    while (1);
  }

  Serial.println("MPU6050 Connected");
  Serial.println("RF Transmitter Ready");

  // Adaptive neutral-position calibration
  Serial.println("Keep your hand in neutral position");
  delay(2000);

  float pitchSum = 0;
  float rollSum = 0;

  for (int i = 0; i < 100; i++)
  {
    readSensor();

    pitchSum += pitch;
    rollSum += roll;

    delay(20);
  }

  neutralPitch = pitchSum / 100.0;
  neutralRoll = rollSum / 100.0;

  Serial.println("Calibration Complete");
  Serial.println("Start giving gestures");
}

void readSensor()
{
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  pitch = atan2(-ax, sqrt((float)ay * ay +
                          (float)az * az)) * 180.0 / PI;

  roll = atan2(ay, az) * 180.0 / PI;
}

void loop()
{
  readSensor();

  // Adjust readings according to neutral position
  float adjustedPitch = pitch - neutralPitch;
  float adjustedRoll = roll - neutralRoll;

  // Gesture recognition
  if (adjustedPitch > GESTURE_THRESHOLD)
  {
    command = 'F';
  }
  else if (adjustedPitch < -GESTURE_THRESHOLD)
  {
    command = 'B';
  }
  else if (adjustedRoll > GESTURE_THRESHOLD)
  {
    command = 'R';
  }
  else if (adjustedRoll < -GESTURE_THRESHOLD)
  {
    command = 'L';
  }
  else if (abs(adjustedPitch) < STOP_THRESHOLD &&
           abs(adjustedRoll) < STOP_THRESHOLD)
  {
    command = 'S';
  }
  else
  {
    command = 'S';
  }

  // Send command through RF
  driver.send((uint8_t *)&command, 1);
  driver.waitPacketSent();

  Serial.print("Pitch: ");
  Serial.print(adjustedPitch);

  Serial.print(" | Roll: ");
  Serial.print(adjustedRoll);

  Serial.print(" | Command: ");
  Serial.println(command);

  delay(100);
}
