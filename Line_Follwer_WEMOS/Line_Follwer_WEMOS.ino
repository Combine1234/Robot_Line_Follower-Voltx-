// ====== Motor pins ======
const int enableRightMotor = 13;
const int rightMotorPin1 = 5;
const int rightMotorPin2 = 12;

const int enableLeftMotor = 18;
const int leftMotorPin1 = 23;
const int leftMotorPin2 = 19;

// ====== IR sensor pins ======
const int IR_SENSOR_LEFT = 33;   // A1 = GPIO33
const int IR_SENSOR_RIGHT = 32;  // A2 = GPIO32

// ====== Parameters ======
const int BASE_SPEED = 130;
const float Kp = 0.2;
const int THRESHOLD = 500;

String lastState = "Forward";  // จดจำคำสั่งล่าสุด
String prevState = "Forward";  // ตรวจสอบการเปลี่ยนแปลง state

void setup() {
  Serial.begin(115200);

  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);
  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);
}

void loop() {
  int leftVal = analogRead(IR_SENSOR_LEFT);
  int rightVal = analogRead(IR_SENSOR_RIGHT);

  bool leftOnLine = (leftVal < THRESHOLD);
  bool rightOnLine = (rightVal < THRESHOLD);

  // ==============================
  // 1️⃣ ทั้งสองอยู่บนเส้นขาว
  // ==============================
  if (leftOnLine && rightOnLine) {
    lastState = "Forward";
  }
  // ==============================
  // 2️⃣ ซ้ายหลุด ขวาอยู่บนเส้น -> เลี้ยวซ้าย
  // ==============================
  else if (!leftOnLine && rightOnLine) {
    lastState = "TurnLeft";
  }
  // ==============================
  // 3️⃣ ขวาหลุด ซ้ายอยู่บนเส้น -> เลี้ยวขวา
  // ==============================
  else if (leftOnLine && !rightOnLine) {
    lastState = "TurnRight";
  }
  // ==============================
  // 4️⃣ ทั้งสองหลุด -> ทำคำสั่งล่าสุด
  // ==============================
  // lastState จะไม่เปลี่ยน
  // (prevState จะช่วยหน่วงเวลาเปลี่ยนทิศ)
  
  // ==============================
  // ตรวจสอบการเปลี่ยนแปลง state
  // ==============================
  if (lastState != prevState) {
    delay(10); // หน่วงสั้น ๆ ให้ smooth
    prevState = lastState;
  }

  // ==============================
  // ขับมอเตอร์ตาม state
  // ==============================
  if (lastState == "Forward") driveForward(BASE_SPEED, BASE_SPEED);
  else if (lastState == "TurnLeft") turnLeftSmooth();
  else if (lastState == "TurnRight") turnRightSmooth();

  // Debug monitor
  Serial.print("L: "); Serial.print(leftVal);
  Serial.print("  R: "); Serial.print(rightVal);
  Serial.print("  Last: "); Serial.println(lastState);

  delay(5); // loop delay ปกติ
}

// ====== Functions ======
void driveForward(int leftPWM, int rightPWM) {
  analogWrite(enableLeftMotor, leftPWM);
  digitalWrite(leftMotorPin1, HIGH);
  digitalWrite(leftMotorPin2, LOW);

  analogWrite(enableRightMotor, rightPWM);
  digitalWrite(rightMotorPin1, HIGH);
  digitalWrite(rightMotorPin2, LOW);
}

void turnLeftSmooth() {
  analogWrite(enableLeftMotor, BASE_SPEED * 0.6);
  digitalWrite(leftMotorPin1, LOW);
  digitalWrite(leftMotorPin2, HIGH);

  analogWrite(enableRightMotor, BASE_SPEED);
  digitalWrite(rightMotorPin1, HIGH);
  digitalWrite(rightMotorPin2, LOW);
}

void turnRightSmooth() {
  analogWrite(enableLeftMotor, BASE_SPEED);
  digitalWrite(leftMotorPin1, HIGH);
  digitalWrite(leftMotorPin2, LOW);

  analogWrite(enableRightMotor, BASE_SPEED * 0.6);
  digitalWrite(rightMotorPin1, LOW);
  digitalWrite(rightMotorPin2, HIGH);
}
