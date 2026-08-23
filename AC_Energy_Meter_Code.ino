#include <LiquidCrystal.h>

// =====================================================
// LCD 16x2
// RS, E, D4, D5, D6, D7
// =====================================================
LiquidCrystal lcd(13, 12, 11, 10, 9, 8);

// =====================================================
// INPUT PINS
// =====================================================
const int acInPin_Main    = A2;
const int batteryPin_Main = A3;
const int currentPin_Main = A4;
const int acOutPin_Main   = A5;
const int pvPin           = A0;
const int piPin           = A1;

// =====================================================
// OUTPUT PINS
// =====================================================
const int bvPort       = 7;
const int bvPort2      = 6;
const int lowBattPort  = 2;
const int overloadPort = 4;
const int acStatusPort = 3;

// =====================================================
// PWM
// =====================================================
const int pwmPin5 = 5;

int pwmValue = 0;
const int pwmStep = 5;

unsigned long pwmPrevMillis = 0;
const unsigned long pwmInterval = 50;

bool pwmRunning = false;

// =====================================================
// CALIBRATION
// =====================================================
float acScale = 100.0;
float batteryScale = 60.0;
float currentSensitivity = 0.025;

// =====================================================
// ENERGY
// =====================================================
float pe = 0.0;

#define AC_OUT_LIMIT 300.0

int status = 0;

// =====================================================
// LCD PAGE
// =====================================================
unsigned long lcdPageMillis = 0;
const unsigned long lcdPageInterval = 4000;

int lcdPage = 0;
int lastDisplayState = -1;

// =====================================================
// PE TIMER
// =====================================================
unsigned long pePrevMillis = 0;
const unsigned long peInterval = 1000;

// =====================================================
// LAST DISPLAY VALUES
// =====================================================
String lastAC = "";
String lastOUT = "";
String lastBV = "";
String lastCHA = "";

String lastPV = "";
String lastPI = "";
String lastPW = "";
String lastPE = "";

String lastLowBV = "";

// =====================================================
// FORMAT VALUE
// Removes trailing .0
// =====================================================
String formatValue(float value) {

  String s = String(value, 1);

  if (s.endsWith(".0")) {
    s.remove(s.length() - 2);
  }

  return s;
}

// =====================================================
// PRINT FIELD
// =====================================================
void printField(int col, int row, String text, int width) {

  if (text.length() > width) {
    text = text.substring(0, width);
  }

  lcd.setCursor(col, row);
  lcd.print(text);

  for (int i = text.length(); i < width; i++) {
    lcd.print(" ");
  }
}

// =====================================================
// PAGE 1
//
// AC / OUT
// BV / CHA
// =====================================================
void showPage1(float ac, float out, float bv, float cha) {

  lcd.clear();

  String acText =
    "AC=" + String(ac, 0) + "V";

  String outText =
    "OUT=" + String(out, 0) + "V";

  String bvText =
    "BV=" + formatValue(bv) + "V";

  String chaText =
    "CHA=" + formatValue(cha) + "A";

  printField(0, 0, acText, 8);
  printField(8, 0, outText, 8);

  printField(0, 1, bvText, 8);
  printField(8, 1, chaText, 8);

  lastAC = acText;
  lastOUT = outText;
  lastBV = bvText;
  lastCHA = chaText;
}

// =====================================================
// UPDATE PAGE 1
// =====================================================
void updatePage1(float ac, float out, float bv, float cha) {

  String acText =
    "AC=" + String(ac, 0) + "V";

  String outText =
    "OUT=" + String(out, 0) + "V";

  String bvText =
    "BV=" + formatValue(bv) + "V";

  String chaText =
    "CHA=" + formatValue(cha) + "A";

  if (acText != lastAC) {
    printField(0, 0, acText, 8);
    lastAC = acText;
  }

  if (outText != lastOUT) {
    printField(8, 0, outText, 8);
    lastOUT = outText;
  }

  if (bvText != lastBV) {
    printField(0, 1, bvText, 8);
    lastBV = bvText;
  }

  if (chaText != lastCHA) {
    printField(8, 1, chaText, 8);
    lastCHA = chaText;
  }
}

// =====================================================
// PAGE 2
//
// PV / PI
// PW / PE
// =====================================================
void showPage2(float pv, float pi, float pw, float energy) {

  lcd.clear();

  String pvText =
    "PV=" + formatValue(pv) + "V";

  String piText =
    " PI=" + formatValue(pi) + "A";

  String pwText =
    "PW=" + formatValue(pw) + "W";

  String peText =
    " PE=" + String(energy, 2);

  printField(0, 0, pvText, 8);
  printField(8, 0, piText, 8);

  printField(0, 1, pwText, 8);
  printField(8, 1, peText, 8);

  lastPV = pvText;
  lastPI = piText;
  lastPW = pwText;
  lastPE = peText;
}

// =====================================================
// UPDATE PAGE 2
// =====================================================
void updatePage2(float pv, float pi, float pw, float energy) {

  String pvText =
    "PV=" + formatValue(pv) + "V";

  String piText =
    " PI=" + formatValue(pi) + "A";

  String pwText =
    "PW=" + formatValue(pw) + "W";

  String peText =
    " PE=" + String(energy, 2);

  if (pvText != lastPV) {
    printField(0, 0, pvText, 8);
    lastPV = pvText;
  }

  if (piText != lastPI) {
    printField(8, 0, piText, 8);
    lastPI = piText;
  }

  if (pwText != lastPW) {
    printField(0, 1, pwText, 8);
    lastPW = pwText;
  }

  if (peText != lastPE) {
    printField(8, 1, peText, 8);
    lastPE = peText;
  }
}

// =====================================================
// LOW BATTERY
// =====================================================
void showLowBattery(float bv) {

  lcd.clear();

  lcd.setCursor(2, 0);
  lcd.print(" LOW BATTERY");

  lcd.setCursor(3, 1);
  lcd.print("  BV=");
  lcd.print(formatValue(bv));
  lcd.print("V");

  lastLowBV = formatValue(bv);
}

// =====================================================
// UPDATE LOW BATTERY
// =====================================================
void updateLowBattery(float bv) {

  String newBV = formatValue(bv);

  if (newBV != lastLowBV) {

    lcd.setCursor(3, 1);
    lcd.print("BV=");
    lcd.print(formatValue(bv));
    lcd.print("V   ");

    lastLowBV = newBV;
  }
}

// =====================================================
// OVERLOAD
// =====================================================
void showOverload(float out) {

  lcd.clear();

  lcd.setCursor(4, 0);
  lcd.print("OVERLOAD");

  lcd.setCursor(3, 1);
  lcd.print("   OUT=  ");
  lcd.print(out,   0);
  lcd.print("    V");
}

// =====================================================
// SETUP
// =====================================================
void setup() {

  // 16x2 LCD
  lcd.begin(16, 2);

  lcd.noCursor();
  lcd.noBlink();

  analogReference(DEFAULT);

  // Output pins
  pinMode(bvPort, OUTPUT);
  pinMode(bvPort2, OUTPUT);
  pinMode(lowBattPort, OUTPUT);
  pinMode(overloadPort, OUTPUT);
  pinMode(acStatusPort, OUTPUT);

  // PWM
  pinMode(pwmPin5, OUTPUT);

  analogWrite(pwmPin5, 0);

  digitalWrite(acStatusPort, HIGH);

  // ===================================================
  // STARTUP SCREEN
  // ===================================================

  lcd.clear();

  lcd.setCursor(5, 0);
  lcd.print("I.VOLT");

  lcd.setCursor(0, 1);
  lcd.print(" MPPT TECHNOLOGY");

  delay(5000);

  lcd.clear();

  lcdPageMillis = millis();
  pePrevMillis = millis();

  lastDisplayState = -1;
}

// =====================================================
// LOOP
// =====================================================
void loop() {

  // ===================================================
  // READ ADC
  // ===================================================

  float acInRaw =
    analogRead(acInPin_Main);

  float acOutRaw =
    analogRead(acOutPin_Main);

  float batteryRaw =
    analogRead(batteryPin_Main);

  float currentRaw =
    analogRead(currentPin_Main);

  float pvRaw =
    analogRead(pvPin);

  float piRaw =
    analogRead(piPin);

  // ===================================================
  // CONVERT VALUES
  // ===================================================

  float acInVolts =
    (acInRaw / 1023.0) *
    5.0 *
    acScale;

  float acOutVolts =
    (acOutRaw / 1023.0) *
    5.0 *
    acScale;

  float batteryVolts =
    (batteryRaw / 1023.0) *
    5.0 *
    batteryScale;

  float voltageOut =
    (currentRaw / 1023.0) *
    5.0;

  // ===================================================
  // CHARGING CURRENT
  // ===================================================

  float chargingAmps;

  if (abs(voltageOut - 2.5) < 0.05) {

    chargingAmps = 0;

  } else {

    chargingAmps =
      (voltageOut - 2.5) /
      currentSensitivity;

    if (chargingAmps < 0) {
      chargingAmps = 0;
    }
  }

  // ===================================================
  // PV
  // ===================================================

  float pv =
    (pvRaw / 1023.0) *
    5.0 *
    acScale;

  // ===================================================
  // PI
  // ===================================================

  float pi =
    ((piRaw / 1023.0) *
     5.0) /
    currentSensitivity;

  if (pi < 0) {
    pi = 0;
  }

  // ===================================================
  // POWER
  // ===================================================

  float pp =
    pv * pi;

  // ===================================================
  // PE
  // ===================================================

  unsigned long peNow = millis();

  if (peNow - pePrevMillis >= peInterval) {

    pePrevMillis = peNow;

    pe +=
      pp *
      ((0.5 / 3600.0) / 250.0);
  }

  // ===================================================
  // OVERLOAD
  // ===================================================

  status =
    (acOutVolts > AC_OUT_LIMIT) ? 1 : 0;

  // ===================================================
  // BV PORT 1
  // ===================================================

  if (batteryVolts >= 56.0) {

    digitalWrite(bvPort, HIGH);

  } else if (batteryVolts <= 46.0) {

    digitalWrite(bvPort, LOW);
  }

  // ===================================================
  // BV PORT 2
  // ===================================================

  if (batteryVolts >= 60.0) {

    digitalWrite(bvPort2, HIGH);

  } else if (batteryVolts <= 57.0) {

    digitalWrite(bvPort2, LOW);
  }

  // ===================================================
  // AC STATUS
  // ===================================================

  digitalWrite(
    acStatusPort,
    acInVolts > 50.0 ? LOW : HIGH
  );

  // ===================================================
  // PWM START
  // ===================================================

  if (
    batteryVolts > 44.0 &&
    pwmRunning == false
  ) {

    pwmRunning = true;
    pwmValue = 0;
    pwmPrevMillis = millis();
  }

  // ===================================================
  // BATTERY DISCONNECTED
  // ===================================================

  if (batteryVolts < 5.0) {

    pwmRunning = false;
    pwmValue = 0;

    analogWrite(pwmPin5, 0);
  }

  // ===================================================
  // SMOOTH PWM
  // ===================================================

  if (pwmRunning) {

    unsigned long pwmNow = millis();

    if (pwmNow - pwmPrevMillis >= pwmInterval) {

      pwmPrevMillis = pwmNow;

      pwmValue += pwmStep;

      if (pwmValue >= 255) {

        pwmValue = 255;
        pwmRunning = false;
      }

      analogWrite(
        pwmPin5,
        pwmValue
      );
    }
  }

  // ===================================================
  // BATTERY DISPLAY VALUE
  // ===================================================

  float displayBV =
    round(batteryVolts / 2.0) * 2.0;

  // ===================================================
  // LOW BATTERY
  // ===================================================

  if (
    status == 0 &&
    batteryVolts <= 40.0
  ) {

    digitalWrite(lowBattPort, HIGH);
    digitalWrite(overloadPort, LOW);

    if (lastDisplayState != 2) {

      showLowBattery(displayBV);

      lastDisplayState = 2;

    } else {

      updateLowBattery(displayBV);
    }
  }

  // ===================================================
  // OVERLOAD
  // ===================================================

  else if (status != 0) {

    digitalWrite(overloadPort, HIGH);
    digitalWrite(lowBattPort, LOW);

    if (lastDisplayState != 3) {

      showOverload(acOutVolts);

      lastDisplayState = 3;
    }
  }

  // ===================================================
  // NORMAL OPERATION
  // ===================================================

  else {

    digitalWrite(lowBattPort, LOW);
    digitalWrite(overloadPort, LOW);

    // =================================================
    // PAGE SWITCH EVERY 4 SECONDS
    // =================================================

    unsigned long lcdNow = millis();

    if (lcdNow - lcdPageMillis >= lcdPageInterval) {

      lcdPageMillis = lcdNow;

      lcdPage++;

      if (lcdPage > 1) {
        lcdPage = 0;
      }

      lastDisplayState = -1;
    }

    // =================================================
    // PAGE 1
    // =================================================

    if (lcdPage == 0) {

      if (lastDisplayState != 0) {

        showPage1(
          acInVolts,
          acOutVolts,
          displayBV,
          chargingAmps
        );

        lastDisplayState = 0;

      } else {

        updatePage1(
          acInVolts,
          acOutVolts,
          displayBV,
          chargingAmps
        );
      }
    }

    // =================================================
    // PAGE 2
    // =================================================

    else {

      if (lastDisplayState != 1) {

        showPage2(
          pv,
          pi,
          pp,
          pe
        );

        lastDisplayState = 1;

      } else {

        updatePage2(
          pv,
          pi,
          pp,
          pe
        );
      }
    }
  }
}