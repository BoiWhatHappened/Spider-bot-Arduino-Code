// === Ultrasonic Sensor Pins ===
#define TRIG_LEFT 2
#define ECHO_LEFT 3
#define TRIG_FRONT 4
#define ECHO_FRONT 5
#define TRIG_RIGHT 6
#define ECHO_RIGHT 7

// === L293D Motor Driver Connections ===
// Left motor controlled by IN1 & IN2
#define IN2 8
#define IN1 10
// Right motor controlled by IN3 & IN4
#define IN4 12
#define IN3 13
// Enable pins control speed (PWM)
#define ENA 9
#define ENB 11

// === Read Distance Function ===
long readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  long distance = duration * 0.034 / 2; // convert to cm
  return distance;
}

// === Movement Functions (2-wire motors) ===
void moveForward() {
  // Left motor backward, right motor forward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
    // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  // Left motor forward, right motor backward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// === Setup ===
void setup() {
  Serial.begin(9600);

  // Ultrasonic sensors
  pinMode(TRIG_FRONT, OUTPUT);
  pinMode(ECHO_FRONT, INPUT);
  pinMode(TRIG_LEFT, OUTPUT);
  pinMode(ECHO_LEFT, INPUT);
  pinMode(TRIG_RIGHT, OUTPUT);
  pinMode(ECHO_RIGHT, INPUT);

  // Motor control pins
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Motor speed
  analogWrite(ENA, 180);
  analogWrite(ENB, 180);
}

// === Main Loop ===
void loop() {
  long frontDist = readDistance(TRIG_FRONT, ECHO_FRONT);
  long leftDist  = readDistance(TRIG_LEFT, ECHO_LEFT);
  long rightDist = readDistance(TRIG_RIGHT, ECHO_RIGHT);

  Serial.print("Front: "); Serial.print(frontDist);
  Serial.print("  Left: "); Serial.print(leftDist);
  Serial.print("  Right: "); Serial.println(rightDist);

  // Obstacle detection logic
  if (frontDist > 15 && frontDist > 0) {
    moveForward();
    if(rightDist < 15 && rightDist > 0){
      turnLeft();
      Serial.print("going left");
    }else{
      turnRight();
      Serial.print("going right");

      }
  }else{
    moveBackward();
    Serial.print("going back");
    }

  delay(100);
  }