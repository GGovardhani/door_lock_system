#include <Servo.h>
#include <Keypad.h>
#include <LiquidCrystal.h>

#define LED_PIN 13

Servo servo;


const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {11, 10, 9, 8}; // keypad rows
byte colPins[COLS] = {7, 6, 5, 4};   // keypad columns

Keypad kp = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// LCD pins (4-bit mode)
const int rs = A0, en = A1, d4 = A2, d5 = A3, d6 = A4, d7 = A5;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Password
const char correctPass[] = "1234";
const int number = sizeof(correctPass) - 1;
char pass[6]; // room for digits + safety
int i = 0;
int counter = 0;
bool door = true;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  servo.attach(3);
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Enter the Pass");
  lcd.setCursor(0, 1);
  servo.write(0); // closed
  memset(pass, 0, sizeof(pass));
}

void loop() {
  char key = kp.getKey();

  if (!door) { 
    if (key == 'C') {
      servo.write(0);
      i = 0;
      counter = 0;
      memset(pass, 0, sizeof(pass));
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Enter the pass");
      lcd.setCursor(0,1);
      door = true;
    }
  } else { // waiting for pass input
    if (key >= '0' && key <= '9') {
      if (i < number) {
        lcd.print('*');
        pass[i] = key;
        i++;
      } // else ignore extra digits
    }
    else if (key == 'D') {
      if (i == number) {
        counter = 0;
        for (int j = 0; j < number; j++) {
          if (pass[j] == correctPass[j]) counter++;
        }
        if (counter == number) correct();
        else wrong();
      } else {
        wrong();
      }
    }
  }

  delay(60); // small debounce
}

void wrong() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Wrong Pass     ");
  lcd.setCursor(0, 1);
  lcd.print("   Try Again   ");
  delay(1500);
  i = 0;
  counter = 0;
  memset(pass, 0, sizeof(pass));
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Enter the Pass");
  lcd.setCursor(0,1);
}

void correct() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Correct Pass   ");
  delay(1200);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("The door opens ");
  lcd.setCursor(0,1);
  lcd.print("<C> To close");
  servo.write(90);
  delay(800);
  i = 0;
  counter = 0;
  memset(pass, 0, sizeof(pass));
  door = false;
}
