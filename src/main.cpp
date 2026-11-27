
#include <Arduino.h>
#include <ESP32Servo.h>

Servo servos[1];
const byte pins[1] = {18};
const byte JOYSTICK= 34;  // Connect the joystick's VRy pin here.

const int STOP = 1500;  // Tune until the servo stops when the stick is released.
const int MIN = 1450;   // Full stick in one direction; lower = faster.
const int MAX = 1550;   // Full stick in the other direction; higher = faster.
const int DEAD_ZONE = 200;

int joystickCenter = 2048;

void setup() {
  pinMode(JOYSTICK, INPUT);
  analogReadResolution(12);
  analogSetPinAttenuation(JOYSTICK, ADC_11db);

  for (byte i = 0; i < 1; i++) {
    servos[i].setPeriodHertz(50);
    servos[i].attach(pins[i], 1000, 2000);
    servos[i].writeMicroseconds(STOP);
  }

  // Leave the joystick released during startup.
  delay(500);
  long total = 0;
  for (int sample = 0; sample < 64; sample++) {
    total += analogRead(JOYSTICK);
    delay(2);
  }
  joystickCenter = total / 64;
}

void loop() {
  int value = analogRead(JOYSTICK);
  int pulse = STOP;

  if (value < joystickCenter - DEAD_ZONE) {
    pulse = map(value, 0, joystickCenter - DEAD_ZONE, MIN, STOP);
  } else if (value > joystickCenter + DEAD_ZONE) {
    pulse = map(value, joystickCenter + DEAD_ZONE, 4095, STOP, MAX);
  }

  for (byte i = 0; i < 1; i++) {
    servos[i].writeMicroseconds(pulse);
  }
  delay(20);
}

/*#include <Servo.h>



Servo servos[1];
const byte pins[1] = {18}; //pins for the directory
//creates pins for all 5
void setup() {
  for (byte i = 0; i < 1; i++) {
    servos[i].attach(pins[i]);
  }
}
//does a sweeping pin from 0-180. Can be changed. 1000 in milliseconds 1000=1second
void loop() {
  for (byte i = 0; i < 1; i++) {
    servos[i].write(0);
  }
  delay(1000);
  for (byte i = 0; i < 1; i++) {
    servos[i].write(180);
  }
  delay(1000);
}*/



/*#include <Servo.h>
Servo servos[5];
const byte pins[5] = {1,2,3,4,5}; //pins for the directory
//creates pins for all 5
void setup() {
  for (byte i = 0; i < 5; i++) {
    servos[i].attach(pins[i]);
  }
}
//does a sweeping pin from 0-180. Can be changed. 1000 in milliseconds 1000=1second
void loop() {
  for (byte i = 0; i < 5; i++) {
    servos[i].write(0);
  }
  delay(1000);
  for (byte i = 0; i < 5; i++) {
    servos[i].write(180);
  }
  delay(1000);
}*/