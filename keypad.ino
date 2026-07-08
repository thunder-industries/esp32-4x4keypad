#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Row pins
byte rowPins[ROWS] = {13, 14, 16, 17};

// Column pins
byte colPins[COLS] = {18, 19, 23, 25};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Cursor position
int cursorColumn = 0;
int cursorRow = 0;

void setup() {

  Serial.begin(115200);

  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Type:");

  cursorRow = 1;
  cursorColumn = 0;
}

void loop() {

  char key = keypad.getKey();

  if (key) {

    Serial.print("Pressed: ");
    Serial.println(key);

    // Clear screen with *
    if (key == '*') {

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Type:");

      cursorRow = 1;
      cursorColumn = 0;

      return;
    }

    // Move to next line if full
    if (cursorColumn >= 16) {

      cursorColumn = 0;
      cursorRow++;

      if (cursorRow >= 2) {

        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print("Type:");

        cursorRow = 1;
      }
    }

    // Print character
    lcd.setCursor(cursorColumn, cursorRow);
    lcd.print(key);

    cursorColumn++;
  }
}
