/*
 * Pocketone – Hardware Test Sketch
 * Board: Waveshare ESP32-S3-Zero 
 *        "ESP32S3 Dev Module"
 *
 * Libraries (Library Manager):
 *   - Adafruit MPR121
 *   - Adafruit SSD1306 + Adafruit GFX 
 *
 * !!! ALL PIN NUMBERS ARE PLACEHOLDERS
 */

#include <Wire.h>
#include <Adafruit_MPR121.h>

// ---------------- enable / disable tests ----------------
#define TEST_TOUCH    1   // Capacitives
#define TEST_ANALOG   1   // FSRs + faders
#define TEST_ENCODERS 1
#define TEST_BUTTONS  1
#define TEST_OLED     1

// ---------------- I2C ----------------
#define PIN_SDA 8
#define PIN_SCL 9

// ---------------- MPR121 ----------------
// ADDR pin: GND=0x5A, VCC=0x5B, SDA=0x5C, SCL=0x5D
#define MPR_A_ADDR 0x5A   // keys 0-11
#define MPR_B_ADDR 0x5B   // key 12 
#define NUM_KEYS   13

// ---------------- Analog (FSR + Fader) ----------------
#define USE_MUX 1          // 1 = CD74HC4067, 0 = direct ADC pins
#if USE_MUX
  #define PIN_MUX_SIG 1    // must be an ADC1 pin (GPIO1..10)
  const uint8_t MUX_SEL[4] = {2, 4, 5, 6};      // S0..S3  (EN pin of the 4067 -> GND)
  // mux channel for each input:
  const uint8_t FSR_CH[8]   = {0, 1, 2, 3, 4, 5, 6, 7};
  const uint8_t FADER_CH[3] = {8, 9, 10};
#else
  const uint8_t FSR_PIN[8]   = {1, 2, 3, 4, 5, 6, 7, 10};
  const uint8_t FADER_PIN[3] = {11, 12, 13};    // careful: only GPIO1..10 are ADC1
#endif
#define FSR_THRESHOLD   150    // raw ADC (0..4095) above this = "pressed"
#define ANALOG_DEADBAND 40     // only report changes bigger than this

// ---------------- Encoders (EC11) ----------------
const uint8_t ENC_A[2]  = {38, 40};
const uint8_t ENC_B[2]  = {39, 41};
const uint8_t ENC_SW[2] = {42, 44};   // push switch, active LOW
// Avoid strapping pins (GPIO0, 3, 45, 46) and GPIO21 (onboard RGB LED on the S3-Zero)

// ---------------- Buttons ----------------
#define NUM_BUTTONS 8
const uint8_t BTN_PIN[NUM_BUTTONS] = {11, 12, 13, 14, 15, 16, 17, 18};  // to GND, internal pull-up
const char*   BTN_NAME[NUM_BUTTONS] = {"B1","B2","B3","Shift","F1","F2","F3","F4"};

// =========================================================
Adafruit_MPR121 mprA, mprB;
bool mprA_ok = false, mprB_ok = false;
uint16_t lastTouchA = 0, lastTouchB = 0;

int  lastFsr[8], lastFader[3];
bool fsrDown[8];

volatile int32_t encCount[2] = {0, 0};
uint8_t encState[2];
int32_t lastEncPrinted[2] = {0, 0};
bool    lastEncSw[2] = {true, true};

bool lastBtn[NUM_BUTTONS];

const char* KEY_NAME[NUM_KEYS] = {
  "C","C#","D","D#","E","F","F#","G","G#","A","A#","B","C2"
};

#if TEST_OLED
  #include <Adafruit_GFX.h>
  #include <Adafruit_SSD1306.h>
  Adafruit_SSD1306 oled(128, 64, &Wire, -1);
  bool oled_ok = false;
  char lastEvent[32] = "ready";
#endif

void logEvent(const char* fmt, ...) {
  char buf[64];
  va_list args; va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);
  Serial.println(buf);
#if TEST_OLED
  strncpy(lastEvent, buf, sizeof(lastEvent) - 1);
#endif
}

// ---------------- I2C scan ----------------
void i2cScan() {
  Serial.println("I2C scan:");
  int found = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  found 0x%02X", a);
      if (a >= 0x5A && a <= 0x5D) Serial.print("  (MPR121)");
      if (a == 0x3C || a == 0x3D) Serial.print("  (OLED)");
      Serial.println();
      found++;
    }
  }
  if (!found) Serial.println("  nothing found -> check SDA/SCL, pull-ups, 3V3");
}

// ---------------- Analog ----------------
int readAnalog(uint8_t idx, bool isFader) {
#if USE_MUX
  uint8_t ch = isFader ? FADER_CH[idx] : FSR_CH[idx];
  for (int i = 0; i < 4; i++) digitalWrite(MUX_SEL[i], (ch >> i) & 1);
  delayMicroseconds(10);              // let the mux settle
  analogRead(PIN_MUX_SIG);            // dummy read (ADC sample cap)
  return analogRead(PIN_MUX_SIG);
#else
  return analogRead(isFader ? FADER_PIN[idx] : FSR_PIN[idx]);
#endif
}

// ---------------- Encoder (polled quadrature state machine) ----------------
// EC11 = 4 state changes per detent -> divide by 4
const int8_t QDEC[16] = {0,-1,1,0, 1,0,0,-1, -1,0,0,1, 0,1,-1,0};

void pollEncoders() {
  for (int e = 0; e < 2; e++) {
    uint8_t s = (digitalRead(ENC_A[e]) << 1) | digitalRead(ENC_B[e]);
    encCount[e] += QDEC[(encState[e] << 2) | s];
    encState[e] = s;
  }
}

// =========================================================
void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("\n=== Pocketone hardware test ===");

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  i2cScan();

#if TEST_TOUCH
  mprA_ok = mprA.begin(MPR_A_ADDR, &Wire);
  mprB_ok = mprB.begin(MPR_B_ADDR, &Wire);
  Serial.printf("MPR121 A (0x%02X): %s\n", MPR_A_ADDR, mprA_ok ? "OK" : "NOT FOUND");
  Serial.printf("MPR121 B (0x%02X): %s\n", MPR_B_ADDR, mprB_ok ? "OK" : "NOT FOUND");
  // Tune sensitivity if keys trigger too easily / not at all:
  // touch threshold, release threshold (lower = more sensitive)
  if (mprA_ok) mprA.setThresholds(12, 6);
  if (mprB_ok) mprB.setThresholds(12, 6);
#endif

#if TEST_ANALOG
  analogReadResolution(12);
  #if USE_MUX
    for (int i = 0; i < 4; i++) pinMode(MUX_SEL[i], OUTPUT);
  #endif
  for (int i = 0; i < 8; i++) { lastFsr[i] = readAnalog(i, false); fsrDown[i] = false; }
  for (int i = 0; i < 3; i++)   lastFader[i] = readAnalog(i, true);
#endif

#if TEST_ENCODERS
  for (int e = 0; e < 2; e++) {
    pinMode(ENC_A[e], INPUT_PULLUP);
    pinMode(ENC_B[e], INPUT_PULLUP);
    pinMode(ENC_SW[e], INPUT_PULLUP);
    encState[e] = (digitalRead(ENC_A[e]) << 1) | digitalRead(ENC_B[e]);
  }
#endif

#if TEST_BUTTONS
  for (int i = 0; i < NUM_BUTTONS; i++) {
    pinMode(BTN_PIN[i], INPUT_PULLUP);
    lastBtn[i] = digitalRead(BTN_PIN[i]);
  }
#endif

#if TEST_OLED
  oled_ok = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  Serial.printf("OLED: %s\n", oled_ok ? "OK" : "NOT FOUND (try 0x3D)");
#endif

  Serial.println("Press / touch / turn things...\n");
}

void loop() {
#if TEST_ENCODERS
  pollEncoders();   // call often – fast loop keeps up with normal turning
#endif

  static uint32_t tSlow = 0;
  if (millis() - tSlow < 5) return;   // other inputs every 5 ms (also debounces buttons)
  tSlow = millis();

  // ---- capacitive keys ----
#if TEST_TOUCH
  if (mprA_ok || mprB_ok) {
    uint16_t a = mprA_ok ? mprA.touched() : 0;
    uint16_t b = mprB_ok ? mprB.touched() : 0;
    uint32_t now  = a | ((uint32_t)b << 12);
    uint32_t prev = lastTouchA | ((uint32_t)lastTouchB << 12);
    for (int k = 0; k < NUM_KEYS; k++) {
      bool n = now & (1UL << k), p = prev & (1UL << k);
      if (n && !p) logEvent("KEY %-2s ON  (e%d)", KEY_NAME[k], k);
      if (!n && p) logEvent("KEY %-2s OFF", KEY_NAME[k]);
    }
    lastTouchA = a; lastTouchB = b;
  }
#endif

  // ---- FSR pads + faders ----
#if TEST_ANALOG
  for (int i = 0; i < 8; i++) {
    int v = readAnalog(i, false);
    if (!fsrDown[i] && v > FSR_THRESHOLD) {
      fsrDown[i] = true;
      logEvent("PAD %d HIT  raw=%d vel=%d", i + 1, v, map(v, FSR_THRESHOLD, 4095, 1, 127));
    } else if (fsrDown[i] && v < FSR_THRESHOLD / 2) {   // hysteresis
      fsrDown[i] = false;
      logEvent("PAD %d REL", i + 1);
    } else if (fsrDown[i] && abs(v - lastFsr[i]) > ANALOG_DEADBAND) {
      Serial.printf("PAD %d pressure raw=%d\n", i + 1, v);  // aftertouch-ish
    }
    if (abs(v - lastFsr[i]) > ANALOG_DEADBAND) lastFsr[i] = v;
  }
  for (int i = 0; i < 3; i++) {
    int v = readAnalog(i, true);
    if (abs(v - lastFader[i]) > ANALOG_DEADBAND) {
      lastFader[i] = v;
      logEvent("FADER %d raw=%4d cc=%3d", i + 1, v, v >> 5);
    }
  }
#endif

  // ---- encoders ----
#if TEST_ENCODERS
  for (int e = 0; e < 2; e++) {
    int32_t detents = encCount[e] / 4;
    if (detents != lastEncPrinted[e]) {
      logEvent("ENC %d %s  pos=%ld", e + 1,
               detents > lastEncPrinted[e] ? "CW " : "CCW", (long)detents);
      lastEncPrinted[e] = detents;
    }
    bool sw = digitalRead(ENC_SW[e]);
    if (sw != lastEncSw[e]) {
      lastEncSw[e] = sw;
      logEvent("ENC %d SW %s", e + 1, sw ? "up" : "DOWN");
    }
  }
#endif

  // ---- buttons ----
#if TEST_BUTTONS
  for (int i = 0; i < NUM_BUTTONS; i++) {
    bool s = digitalRead(BTN_PIN[i]);
    if (s != lastBtn[i]) {
      lastBtn[i] = s;
      logEvent("BTN %s %s", BTN_NAME[i], s ? "up" : "DOWN");
    }
  }
#endif

  // ---- OLED ----
#if TEST_OLED
  static uint32_t tOled = 0;
  if (oled_ok && millis() - tOled > 100) {
    tOled = millis();
    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.println("Pocketone HW test");
    oled.printf("Touch A:%s B:%s\n", mprA_ok ? "ok" : "--", mprB_ok ? "ok" : "--");
    oled.printf("Enc %ld / %ld\n", (long)(encCount[0] / 4), (long)(encCount[1] / 4));
    oled.printf("F %d %d %d\n", lastFader[0] >> 5, lastFader[1] >> 5, lastFader[2] >> 5);
    oled.drawLine(0, 40, 127, 40, SSD1306_WHITE);
    oled.setCursor(0, 46);
    oled.println(lastEvent);
    oled.display();
  }
#endif
}