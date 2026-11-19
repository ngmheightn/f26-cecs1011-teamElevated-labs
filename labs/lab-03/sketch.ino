
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

Servo shade;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int THRESHOLD = 500;
const char TEAM_NAME[] = "Elevated";

void setup() {
  Serial.begin(9600);
  shade.attach(9);

  // Initialize the LCD
  lcd.init();
  lcd.backlight();

  // Display team name on first row
  lcd.setCursor(0, 0);
  lcd.print(TEAM_NAME);
}

void loop() {
  // Read the actual LDR sensor
  int reading = analogRead(A0);
  int angle = 90;

  // Decide whether to open or close
  if (reading < THRESHOLD) {
    angle = 0;   // SHUT
  } else {
    angle = 90;  // OPEN
  }

  // Command the servo
  shade.write(angle);

  // Display reading and status on LCD
  lcd.setCursor(0, 1);
  lcd.print("A0:");

  if (reading < 1000) lcd.print(" ");
  if (reading < 100) lcd.print(" ");
  if (reading < 10) lcd.print(" ");

  lcd.print(reading);

  if (angle == 0) {
    lcd.print(" CMD:SHUT");
  } else {
    lcd.print(" CMD:OPEN");
  }

  // Print results to Serial Monitor
  Serial.print(TEAM_NAME);
  Serial.print(" | reading=");
  Serial.print(reading);
  Serial.print(", commanded_angle=");
  Serial.println(angle);

  delay(500);
}
