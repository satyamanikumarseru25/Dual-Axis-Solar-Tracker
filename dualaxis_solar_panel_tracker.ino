#include <Servo.h>

// ---------- Servos ----------
Servo horizontal;          // azimuth servo
Servo vertical;            // elevation servo
const int H_PIN = 12;      // horizontal servo signal pin
const int V_PIN = 11;      // vertical servo signal pin

int servoh = 90;
int servov = 90;

const int H_MIN = 10,  H_MAX = 170;
const int V_MIN = 30,  V_MAX = 150;

// If the panel turns AWAY from the light on an axis, change 1 to -1
const int H_DIR = 1;
const int V_DIR = 1;

// ---------- LDRs ----------
const int ldrlt = A0;      // top-left
const int ldrrt = A1;      // top-right
const int ldrld = A2;      // down-left
const int ldrrd = A3;      // down-right

// ---------- Tuning ----------
const int tolV  = 40;      // vertical dead-band
const int tolH  = 40;      // horizontal dead-band
const int dtime = 25;      // ms between steps

int readLDR(int pin) {
  long sum = 0;
  for (int i = 0; i < 4; i++) sum += analogRead(pin);
  return sum / 4;
}

void setup() {
  Serial.begin(9600);

  horizontal.attach(H_PIN);
  vertical.attach(V_PIN);

  horizontal.write(servoh);
  vertical.write(servov);
  delay(500);
}

void loop() {
  int lt = readLDR(ldrlt);
  int rt = readLDR(ldrrt);
  int ld = readLDR(ldrld);
  int rd = readLDR(ldrrd);

  int avt = (lt + rt) / 2;
  int avd = (ld + rd) / 2;
  int avl = (lt + ld) / 2;
  int avr = (rt + rd) / 2;

  int dvert  = avt - avd;
  int dhoriz = avl - avr;

  // Vertical axis: move only if the difference is outside the dead-band
  if (abs(dvert) > tolV) {
    if (dvert > 0) servov += V_DIR;
    else           servov -= V_DIR;
    servov = constrain(servov, V_MIN, V_MAX);
    vertical.write(servov);
  }

  // Horizontal axis: move only if the difference is outside the dead-band
  if (abs(dhoriz) > tolH) {
    if (dhoriz > 0) servoh -= H_DIR;
    else            servoh += H_DIR;
    servoh = constrain(servoh, H_MIN, H_MAX);
    horizontal.write(servoh);
  }

  // Debug output
  Serial.print("LT:"); Serial.print(lt);
  Serial.print(" RT:"); Serial.print(rt);
  Serial.print(" LD:"); Serial.print(ld);
  Serial.print(" RD:"); Serial.print(rd);
  Serial.print(" | dV:"); Serial.print(dvert);
  Serial.print(" dH:"); Serial.print(dhoriz);
  Serial.print(" | V:"); Serial.print(servov);
  Serial.print(" H:"); Serial.println(servoh);

  delay(dtime);
}
