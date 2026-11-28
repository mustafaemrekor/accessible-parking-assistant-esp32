#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Adafruit_NeoPixel.h>

const uint8_t TFT_CS   = 15;
const uint8_t TFT_RST  = 4;
const uint8_t TFT_DC   = 2;

const uint8_t TRIG_L   = 13;
const uint8_t ECHO_L   = 34;
const uint8_t TRIG_C   = 14;
const uint8_t ECHO_C   = 35;
const uint8_t TRIG_R   = 27;
const uint8_t ECHO_R   = 39;

const uint8_t GEAR_PIN = 36;
const uint8_t RING_PIN = 16;
const uint8_t NUM_LEDS = 16;

const int MIN_DIST_CM        = 2;
const int MAX_DIST_CM        = 400;
const int SAFE_DIST_CM       = 120;
const int CRIT_DIST_CM       = 40;
const unsigned long ECHO_TIMEOUT_US    = 25000;
const unsigned long SENSOR_INTERVAL_MS = 50;
const unsigned long BLINK_INTERVAL_MS  = 500;

int currentSensorIndex = 0;
int dL = MAX_DIST_CM, dC = MAX_DIST_CM, dR = MAX_DIST_CM;

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
Adafruit_NeoPixel ring(NUM_LEDS, RING_PIN, NEO_GRB + NEO_KHZ800);

int prevDistL = -1, prevDistC = -1, prevDistR = -1;
int prevZoneL = -1, prevZoneC = -1, prevZoneR = -1;
int prevAlertState = -1;
int prevLedLevel = -1;
bool prevReverseState = false;

unsigned long lastSensorReadTime = 0;
unsigned long lastBlinkTime = 0;
bool blinkState = false;

int getZone(int dist) {
  if (dist > SAFE_DIST_CM) return 0;
  if (dist > CRIT_DIST_CM) return 1;
  return 2;
}

uint16_t getZoneColor(int dist) {
  if (dist > SAFE_DIST_CM) return ILI9341_GREEN;
  if (dist > CRIT_DIST_CM) return ILI9341_YELLOW;
  return ILI9341_RED;
}

void setLedRing(int level, int minDist) {
  if (level == prevLedLevel && getZone(minDist) == prevAlertState) return;
  prevLedLevel = level;

  ring.clear();
  int activeLeds = map(level, 0, 10, 0, NUM_LEDS);
  uint32_t color;

  if (minDist <= CRIT_DIST_CM) {
    color = ring.Color(255, 0, 0);
  }
  else if (minDist <= SAFE_DIST_CM) {
    color = ring.Color(255, 180, 0);
  }
  else {
    color = ring.Color(0, 255, 0);
  }

  for (int i = 0; i < activeLeds; i++) {
    ring.setPixelColor(i, color);
  }
  ring.show();
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_C, OUTPUT); pinMode(ECHO_C, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);
  pinMode(GEAR_PIN, INPUT);

  ring.begin();
  ring.setBrightness(150);
  ring.show();

  tft.begin();
  tft.setRotation(1);
  drawStandbyScreen();
}

long readDistanceCM(uint8_t trigPin, uint8_t echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return MAX_DIST_CM;
  long cm = duration * 0.034 / 2;
  return constrain(cm, MIN_DIST_CM, MAX_DIST_CM);
}

void drawStandbyScreen() {
  tft.fillScreen(ILI9341_BLACK);
  tft.drawRect(10, 10, 300, 220, ILI9341_DARKGREY);
  tft.setTextColor(ILI9341_CYAN);
  tft.setTextSize(2);
  tft.setCursor(45, 95);
  tft.print("SURUS MODU (D)");
  tft.setTextColor(ILI9341_LIGHTGREY);
  tft.setTextSize(1);
  tft.setCursor(42, 125);
  tft.print("Park asistani icin geri vitese (R) takin");
}

void drawStaticDashboard() {
  tft.fillScreen(ILI9341_BLACK);

  tft.fillRect(0, 0, 320, 26, ILI9341_NAVY);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 5);
  tft.print("PARK ASISTANI");

  tft.drawFastVLine(155, 26, 214, ILI9341_DARKGREY);

  tft.fillRoundRect(45, 42, 66, 75, 12, ILI9341_LIGHTGREY);
  tft.fillRoundRect(53, 52, 50, 20, 4, ILI9341_BLACK);
  tft.fillRoundRect(53, 95, 50, 12, 3, ILI9341_BLACK);
  tft.fillRect(48, 113, 12, 4, ILI9341_RED);
  tft.fillRect(96, 113, 12, 4, ILI9341_RED);

  tft.setTextSize(1);
  tft.setTextColor(ILI9341_CYAN);
  tft.setCursor(168, 36);  tft.print("SOL SENSOR:");
  tft.setCursor(168, 76);  tft.print("ORTA SENSOR:");
  tft.setCursor(168, 116); tft.print("SAG SENSOR:");
}

void drawRadarArcs(int dL, int dC, int dR) {
  int zL = getZone(dL);
  int zC = getZone(dC);
  int zR = getZone(dR);

  if (zL != prevZoneL) {
    prevZoneL = zL;
    uint16_t cL = getZoneColor(dL);
    tft.fillRoundRect(22, 130, 32, 18, 4, cL);
    tft.fillRoundRect(16, 156, 36, 20, 4, (dL <= SAFE_DIST_CM) ? cL : ILI9341_DARKGREY);
    tft.fillRoundRect(10, 184, 40, 22, 4, (dL <= CRIT_DIST_CM) ? cL : ILI9341_DARKGREY);
  }

  if (zC != prevZoneC) {
    prevZoneC = zC;
    uint16_t cC = getZoneColor(dC);
    tft.fillRoundRect(62, 134, 32, 18, 4, cC);
    tft.fillRoundRect(60, 160, 36, 20, 4, (dC <= SAFE_DIST_CM) ? cC : ILI9341_DARKGREY);
    tft.fillRoundRect(58, 188, 40, 22, 4, (dC <= CRIT_DIST_CM) ? cC : ILI9341_DARKGREY);
  }

  if (zR != prevZoneR) {
    prevZoneR = zR;
    uint16_t cR = getZoneColor(dR);
    tft.fillRoundRect(102, 130, 32, 18, 4, cR);
    tft.fillRoundRect(104, 156, 36, 20, 4, (dR <= SAFE_DIST_CM) ? cR : ILI9341_DARKGREY);
    tft.fillRoundRect(106, 184, 40, 22, 4, (dR <= CRIT_DIST_CM) ? cR : ILI9341_DARKGREY);
  }
}

void updateTelemetry(int yPos, int val) {
  tft.setTextColor(getZoneColor(val), ILI9341_BLACK);
  tft.setTextSize(2);
  tft.setCursor(168, yPos);
  tft.print(val);
  tft.print(" cm  ");
}

void updateAlertAndLed(int minDist) {
  int ledLevel = 0;
  int currentAlert = getZone(minDist);
  if (currentAlert == 2) {
    ledLevel = constrain(map(minDist, MIN_DIST_CM, CRIT_DIST_CM, 10, 6), 6, 10);
    if (prevAlertState != 2) {
      tft.fillRoundRect(165, 155, 145, 72, 6, ILI9341_RED);
      blinkState = true;
      lastBlinkTime = millis();
      tft.setTextColor(ILI9341_WHITE, ILI9341_RED);
      tft.setTextSize(2);
      tft.setCursor(182, 168);
      tft.print("DUR!");
      tft.setTextSize(1);
      tft.setCursor(182, 198);
      tft.print("Uyari Seviyesi: %");
      tft.print(ledLevel * 10);
      tft.print(" ");
    }
    else if (millis() - lastBlinkTime >= BLINK_INTERVAL_MS) {
      lastBlinkTime = millis();
      blinkState = !blinkState;
      uint16_t txtColor = blinkState ? ILI9341_WHITE : ILI9341_BLACK;
      tft.setTextColor(txtColor, ILI9341_RED);
      tft.setTextSize(2);
      tft.setCursor(182, 168);
      tft.print("DUR!");
      tft.setTextSize(1);
      tft.setCursor(182, 198);
      tft.print("Uyari Seviyesi: %");
      tft.print(ledLevel * 10);
      tft.print(" ");
    }
  }
  else if (currentAlert == 1) {
    ledLevel = constrain(map(minDist, CRIT_DIST_CM + 1, SAFE_DIST_CM, 5, 1), 1, 5);
    if (prevAlertState != 1 || ledLevel != prevLedLevel) {
      tft.fillRoundRect(165, 155, 145, 72, 6, ILI9341_YELLOW);
      tft.setTextColor(ILI9341_BLACK, ILI9341_YELLOW);
      tft.setTextSize(2);
      tft.setCursor(192, 172);
      tft.print("DIKKAT!");
      tft.setTextSize(1);
      tft.setCursor(185, 200);
      tft.print("Uyari Seviyesi: %");
      tft.print(ledLevel * 10);
      tft.print(" ");
    }
  }
  else {
    ledLevel = 0;
    if (prevAlertState != 0) {
      tft.fillRoundRect(165, 155, 145, 72, 6, ILI9341_DARKGREEN);
      tft.setTextColor(ILI9341_WHITE, ILI9341_DARKGREEN);
      tft.setTextSize(2);
      tft.setCursor(192, 172);
      tft.print("GUVENLI");
      tft.setCursor(198, 200);
      tft.setTextSize(1);
      tft.print("Yol Acik");
    }
  }
  setLedRing(ledLevel, minDist);
  prevAlertState = currentAlert;
}

void loop() {
  bool isReverse = digitalRead(GEAR_PIN);
  if (isReverse != prevReverseState) {
    prevReverseState = isReverse;
    prevDistL = prevDistC = prevDistR = -1;
    prevZoneL = prevZoneC = prevZoneR = -1;
    prevAlertState = -1;
    prevLedLevel = -1;
    currentSensorIndex = 0;
    dL = dC = dR = MAX_DIST_CM;
    if (isReverse) {
      drawStaticDashboard();
    }
    else {
      setLedRing(0, MAX_DIST_CM);
      drawStandbyScreen();
    }
  }
  if (!isReverse) return;

  if (millis() - lastSensorReadTime >= SENSOR_INTERVAL_MS) {
    lastSensorReadTime = millis();

    if (currentSensorIndex == 0) {
      dL = readDistanceCM(TRIG_L, ECHO_L);
      if (abs(dL - prevDistL) >= 2) { updateTelemetry(48, dL); prevDistL = dL; }
    }
    else if (currentSensorIndex == 1) {
      dC = readDistanceCM(TRIG_C, ECHO_C);
      if (abs(dC - prevDistC) >= 2) { updateTelemetry(88, dC); prevDistC = dC; }
    }
    else {
      dR = readDistanceCM(TRIG_R, ECHO_R);
      if (abs(dR - prevDistR) >= 2) { updateTelemetry(128, dR); prevDistR = dR; }
    }

    currentSensorIndex = (currentSensorIndex + 1) % 3;

    drawRadarArcs(dL, dC, dR);
    int minDist = min(dL, min(dC, dR));
    updateAlertAndLed(minDist);
  }
}