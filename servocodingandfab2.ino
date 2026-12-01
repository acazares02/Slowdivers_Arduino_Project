
#include <Servo.h>

const int NUM_PADS = 4;

// copper tape
const int tapePins[NUM_PADS]  = {2, 3, 4, 5};

// signal pins
const int servoPins[NUM_PADS] = {9, 10, 11, 6};

// servo angles 
const int restAngle[NUM_PADS]   = {0,   0,   0,  0};
const int activeAngle[NUM_PADS] = {180, 180, 90, 90};

// servo 3 repeat settings
const int WIGGLE_PAD = 2;                  
const int WIGGLE_COUNT = 3;                // back-and-forth cycles
const unsigned long WIGGLE_MS = 300;      // time between moves

Servo servos[NUM_PADS];
int lastState[NUM_PADS];

//-------------------------------------------------------------------------------


//  tracking
bool wiggling = false;
bool wiggleAtActive = false;
int wiggleMovesLeft = 0;
unsigned long lastWiggleTime = 0;

//----------------------------------------------------------


void setup() {
  Serial.begin(9600);

  for (int i = 0; i < NUM_PADS; i++) {
    pinMode(tapePins[i], INPUT_PULLUP);
    servos[i].attach(servoPins[i]);
    servos[i].write(restAngle[i]);
    lastState[i] = HIGH;
  }

  Serial.println("Ready!");
}

//---------------------------------------------------------


void loop() {
  for (int i = 0; i < NUM_PADS; i++) {
    int currentState = digitalRead(tapePins[i]);

    if (currentState != lastState[i]) {
      if (i == WIGGLE_PAD) {
        // servo 3 repeat
        if (currentState == LOW && !wiggling) {
          startWiggle();
        }
      } else {
        // other servos servos: move on bridge, return on release
        if (currentState == LOW) {
          servos[i].write(activeAngle[i]);
        } else {
          servos[i].write(restAngle[i]);
        }
      }
    }

    lastState[i] = currentState;
  }

  updateWiggle();
  delay(10);
}

//--------------------------------------------------------------------

void startWiggle() {
  Serial.println("Servo 3 wiggle start");
  wiggling = true;
  wiggleMovesLeft = WIGGLE_COUNT * 2;   // each cycle = out and back
  servos[WIGGLE_PAD].write(activeAngle[WIGGLE_PAD]);
  wiggleAtActive = true;
  wiggleMovesLeft--;
  lastWiggleTime = millis();
}

//---------------------------------------------------------------------------

void updateWiggle() {
  if (!wiggling) return;

  if (millis() - lastWiggleTime >= WIGGLE_MS) {
    if (wiggleMovesLeft > 0) {
      wiggleAtActive = !wiggleAtActive;
      if (wiggleAtActive) {
        servos[WIGGLE_PAD].write(activeAngle[WIGGLE_PAD]);
      } else {
        servos[WIGGLE_PAD].write(restAngle[WIGGLE_PAD]);
      }
      wiggleMovesLeft--;
    } else {
      servos[WIGGLE_PAD].write(restAngle[WIGGLE_PAD]);
      wiggling = false;
      Serial.println("Servo 3 wiggle done");
    }
    lastWiggleTime = millis();
  }
}