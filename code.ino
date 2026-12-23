#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD – change address if yours is 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

// LED pins (Red, Blue, Green, Yellow)
const int ledPins[4] = {2, 3, 4, 5};

// Button pins (Red = restart, Blue, Green, Yellow)
// All use INPUT_PULLUP, so they read LOW when pressed.
const int buttonPins[4] = {6, 7, 8, 9};

const int maxLevel = 10;          // maximum sequence length
int currentLevel = 1;             // starts at level 1
int pattern[maxLevel];            // stores the random sequence
int userIndex = 0;                // how many correct presses so far
bool waitingForInput = false;    // true while player repeats pattern
bool gameOver = false;           // true after a wrong press

// Simple debounce
unsigned long lastDebounce[4];
const unsigned long debounceDelay = 50;

// -------------------------------------------------
void setup() {
  // Initialize LEDs
  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  // Initialize buttons with internal pull‑up
  for (int i = 0; i < 4; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    lastDebounce[i] = 0;
  }

  // LCD setup
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LED Pattern Game");
  delay(1500);

  // Seed random generator
  randomSeed(analogRead(A0));

  startLevel();
}

// -------------------------------------------------
void loop() {
  // If we lost, only watch the red button (buttonPins[0]) for restart
  if (gameOver) {
    if (digitalRead(buttonPins[0]) == LOW) {
      if (millis() - lastDebounce[0] > debounceDelay) {
        lastDebounce[0] = millis();
        resetGame();
      }
    }
    return;
  }

  // Normal gameplay
  if (waitingForInput) {
    checkButtons();
  }
}

// -------------------------------------------------
void startLevel() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Level ");
  lcd.print(currentLevel);
  generatePattern();
  delay(500);
  showPattern();
  waitingForInput = true;
  userIndex = 0;
}

// -------------------------------------------------
void generatePattern() {
  for (int i = 0; i < currentLevel; i++) {
    pattern[i] = random(0, 4); // 0‑3 for the four LEDs/buttons
  }
}

// -------------------------------------------------
void showPattern() {
  for (int i = 0; i < currentLevel; i++) {
    int idx = pattern[i];
    digitalWrite(ledPins[idx], HIGH);
    delay(500);
    digitalWrite(ledPins[idx], LOW);
    delay(250);
  }
}

// -------------------------------------------------
void checkButtons() {
  for (int i = 0; i < 4; i++) {
    int reading = digitalRead(buttonPins[i]);
    if (reading == LOW) { // button pressed (active low)
      if (millis() - lastDebounce[i] > debounceDelay) {
        lastDebounce[i] = millis();
        handleUserPress(i);
      }
    }
  }
}

// -------------------------------------------------
void handleUserPress(int btnIdx) {
  // Light the corresponding LED briefly for feedback
  digitalWrite(ledPins[btnIdx], HIGH);
  delay(200);
  digitalWrite(ledPins[btnIdx], LOW);

  if (btnIdx == pattern[userIndex]) {
    userIndex++;
    if (userIndex >= currentLevel) {
      // Level completed
      waitingForInput = false;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Congrats!");
      delay(1500);
      if (currentLevel == maxLevel) {
        lcd.clear();
        lcd.print("YOU WON!");
        while (true) {} // halt
      } else {
        currentLevel++;
        startLevel();
      }
    }
  } else {
    // Wrong input – game over
    waitingForInput = false;
    gameOver = true;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("YOU LOST");
    lcd.setCursor(0, 1);
    lcd.print("Press RED to restart");
  }
}

// -------------------------------------------------
void resetGame() {
  gameOver = false;
  currentLevel = 1;
  lcd.clear();
  lcd.print("Game reset");
  delay(1000);
  startLevel();
}
