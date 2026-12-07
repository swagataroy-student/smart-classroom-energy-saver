/*
 * Smart Classroom Energy Saver  (rev 3)
 * Arduino Uno + HC-SR04 + I2C LCD + red/green LEDs + relay-driven lamp
 *
 * ON  : filtered distance <= 100 cm
 * OFF : filtered distance >= 102 cm      <- only a 2 cm band, as requested
 * Beyond 102 cm the lamp stays off, however far you go.
 *
 * Ghost protection:
 *   - raw readings below MIN_VALID_CM are treated as "no echo" (far)
 *   - a raw reading that suddenly jumps much closer than the last accepted
 *     sample is ignored unless it persists (a walking person cannot close
 *     20+ cm in 100 ms; a ghost echo can)
 *
 * Pins: D3 TRIG, D7 ECHO, D9 green, D5 red, D6 relay driver, A4 SDA, A5 SCL
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- Pin map ----------------
const uint8_t PIN_TRIG      = 3;
const uint8_t PIN_ECHO      = 7;
const uint8_t PIN_LED_GREEN = 9;
const uint8_t PIN_LED_RED   = 5;
const uint8_t PIN_RELAY     = 6;

// ---------------- Tuning ----------------
const uint16_t ON_DISTANCE_CM   = 100;
const uint16_t OFF_DISTANCE_CM  = 102;   // 2 cm band; use 103 for 3 cm

const uint8_t  CONFIRM_SAMPLES  = 3;     // consecutive samples to change state
const uint16_t MIN_STATE_MS     = 1000;  // no back-and-forth faster than this

const uint16_t SAMPLE_INTERVAL_MS = 100;
const uint16_t LCD_INTERVAL_MS    = 250;

const uint16_t NO_ECHO_CM       = 400;
const uint16_t ECHO_TIMEOUT_US  = 25000;
const uint16_t MIN_VALID_CM     = 15;    // below this: ringing / out-of-range ghost

// Spike gate: max believable approach per 100 ms sample.
const uint16_t MAX_STEP_DOWN_CM = 20;
const uint8_t  SPIKE_ACCEPT_RUN = 3;     // a big jump is accepted if it persists

// 1 = print raw/median/state to the Serial Monitor (115200 baud).
#define DEBUG_SERIAL 1

// ---------------- Median filter ----------------
const uint8_t WINDOW_SIZE = 5;
uint16_t window[WINDOW_SIZE];
uint8_t  windowIndex = 0;

uint16_t filteredDistanceCm = NO_ECHO_CM;   // written ONLY in takeSample()
uint16_t lastRawCm          = NO_ECHO_CM;   // last raw read (debug)

// ---------------- Spike gate ----------------
uint16_t lastAcceptedCm = NO_ECHO_CM;
bool     haveAccepted   = false;
uint8_t  spikeRun       = 0;

// ---------------- State ----------------
bool occupied = false;
uint8_t onConfirm  = 0;
uint8_t offConfirm = 0;

unsigned long lastStateChangeMs = 0;
unsigned long lastSampleMs      = 0;
unsigned long lastLcdMs         = 0;

uint16_t lastLcdDistance = 0xFFFF;
bool     lastLcdState    = false;
bool     lcdStateValid   = false;

LiquidCrystal_I2C lcd(0x27, 16, 2);

// =====================================================================
//  Sensor
// =====================================================================

uint16_t readDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long duration = pulseIn(PIN_ECHO, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    return NO_ECHO_CM;                    // no echo -> far
  }

  uint16_t cm = (uint16_t)(duration / 58UL);

  if (cm < MIN_VALID_CM) {
    return NO_ECHO_CM;                    // ghost echo (e.g. the old "2.2 cm")
  }
  if (cm > NO_ECHO_CM) {
    cm = NO_ECHO_CM;
  }
  return cm;
}

uint16_t medianOfWindow() {
  uint16_t sorted[WINDOW_SIZE];
  for (uint8_t i = 0; i < WINDOW_SIZE; i++) {
    sorted[i] = window[i];
  }

  for (uint8_t i = 1; i < WINDOW_SIZE; i++) {
    uint16_t key = sorted[i];
    int8_t j = (int8_t)i - 1;
    while (j >= 0 && sorted[j] > key) {
      sorted[j + 1] = sorted[j];
      j--;
    }
    sorted[j + 1] = key;
  }

  return sorted[WINDOW_SIZE / 2];
}

void takeSample() {
  uint16_t raw = readDistanceCm();
  lastRawCm = raw;

  bool accept = true;

  // A reading that is suddenly far closer than the last accepted one is
  // almost always a ghost echo, not a person who teleported.
  if (haveAccepted && raw + MAX_STEP_DOWN_CM < lastAcceptedCm) {
    spikeRun++;
    if (spikeRun < SPIKE_ACCEPT_RUN) {
      accept = false;                     // ignore this sample completely
    }
  } else {
    spikeRun = 0;
  }

  if (!accept) {
    return;                               // median and state stay untouched
  }

  spikeRun = 0;
  lastAcceptedCm = raw;
  haveAccepted = true;

  window[windowIndex] = raw;
  windowIndex = (windowIndex + 1) % WINDOW_SIZE;

  filteredDistanceCm = medianOfWindow();
}

// =====================================================================
//  Outputs
// =====================================================================

void applyOutputs() {
  if (occupied) {
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_LED_RED,   LOW);
    digitalWrite(PIN_RELAY,     HIGH);
  } else {
    digitalWrite(PIN_LED_GREEN, LOW);
    digitalWrite(PIN_LED_RED,   HIGH);
    digitalWrite(PIN_RELAY,     LOW);
  }
}

void updateOccupation() {
  // Minimum dwell time: stops rapid relay clicking at the boundary.
  if (millis() - lastStateChangeMs < MIN_STATE_MS) {
    return;
  }

  if (!occupied) {
    if (filteredDistanceCm <= ON_DISTANCE_CM) {
      if (++onConfirm >= CONFIRM_SAMPLES) {
        occupied = true;
        onConfirm  = 0;
        offConfirm = 0;
        lastStateChangeMs = millis();
        applyOutputs();
      }
    } else {
      onConfirm = 0;
    }
  } else {
    if (filteredDistanceCm >= OFF_DISTANCE_CM) {
      if (++offConfirm >= CONFIRM_SAMPLES) {
        occupied = false;
        onConfirm  = 0;
        offConfirm = 0;
        lastStateChangeMs = millis();
        applyOutputs();
      }
    } else {
      offConfirm = 0;
    }
  }
}

// =====================================================================
//  Display
// =====================================================================

void updateLcd() {
  bool unchanged = lcdStateValid &&
                   occupied == lastLcdState &&
                   filteredDistanceCm == lastLcdDistance;
  if (unchanged) {
    return;
  }

  char line[17];

  lcd.setCursor(0, 0);
  if (filteredDistanceCm >= NO_ECHO_CM) {
    snprintf(line, sizeof(line), "Dist: --- cm    ");
  } else {
    snprintf(line, sizeof(line), "Dist: %3u cm    ", filteredDistanceCm);
  }
  lcd.print(line);

  lcd.setCursor(0, 1);
  snprintf(line, sizeof(line), "Lamp: %-10s", occupied ? "ON" : "OFF");
  lcd.print(line);

  lastLcdDistance = filteredDistanceCm;
  lastLcdState    = occupied;
  lcdStateValid   = true;
}

// =====================================================================
//  Main
// =====================================================================

void setup() {
  pinMode(PIN_TRIG,      OUTPUT);
  pinMode(PIN_ECHO,      INPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED,   OUTPUT);
  pinMode(PIN_RELAY,     OUTPUT);

  digitalWrite(PIN_TRIG, LOW);

  occupied = false;
  applyOutputs();

  for (uint8_t i = 0; i < WINDOW_SIZE; i++) {
    window[i] = NO_ECHO_CM;
  }

#if DEBUG_SERIAL
  Serial.begin(115200);
  Serial.println(F("Smart Classroom Energy Saver rev 3"));
#endif

  lcd.init();          // use lcd.begin(16, 2) if your library lacks init()
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Classroom Saver");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(800);
  lcd.clear();
  lcdStateValid = false;

  lastStateChangeMs = millis();
  lastSampleMs      = millis();
  lastLcdMs         = millis() - LCD_INTERVAL_MS;
}

void loop() {
  unsigned long now = millis();

  if (now - lastSampleMs >= SAMPLE_INTERVAL_MS) {
    lastSampleMs = now;
    takeSample();
    updateOccupation();

#if DEBUG_SERIAL
    Serial.print(F("raw="));
    Serial.print(lastRawCm);
    Serial.print(F("  med="));
    Serial.print(filteredDistanceCm);
    Serial.print(F("  "));
    Serial.println(occupied ? F("ON") : F("OFF"));
#endif
  }

  if (now - lastLcdMs >= LCD_INTERVAL_MS) {
    lastLcdMs = now;
    updateLcd();
  }
}