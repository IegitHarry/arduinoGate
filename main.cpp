#include <Servo.h>
#include <IRremote.h>

#define STATE_Closed 1
#define STATE_Opening 2
#define STATE_Open 3
#define STATE_Closing 4
#define STATE_HalfOpen 5
#define STATE_HalfClosed 6

int currentState = STATE_Closed;

Servo servoLeft;
Servo servoRight;

int angle = 0;
unsigned long lastStep = 0;
unsigned long motionStart = 0;
unsigned long lightStart = 0;

int readRemote() {
  int button = 0;
  if (IrReceiver.decode()) {
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      int command = IrReceiver.decodedIRData.command;
      if (command == 0x10)
        button = 1;
      else if (command == 0x11)
        button = 2;
      else if (command == 0x12)
        button = 3;
    }
    IrReceiver.resume();
  }
  return button;
}

void setup() {
  pinMode(4, INPUT);
  pinMode(5, OUTPUT);

  IrReceiver.begin(3, DISABLE_LED_FEEDBACK);

  servoLeft.attach(7);
  servoRight.attach(6);
  servoLeft.write(0);
  servoRight.write(180);
}

void loop() {
  if (digitalRead(4) == LOW)
    motionStart = millis();

  int button = readRemote();

  switch (currentState) {
    case STATE_Closed:
      if (millis() - motionStart >= 1000 || button == 1)
        currentState = STATE_Opening;
      else if (button == 3)
        currentState = STATE_HalfOpen;
      break;

    case STATE_Opening:
      if (button == 2)
        currentState = STATE_Closing;
      else if (button == 3)
        currentState = STATE_HalfOpen;
      else if (angle == 90)
        currentState = STATE_Open;
      break;

    case STATE_Open:
      if (button == 2)
        currentState = STATE_Closing;
      else if (button == 3)
        currentState = STATE_HalfClosed;
      break;

    case STATE_Closing:
      if (digitalRead(4) == HIGH || button == 1)
        currentState = STATE_Opening;
      else if (button == 3)
        currentState = STATE_HalfClosed;
      else if (angle == 0)
        currentState = STATE_Closed;
      break;

    case STATE_HalfOpen:
      if (button == 1)
        currentState = STATE_Opening;
      else if (button == 2)
        currentState = STATE_Closing;
      break;

    case STATE_HalfClosed:
      if (millis() - motionStart >= 1000 || button == 1)
        currentState = STATE_Opening;
      else if (button == 2)
        currentState = STATE_Closing;
      break;
  }

  int targetAngle = 0;
  if (currentState == STATE_Opening || currentState == STATE_Open)
    targetAngle = 90;
  if (currentState == STATE_HalfOpen || currentState == STATE_HalfClosed)
    targetAngle = 45;

  if (angle != targetAngle && millis() - lastStep >= 20) {
    lastStep = millis();
    if (angle < targetAngle)
      angle++;
    else
      angle--;
    servoLeft.write(angle);
    servoRight.write(180 - angle);
  }

  if (digitalRead(4) == HIGH)
    lightStart = millis();

  if ((lightStart > 0 && millis() - lightStart < 5000) || currentState == STATE_Opening || currentState == STATE_Closing)
    digitalWrite(5, HIGH);
  else
    digitalWrite(5, LOW);
}
