
#include <RH_ASK.h>
#include <SPI.h>

// RF receiver DATA = D11
RH_ASK driver(2000, 11, 12, 2);

// Ultrasonic sensor
#define TRIG 8
#define ECHO 9

// L298N motor driver
#define ENA 5
#define IN1 4
#define IN2 7
#define ENB 3
#define IN3 6
#define IN4 10

char command = 'S';
unsigned long lastCommandTime = 0;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();

  if (!driver.init()) {
    Serial.println("RF INIT FAILED");
  } else {
    Serial.println("RF READY");
  }
}

void loop() {
  uint8_t buffer[RH_ASK_MAX_MESSAGE_LEN];
  uint8_t buflen = sizeof(buffer);

  if (driver.recv(buffer, &buflen) && buflen > 0) {
    command = (char)buffer[0];
    lastCommandTime = millis();

    Serial.print("Received: ");
    Serial.println(command);
  }

  // Stop if RF communication is lost
  if (millis() - lastCommandTime > 500) {
    command = 'S';
  }

  long distance = getDistance();

  // Stop forward movement if an obstacle is closer than 20 cm
  if (command == 'F' && distance > 0 && distance < 20) {
    stopMotors();
    Serial.println("OBSTACLE DETECTED");
    return;
  }

  switch (command) {
    case 'F':
      forward();
      break;

    case 'B':
      backward();
      break;

    case 'L':
      left();
      break;

    case 'R':
      right();
      break;

    default:
      stopMotors();
      break;
  }

  delay(50);
}

long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

void forward() {
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
