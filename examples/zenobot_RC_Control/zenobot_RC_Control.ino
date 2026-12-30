/*
   Program Bluetooth Robot (Arduino Nano)
   - Kontrol RC Car: F, B, L, R, S, G, I, H, J
   - Kontrol Kecepatan: 0-9, q
   - Motor kiri = pin 6 (FWD), 9 (BWD)
   - Motor kanan = pin 5 (FWD), 10 (BWD)
   - Hardware Serial (Pin 0, 1)
*/

int pin_L_fwd = 6;
int pin_L_bwd = 9;

int pin_R_fwd = 5;
int pin_R_bwd = 10;

int speedLevel = 100;  // Default speed (0-255)

void setup() {
  Serial.begin(9600);

  pinMode(pin_L_fwd, OUTPUT);
  pinMode(pin_L_bwd, OUTPUT);
  pinMode(pin_R_fwd, OUTPUT);
  pinMode(pin_R_bwd, OUTPUT);
  setMotor(0, 0);

  delay(100);
  Serial.println("Robot Bluetooth Ready");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();

    // KONTROL KECEPATAN
    if (c >= '0' && c <= '9') {
      speedLevel = map(c - '0', 0, 9, 0, 230);
      return;
    }

    if (c == 'q' || c == 'Q') {
      speedLevel = 150;
      return;
    }

    // KONTROL MOTOR
    if (c == 'F') setMotor(-speedLevel, speedLevel);           // maju
    else if (c == 'B') setMotor(speedLevel, -speedLevel);      // mundur
    else if (c == 'L') setMotor(speedLevel, speedLevel);       // kiri
    else if (c == 'R') setMotor(-speedLevel, -speedLevel);     // kanan
    else if (c == 'G') setMotor(-speedLevel / 2, speedLevel);  // maju kiri
    else if (c == 'I') setMotor(-speedLevel, speedLevel / 2);  // maju kanan
    else if (c == 'H') setMotor(speedLevel / 2, -speedLevel);  // mundur kiri
    else if (c == 'J') setMotor(speedLevel, -speedLevel / 2);  // mundur kanan
    else if (c == 'S') setMotor(0, 0);                         // stop
  }
}

void setMotor(int motorKiri, int motorKanan) {
  if (motorKiri > 0) {
    analogWrite(pin_L_fwd, motorKiri);
    analogWrite(pin_L_bwd, 0);
  } else if (motorKiri < 0) {
    analogWrite(pin_L_fwd, 0);
    analogWrite(pin_L_bwd, -motorKiri);
  } else {
    analogWrite(pin_L_fwd, 0);
    analogWrite(pin_L_bwd, 0);
  }

  if (motorKanan > 0) {
    analogWrite(pin_R_fwd, motorKanan);
    analogWrite(pin_R_bwd, 0);
  } else if (motorKanan < 0) {
    analogWrite(pin_R_fwd, 0);
    analogWrite(pin_R_bwd, -motorKanan);
  } else {
    analogWrite(pin_R_fwd, 0);
    analogWrite(pin_R_bwd, 0);
  }
}
