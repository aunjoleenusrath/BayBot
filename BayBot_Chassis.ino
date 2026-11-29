// Ultrasonic sensor pins (Using Analog pins as Digital)
#define S1Trig A0
#define S1Echo A1
#define S2Trig A2
#define S2Echo A3
#define S3Trig A4
#define S3Echo A5

// Motor control pins (L298N Driver Configuration)
#define LEFT_MOTOR_EN 6
#define LEFT_MOTOR_PIN1 7
#define LEFT_MOTOR_PIN2 8

#define RIGHT_MOTOR_EN 5
#define RIGHT_MOTOR_PIN1 9
#define RIGHT_MOTOR_PIN2 10

// Distance thresholds
#define MAX_DISTANCE 40
#define MIN_DISTANCE_BACK 5

// Maximum motor speed
#define MAX_SPEED 100

void setup() {
  pinMode(LEFT_MOTOR_EN, OUTPUT);
  pinMode(RIGHT_MOTOR_EN, OUTPUT);
  pinMode(LEFT_MOTOR_PIN1, OUTPUT);
  pinMode(LEFT_MOTOR_PIN2, OUTPUT);
  pinMode(RIGHT_MOTOR_PIN1, OUTPUT);
  pinMode(RIGHT_MOTOR_PIN2, OUTPUT);

  pinMode(S1Trig, OUTPUT);
  pinMode(S2Trig, OUTPUT);
  pinMode(S3Trig, OUTPUT);
  pinMode(S1Echo, INPUT);
  pinMode(S2Echo, INPUT);
  pinMode(S3Echo, INPUT);

  Serial.begin(9600);
}

void loop() {
  int frontDistance = readDistance(S1Trig, S1Echo);
  int leftDistance = readDistance(S2Trig, S2Echo);
  int rightDistance = readDistance(S3Trig, S3Echo);

  Serial.print("F: "); Serial.print(frontDistance);
  Serial.print(" | L: "); Serial.print(leftDistance);
  Serial.print(" | R: "); Serial.println(rightDistance);

  // 1. Safety: Jodi front distance 5cm ru kom thae -> backward (jente crash na hue)
  if (frontDistance < MIN_DISTANCE_BACK) {
    moveBackward();
    Serial.println("Action: backward");
    delay(300);
  }
  // 2. Jodi Front sensor 40cm ba kom distance dekhiba -> Forward
  else if (frontDistance <= MAX_DISTANCE) {
    moveForward();
    Serial.println("Action: forward");
  }
  // 3. Jodi Left sensor 40cm ba kom distance dekhiba -> Turn Left
  else if (leftDistance <= MAX_DISTANCE) {
    turnLeft();
    Serial.println("Action: turn left");
  }
  // 4. Jodi Right sensor 40cm ba kom distance dekhiba -> Turn Right
  else if (rightDistance <= MAX_DISTANCE) {
    turnRight();
    Serial.println("Action: turn right");
  }
  // 5. Jodi tinoti sensor bi 40cm ru beshi distance dekhibe -> Stop
  else {
    stop();
    Serial.println("Action: stop");
  }

  delay(100);
}

// --- SENSOR FUNCTION ---
int readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long t = pulseIn(echoPin, HIGH, 30000);

  if (t == 0) {
    return MAX_DISTANCE + 10;
  }
  return t / 29 / 2;
}

// --- MOTOR CONTROL FUNCTIONS ---
void moveForward() {
  analogWrite(LEFT_MOTOR_EN, MAX_SPEED);
  digitalWrite(LEFT_MOTOR_PIN1, HIGH);
  digitalWrite(LEFT_MOTOR_PIN2, LOW);
  analogWrite(RIGHT_MOTOR_EN, MAX_SPEED);
  digitalWrite(RIGHT_MOTOR_PIN1, HIGH);
  digitalWrite(RIGHT_MOTOR_PIN2, LOW);
}

void moveBackward() {
  analogWrite(LEFT_MOTOR_EN, MAX_SPEED);
  digitalWrite(LEFT_MOTOR_PIN1, LOW);
  digitalWrite(LEFT_MOTOR_PIN2, HIGH);
  analogWrite(RIGHT_MOTOR_EN, MAX_SPEED);
  digitalWrite(RIGHT_MOTOR_PIN1, LOW);
  digitalWrite(RIGHT_MOTOR_PIN2, HIGH);
}

void turnRight() {
  analogWrite(LEFT_MOTOR_EN, MAX_SPEED);
  digitalWrite(LEFT_MOTOR_PIN1, HIGH);
  digitalWrite(LEFT_MOTOR_PIN2, LOW);
  analogWrite(RIGHT_MOTOR_EN, MAX_SPEED);
  digitalWrite(RIGHT_MOTOR_PIN1, LOW);
  digitalWrite(RIGHT_MOTOR_PIN2, HIGH);
}

void turnLeft() {
  analogWrite(LEFT_MOTOR_EN, MAX_SPEED);
  digitalWrite(LEFT_MOTOR_PIN1, LOW);
  digitalWrite(LEFT_MOTOR_PIN2, HIGH);
  analogWrite(RIGHT_MOTOR_EN, MAX_SPEED);
  digitalWrite(RIGHT_MOTOR_PIN1, HIGH);
  digitalWrite(RIGHT_MOTOR_PIN2, LOW);
}

void stop() {
  analogWrite(LEFT_MOTOR_EN, 0);
  digitalWrite(LEFT_MOTOR_PIN1, LOW);
  digitalWrite(LEFT_MOTOR_PIN2, LOW);
  analogWrite(RIGHT_MOTOR_EN, 0);
  digitalWrite(RIGHT_MOTOR_PIN1, LOW);
  digitalWrite(RIGHT_MOTOR_PIN2, LOW);
}
