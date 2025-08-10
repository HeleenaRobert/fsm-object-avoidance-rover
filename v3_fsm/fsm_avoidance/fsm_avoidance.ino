#include <AFMotor.h>
#include <Servo.h>

// Motors
AF_DCMotor leftMotor(1);
AF_DCMotor rightMotor(2);

// Ultrasonic sensor
const int trigPin = 9;
const int echoPin = 10;

// Servo
Servo scanServo;
const int servoPin = 6;

// LED for status
const int ledPin = 13;

// FSM states
enum State { STATE_FORWARD, SCANNING, AVOID_LEFT, AVOID_RIGHT, STOPPED };
State currentState = STATE_FORWARD;

// Timers
unsigned long lastActionTime = 0;
unsigned long actionInterval = 0;

// Path memory
String lastTurn = "NONE";

// Thresholds
const int distanceThreshold = 20;
int centerDist, leftDist, rightDist;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);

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

      Serial.println("[FORWARD] Distance: " + String(centerDist));
      moveForward();

      if (centerDist <= distanceThreshold) {
        currentState = SCANNING;
      }
      break;

    case SCANNING:
      stopMotors();
      digitalWrite(ledPin, HIGH);
      Serial.println("[SCANNING] Obstacle Detected");

      leftDist = getDistanceAtAngle(150);
      delay(300);
      rightDist = getDistanceAtAngle(30);
      delay(300);

      Serial.println("Left: " + String(leftDist) + " | Right: " + String(rightDist));

      if (leftDist > distanceThreshold || rightDist > distanceThreshold) {
        currentState = (leftDist > rightDist) ? AVOID_LEFT : AVOID_RIGHT;
        lastActionTime = millis();
        actionInterval = 600;
      } else {
        currentState = STOPPED;
      }

      scanServo.write(90); // reset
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
      Serial.println("[STOPPED] Blocked both sides");
      // Use last known good turn direction to retry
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

// ---------------- Motor Functions ----------------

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

// ---------------- Sensor Functions ----------------

int getDistanceAtAngle(int angle) {
  scanServo.write(angle);
  delay(400);  // Wait for servo
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  return constrain(distance, 0, 200); // limit to reasonable range
}
