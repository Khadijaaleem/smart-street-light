#include <IRremote.hpp>

const int lightSensorPin = A0;
const int ledPin = 9;
const int secondLedPin = 5;
const int thirdLedPin = 6;
const int trigPin = 7;
const int echoPin = 8;
const int receiverPin = 2;

int darknessThreshold = 300;
const int distanceThreshold = 20; // centimetres

// These are the hexadecimal codes shown in Serial Monitor.
const int autoButton = 0x16;   // Remote button 0
const int manualButton = 0x0C; // Remote button 1

bool automaticMode = true;
int manualBrightness = 255;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(secondLedPin, OUTPUT);
  pinMode(thirdLedPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
  IrReceiver.begin(receiverPin);
}

float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1; // No echo received
  }

  return duration * 0.0343 / 2;
}
void checkRemote() {
  if (IrReceiver.decode()) {
    int command = IrReceiver.decodedIRData.command;

    if (command == autoButton) {
      automaticMode = true;
      Serial.println("Mode: AUTO");
    } else if (command == manualButton) {
      automaticMode = false;
      Serial.println("Mode: MANUAL");
    }

    IrReceiver.resume();
  }
}
void checkDashboard() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();

    if (command == "AUTO") {
      automaticMode = true;
      Serial.println("Mode: AUTO");

    } else if (command == "MANUAL") {
      automaticMode = false;
      Serial.println("Mode: MANUAL");

    } else if (command.startsWith("BRIGHT:")) {
      int value = command.substring(7).toInt();

      if (value >= 0 && value <= 255) {
        manualBrightness = value;
      }

    } else if (command.startsWith("DARK:")) {
      int value = command.substring(5).toInt();

      if (value >= 0 && value <= 1023) {
        darknessThreshold = value;
      }
    }
  }
}

void loop() {
  checkRemote();
  checkDashboard();

  int lightValue = analogRead(lightSensorPin);
  float distance = readDistance();

    // Manual mode: all three lights bright
    
   if (!automaticMode) {
    // Manual mode: dashboard controls brightness
    analogWrite(ledPin, manualBrightness);
    analogWrite(secondLedPin, manualBrightness);
    analogWrite(thirdLedPin, manualBrightness);

  } else if (lightValue >= darknessThreshold) {
    // Bright surroundings: all lights off
    analogWrite(ledPin, 0);
    analogWrite(secondLedPin, 0);
    analogWrite(thirdLedPin, 0);

  } else if (distance > 0 && distance < distanceThreshold) {
    // Dark and object nearby: all lights bright
    analogWrite(ledPin, 255);
    analogWrite(secondLedPin, 255);
    analogWrite(thirdLedPin, 255);

  } else if (distance >= distanceThreshold) {
    // Dark and object farther away: all lights dim
    analogWrite(ledPin, 40);
    analogWrite(secondLedPin, 40);
    analogWrite(thirdLedPin, 40);
  }
  // With no echo in automatic mode, keep the previous brightness.
  Serial.print(lightValue);
  Serial.print(" | Distance: ");

  if (distance < 0) {
    Serial.println("No echo");
  } else {
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(200);
}