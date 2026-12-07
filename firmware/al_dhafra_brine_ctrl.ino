#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- Pin Definitions ---
const int sensorPins[3] = {34, 35, 32}; // S-01, S-02, S-03 (ADC1 pins)
const int valvePins[3]  = {25, 26, 27}; // Relay IN1, IN2, IN3 (Active LOW)
const int airRelayPin   = 14;           // Relay IN4 for Air-Burst Backwash
const int pumpPwmPin    = 13;           // MOSFET PWM speed control
const int demoBtnPin    = 4;            // Pushbutton for manual backwash demo

// --- Calibration & Thresholds ---
const float SALINITY_HIGH_PPT = 50.0;   // Open valve above 50 ppt
const float SALINITY_LOW_PPT  = 46.0;   // Hysteresis: close valve below 46 ppt
const float CAL_FACTOR        = 0.032;  // Adjust during bench test with known salt water

// --- PWM Settings (ESP32 Arduino Core 3.x) ---
const int PWM_FREQ = 5000;
const int PWM_RES  = 8; // 0 - 255

bool valveOpen[3]    = {false, false, false};
float salinityPPT[3] = {0.0, 0.0, 0.0};
unsigned long lastBackwash = 0;
const unsigned long BACKWASH_INTERVAL = 3600000UL; // Auto air-burst every 1 hr

void setup() {
  Serial.begin(115200);
  pinMode(demoBtnPin, INPUT_PULLUP);
  pinMode(airRelayPin, OUTPUT);
  digitalWrite(airRelayPin, HIGH); // Relay OFF (Active LOW)

  for (int i = 0; i < 3; i++) {
    pinMode(valvePins[i], OUTPUT);
    digitalWrite(valvePins[i], HIGH); // Valves CLOSED
  }

  ledcAttach(pumpPwmPin, PWM_FREQ, PWM_RES);
  ledcWrite(pumpPwmPin, 0);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed");
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 24);
  display.println("AL DHAFRA LAGOON");
  display.setCursor(10, 38);
  display.println("SMART BRINE SYSTEM");
  display.display();
  delay(2000);
}

float readSalinityPPT(int pin) {
  long sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogRead(pin);
    delay(2);
  }
  float avgADC = sum / 20.0;
  float voltage = (avgADC / 4095.0) * 3.3;
  float ppt = voltage * 1000.0 * CAL_FACTOR;
  return constrain(ppt, 0.0, 130.0);
}

void runAirBurstBackwash() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(12, 20);
  display.println("AIR-BURST BACKWASH");
  display.setCursor(18, 36);
  display.println("CLEANING SCREENS...");
  display.display();

  ledcWrite(pumpPwmPin, 0);
  for (int i = 0; i < 3; i++) {
    digitalWrite(valvePins[i], LOW); // Open all valves for air purge
  }
  delay(1500);

  digitalWrite(airRelayPin, LOW);  // Air pump ON
  delay(6000);                     // 6-second bubble blast
  digitalWrite(airRelayPin, HIGH); // Air pump OFF

  for (int i = 0; i < 3; i++) {
    digitalWrite(valvePins[i], HIGH); // Close valves
    valveOpen[i] = false;
  }
  delay(1500);
  lastBackwash = millis();
}

void loop() {
  if (digitalRead(demoBtnPin) == LOW || (millis() - lastBackwash > BACKWASH_INTERVAL)) {
    runAirBurstBackwash();
  }

  int activeZones = 0;
  for (int i = 0; i < 3; i++) {
    salinityPPT[i] = readSalinityPPT(sensorPins[i]);

    if (!valveOpen[i] && salinityPPT[i] >= SALINITY_HIGH_PPT) {
      valveOpen[i] = true;
    } else if (valveOpen[i] && salinityPPT[i] <= SALINITY_LOW_PPT) {
      valveOpen[i] = false;
    }

    digitalWrite(valvePins[i], valveOpen[i] ? LOW : HIGH);
    if (valveOpen[i]) activeZones++;
  }

  int pwmDuty = 0;
  int speedPct = 0;
  if (activeZones == 1) {
    pwmDuty = 115; speedPct = 35;
  } else if (activeZones == 2) {
    pwmDuty = 180; speedPct = 68;
  } else if (activeZones == 3) {
    pwmDuty = 255; speedPct = 100;
  }
  ledcWrite(pumpPwmPin, pwmDuty);

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("AL DHAFRA BRINE CTRL");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  for (int i = 0; i < 3; i++) {
    display.setCursor(0, 15 + (i * 12));
    display.print("S-0");
    display.print(i + 1);
    display.print(": ");
    display.print(salinityPPT[i], 1);
    display.print(" ppt [");
    display.print(valveOpen[i] ? "OPEN" : "SHUT");
    display.print("]");
  }

  display.drawLine(0, 52, 128, 52, SSD1306_WHITE);
  display.setCursor(0, 55);
  display.print("SOLAR VFD PUMP: ");
  display.print(speedPct);
  display.print("%");
  display.display();

  delay(500);
}
