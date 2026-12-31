#include <LiquidCrystal.h>
#include <Servo.h>


LiquidCrystal lcd(4, 5, 6, 7, 8, 10);
Servo myServo;

const int trigPin = 2;
const int echoPin = 3;
const int servoPin = 9;
const int ledPin = 12;
const int buzzerPin = 13;

const int alertDistance = 20; 
int servoAngle = 0;           

void setup() {
  lcd.begin(16, 2);           
  myServo.attach(servoPin);
  myServo.write(0);           

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.print("Proximity System");
  delay(1000);
  lcd.clear();
}

void loop() {
  
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  
  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  
  lcd.setCursor(0, 0);
  lcd.print("Distance: ");
  lcd.print(distance);
  lcd.print(" cm   "); 

  
  if (distance > 0 && distance <= alertDistance) 
  {
    lcd.setCursor(0, 1);
    lcd.print("ALERT! Angle:");
    lcd.print(servoAngle);
    lcd.print("  ");

    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);
    myServo.write(servoAngle); 

    delay(300);                
    noTone(buzzerPin);
    digitalWrite(ledPin, LOW);
    delay(200);                

    
    servoAngle += 90;
    if (servoAngle > 180) {
      servoAngle = 0;
    }
  } 
  else {
    lcd.setCursor(0, 1);
    lcd.print("Status: Clear   ");
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
    delay(150);
  }
}

