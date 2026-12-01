
// pad 1 -> servo 1: full 180
// pad 2 -> servo 2: full 180
// pad 3 -> servo 3: wiggles back and forth 10 times -> rests
// pad 4 -> servo 4: 0 -> 90

//-------------------------------------------------------------------

#include <Servo.h>

const int NUM_PADS = 4;


// copper tape pins 
const int tapePins[NUM_PADS]  = {2, 3, 4, 5};


// signal pins
const int servoPins[NUM_PADS] = {9, 10, 11, 6};


// servo angles 
const int restAngle[NUM_PADS]   = {0,   0,   0,  0};

const int activeAngle[NUM_PADS] = {180, 180, 90, 90};

// time at angle
// full send even on minimal contact
const unsigned long holdMs[NUM_PADS] = {20000, 20000, 1000, 1000};


// servo 3 repeat settings (butterfly)
const int WIGGLE_PAD = 2;   

const int TINY_COUNT = 6;                 // tiny back-and-forth cycles 
const int TINY_ANGLE = 8;                 //degrees from rest
const unsigned long TINY_MS = 120;        // time between 

const int WIGGLE_COUNT = 10;              // back-and-forth cycles
const unsigned long WIGGLE_MS = 300;      // time between moves 

//-------------------------------------------------------------------

Servo servos[NUM_PADS];
int lastState[NUM_PADS];

// tracking for servos 1, 2, 4
bool triggered[NUM_PADS];

unsigned long triggerTime[NUM_PADS];

// wiggle tracking for servo 3 (milli)
int wigglePhase = 0;   // 0 = idle, 1 = tiny wiggles, 2 = full wiggles
bool wiggleAtActive = false;

int wiggleMovesLeft = 0;
unsigned long lastWiggleTime = 0;

//-------------------------------------------------------------------

void setup() {
  Serial.begin(9600);


  for (int i = 0; i < NUM_PADS; i++) {
    pinMode(tapePins[i], INPUT_PULLUP);

    servos[i].attach(servoPins[i]);
    servos[i].write(restAngle[i]);
    lastState[i] = HIGH;
    triggered[i] = false;
  }



  Serial.println("start!");
}

//-------------------------------------------------------------------


void loop() {
  for (int i = 0; i < NUM_PADS; i++) {

    int currentState = digitalRead(tapePins[i]);
    bool justBridged = (currentState == LOW && lastState[i] == HIGH);

    if (i == WIGGLE_PAD) {


      // servo 3: one touch starts the full wiggle
      if (justBridged && wigglePhase == 0) {
        startWiggle();
      }


    } else {

      // servos 1, 2, 4: touch latches  servo to active angle
      if (justBridged && !triggered[i]) {
        triggered[i] = true;
        triggerTime[i] = millis();

        servos[i].write(activeAngle[i]);

        Serial.print("Pad ");
        Serial.print(i + 1);
        Serial.println(" triggered");


      }

      // only go back once the hold time is over AND the pad is released
      if (triggered[i] && millis() - triggerTime[i] >= holdMs[i] && currentState == HIGH) {
        servos[i].write(restAngle[i]);
        triggered[i] = false;

      }
    }



    lastState[i] = currentState;
  }


  updateWiggle();
  delay(10);
}

//-------------------------------------------------------------------


// servo 3 seq
void startWiggle() {
  Serial.println("Servo 3 sequence start");
  wigglePhase = 1;                          // phase 1 = tiny wiggles
  wiggleMovesLeft = TINY_COUNT * 2;         // each cycle = out and back
  servos[WIGGLE_PAD].write(restAngle[WIGGLE_PAD] + TINY_ANGLE);
  wiggleAtActive = true;
  wiggleMovesLeft--;
  lastWiggleTime = millis();
}

//---------------------------------------------------

void updateWiggle() {
  if (wigglePhase == 0) return;

  unsigned long interval = (wigglePhase == 1) ? TINY_MS : WIGGLE_MS;

  if (millis() - lastWiggleTime >= interval) {
    if (wiggleMovesLeft > 0) {
      
      wiggleAtActive = !wiggleAtActive;
      int outAngle = (wigglePhase == 1) ? restAngle[WIGGLE_PAD] + TINY_ANGLE
                                        : activeAngle[WIGGLE_PAD];
      if (wiggleAtActive) {
        servos[WIGGLE_PAD].write(outAngle);
      } else {
        servos[WIGGLE_PAD].write(restAngle[WIGGLE_PAD]);
      }
      wiggleMovesLeft--;
    } else if (wigglePhase == 1) {
      

      wigglePhase = 2;
      wiggleMovesLeft = WIGGLE_COUNT * 2;
      servos[WIGGLE_PAD].write(activeAngle[WIGGLE_PAD]);
      wiggleAtActive = true;
      wiggleMovesLeft--;
    } else {
      
      servos[WIGGLE_PAD].write(restAngle[WIGGLE_PAD]);
      wigglePhase = 0;
      Serial.println("Servo 3 sequence done");
    }
    lastWiggleTime = millis();
  }
}