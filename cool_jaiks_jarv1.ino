#include <LiquidCrystal.h>

LiquidCrystal lcd(12,11,10,9,8,7);

const int pirPin = 2;
const int sosButton = 3;

const int greenLED = 4;
const int redLED = 5;

const int buzzer = 6;

const int tempPin = A1;

void setup()
{
  lcd.begin(16,2);

  pinMode(pirPin, INPUT);

  pinMode(sosButton, INPUT_PULLUP);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(buzzer, OUTPUT);

  lcd.print("SMART HEALTH");
  lcd.setCursor(0,1);
  lcd.print("MONITOR");
  delay(2000);

  lcd.clear();
}

void loop()
{
  int motion = digitalRead(pirPin);

  int sos = digitalRead(sosButton);

  int tempReading = analogRead(tempPin);

  float voltage = tempReading * 5.0 / 1023.0;

  float tempC = (voltage - 0.5) * 100.0;

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);

  noTone(buzzer);

  // Priority 1: SOS
  if(sos == LOW)
  {
    digitalWrite(redLED, HIGH);

    tone(buzzer,1500);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("EMERGENCY SOS");
    lcd.setCursor(0,1);
    lcd.print("CALL HELP");
  }

  // Priority 2: High Fever
  else if(tempC > 38)
  {
    digitalWrite(redLED, HIGH);

    tone(buzzer,1200);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("HIGH FEVER");
    lcd.setCursor(0,1);
    lcd.print("TEMP ALERT");
  }

  // Priority 3: Motion
  else if(motion == HIGH)
  {
    digitalWrite(greenLED, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("PATIENT");
    lcd.setCursor(0,1);
    lcd.print("ACTIVE");
  }

  // Normal Condition
  else
  {
    digitalWrite(greenLED, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("TEMP:");
    lcd.print(tempC,1);
    lcd.print("C");

    lcd.setCursor(0,1);
    lcd.print("MONITORING...");
  }

  delay(500);
}