#include <SoftwareSerial.h>

// Arduino D2 as RX, D11 as TX
// ESP32 TX0 -> Arduino D2
SoftwareSerial espSerial(2, 11);

// Motor A
const int ENA = 9;
const int IN1 = 8;
const int IN2 = 7;

// Motor B
const int IN3 = 6;
const int IN4 = 5;
const int ENB = 3;

int motorSpeed = 150;  // Lower speed for easier observation

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopCar();

  Serial.println("Arduino Motor Command Receiver Start");
}

void loop() {
  if (espSerial.available()) {
    char command = espSerial.read();

    // Only accept valid commands
    if (command == 'F' || command == 'S' || command == 'B' || command == 'L' || command == 'R') {
      Serial.print("Valid command received: ");
      Serial.println(command);

      runCommand(command);
    } 
    else {
      // Ignore garbage characters
      Serial.print("Ignored invalid character: ");
      Serial.println(command);
    }
  }
}

void runCommand(char command) {
  if (command == 'F') {
    Serial.println("Action: Forward");
    moveForward();
    delay(3000);
    stopCar();
    Serial.println("Action: Stop");
    delay(2000);
  } 
  else if (command == 'B') {
    Serial.println("Action: Backward");
    moveBackward();
    delay(3000);
    stopCar();
    Serial.println("Action: Stop");
    delay(2000);
  } 
  else if (command == 'L') {
    Serial.println("Action: Turn Left");
    turnLeft();
    delay(3000);
    stopCar();
    Serial.println("Action: Stop");
    delay(2000);
  } 
  else if (command == 'R') {
    Serial.println("Action: Turn Right");
    turnRight();
    delay(3000);
    stopCar();
    Serial.println("Action: Stop");
    delay(2000);
  } 
  else if (command == 'S') {
    Serial.println("Action: Stop");
    stopCar();
    delay(2000);
  }
}

void moveForward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnLeft() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}