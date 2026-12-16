// Mind Detector: D1 mini + 0.96" OLED + 3 buttons
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

const int START_BTN = D5;
const int YES_BTN = D6;
const int NO_BTN = D7;
const int weight[8] = {1, 2, 4, 8, 10, 20, 40, 80};

void text(int y, const String &s, int size = 1) {
  int x = (128 - (int)s.length() * 6 * size) / 2;
  oled.setTextSize(size);
  oled.setCursor(x < 0 ? 0 : x, y);
  oled.print(s);
}

// Returns the pin that was pressed (after release)
int waitPress(int a, int b = -1) {
  while (true) {
    int pins[2] = {a, b};
    for (int i = 0; i < 2; i++) {
      int p = pins[i];
      if (p >= 0 && digitalRead(p) == LOW) {
        delay(30);
        if (digitalRead(p) == LOW) {
          while (digitalRead(p) == LOW) delay(10);
          delay(30);
          return p;
        }
      }
    }
    delay(10);
  }
}

void setup() {
  pinMode(START_BTN, INPUT_PULLUP);
  pinMode(YES_BTN, INPUT_PULLUP);
  pinMode(NO_BTN, INPUT_PULLUP);
  Wire.begin(D2, D1);   // SDA, SCL
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true) delay(1000);   // OLED not found
  }
  oled.setTextColor(SSD1306_WHITE);
  oled.clearDisplay();
  text(16, "MIND DETECTOR");
  text(40, "Press START");
  oled.display();
  waitPress(START_BTN);
}

void loop() {
  oled.clearDisplay();
  text(8, "Think a number");
  text(22, "(1-99)");
  text(46, "Then press START");
  oled.display();
  waitPress(START_BTN);

  int ones = 0, tens = 0;
  for (int i = 0; i < 8; i++) {
    oled.clearDisplay();
    text(0, "Card " + String(i + 1), 2);
    text(26, "Is your number here?");
    text(50, "YES  /  NO");
    oled.display();
    if (waitPress(YES_BTN, NO_BTN) == YES_BTN) {
      if (i < 4) ones += weight[i];
      else tens += weight[i] / 10;
    }
  }

  int number = tens * 10 + ones;
  oled.clearDisplay();
  if (number == 0 || ones > 9 || tens > 9) {
    text(16, "Wrong answer!");
    text(32, "Try again");
  } else {
    text(0, "Your number is");
    text(14, String(number), 4);
  }
  text(56, "Press START");
  oled.display();
  waitPress(START_BTN);
}
