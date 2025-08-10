#include <AFMotor.h>
#include <Servo.h>
#include <SoftwareSerial.h>

// Bluetooth (HC-05)
SoftwareSerial BT(11, 12); // RX, TX

// Motors
AF_DCMotor leftMotor(1);
AF_DCMotor rightMotor(2);

// Ultrasonic
const int trigPin = 9;
const int echoPin = 10;

// Servo
Servo scanServo;
const int servoPin = 6;

// Indicators
const int ledPin = 13;
const int buzzerPin = 7;

// FSM
enum State { STATE_FORWARD, SCANNING, AVOID_LEFT, AVOID_RIGHT, STOPPED };
State currentState = STATE_FORWARD;

unsigned long lastActionTime = 0;
unsigned long actionInterval = 0;
String lastTurn = "NONE";

const int distanceThreshold = 20;
int centerDist, leftDist, rightDist;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  leftMotor.setSpeed(200);
  rightMotor.setSpeed(200);

  scanServo.attach(servoPin);
  scanServo.write(90); // Center
}

void loop() {
  switch (currentState) {

    case STATE_FORWARD:
      centerDist = getDistanceAtAngle(90);
      digitalWrite(ledPin, LOW);
      digitalWrite(buzzerPin, LOW);

      log("FORWARD", centerDist);
      moveForward();

      if (centerDist <= distanceThreshold) {
        currentState = SCANNING;
      }
      break;

    case SCANNING:
      stopMotors();
      digitalWrite(ledPin, HIGH);
      digitalWrite(buzzerPin, LOW);
      log("SCANNING", centerDist);

      leftDist = getDistanceAtAngle(150);
      delay(300);
      rightDist = getDistanceAtAngle(30);
      delay(300);

      log("LEFT", leftDist);
      log("RIGHT", rightDist);

      if (leftDist > distanceThreshold || rightDist > distanceThreshold) {
        currentState = (leftDist > rightDist) ? AVOID_LEFT : AVOID_RIGHT;
        lastActionTime = millis();
        actionInterval = 600;
      } else {
        currentState = STOPPED;
      }

      scanServo.write(90);
      break;

    case AVOID_LEFT:
      turnLeft();
      if (millis() - lastActionTime > actionInterval) {
        currentState = STATE_FORWARD;
        lastTurn = "LEFT";
      }
      break;

    case AVOID_RIGHT:
      turnRight();
      if (millis() - lastActionTime > actionInterval) {
        currentState = STATE_FORWARD;
        lastTurn = "RIGHT";
      }
      break;

    case STOPPED:
      stopMotors();
      digitalWrite(ledPin, HIGH);
      digitalWrite(buzzerPin, HIGH);
      log("STOPPED", 0);
      
      if (lastTurn == "LEFT") {
        turnLeft();
      } else if (lastTurn == "RIGHT") {
        turnRight();
      }
      delay(700);
      currentState = STATE_FORWARD;
      break;
  }
}

// ------------------ Movement ------------------

void moveForward() {
  leftMotor.run(FORWARD);
  rightMotor.run(FORWARD);
}

void turnLeft() {
  leftMotor.run(BACKWARD);
  rightMotor.run(FORWARD);
}

void turnRight() {
  leftMotor.run(FORWARD);
  rightMotor.run(BACKWARD);
}

void stopMotors() {
  leftMotor.run(RELEASE);
  rightMotor.run(RELEASE);
}

// ------------------ Ultrasonic ------------------

int getDistanceAtAngle(int angle) {
  scanServo.write(angle);
  delay(400);

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;
  return constrain(distance, 0, 200);
}

// ------------------ Logging ------------------

void log(String state, int distance) {
  String msg = "[" + state + "] Dist: " + String(distance) + " cm";
  Serial.println(msg);
  BT.println(msg);  // Send to phone over Bluetooth
}
