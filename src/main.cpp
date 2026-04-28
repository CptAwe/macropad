/**
 * MacroPad
 * 
 * Notes:
 *  TXLED is used for debugging. Avoid using it.
 */
#include <Arduino.h>
#include "HID-Project.h"

#include <effects.h>

#define RXLED 17

// Effects effect = Effects();

// Type of array of effect functions
using EffectFunctionArray = void (Effects::*)();

// Functions for each button
EffectFunctionArray EFFECTS[3][4] = {
  { &Effects::CollapseWindows,  &Effects::mediaPlayPauseToggle,  &Effects::volumeUp,          &Effects::openTaskManager},
  { &Effects::Lock,             &Effects::toggleMic,             &Effects::toggleVolumeMute                            },
  { &Effects::mediaPrevious,    &Effects::mediaNext,             &Effects::volumeDown                                  }
};

int SWITCH_PIN = 2;
int VAR_RESIST_PIN = A0;

int LAYOUT[3][4] = {
  {15, 14, 16, 10},
  { 8 , 7,  6},
  { 5,  4,  3}
};

int PRESSED[3][4] = {
  {0, 0, 0, 0},
  {0, 0, 0},
  {0, 0, 0}
};

void readAllKeys() {
  /**
   * Populate the PRESSED array that saves what key was pressed
   */
  for (int i=0; i<3; i++) {
    int row_size = sizeof(LAYOUT[i])/sizeof(LAYOUT[i][0]);
    for (int j=0; j<row_size; j++) {
      PRESSED[i][j] = digitalRead(LAYOUT[i][j]);
    }
  }
}

bool readKey(int row, int column) {
  PRESSED[row][column] = digitalRead(LAYOUT[row][column]);
  return PRESSED[row][column];
}

int readVarResistor() {
  int raw_value = analogRead(VAR_RESIST_PIN);
  int percentage = map(
    raw_value,
    0, 1024,
    100, 1000
  );

  return percentage;
}

bool readSwitch() {
  return digitalRead(SWITCH_PIN);
}

void setup() {
  // Pin Declarations
  pinMode(RXLED, OUTPUT);
  pinMode(VAR_RESIST_PIN, INPUT);
  pinMode(SWITCH_PIN, INPUT);
  int row_count = 3;
  for (int i=0; i<row_count; i++) {
    int row_size = sizeof(LAYOUT[i])/sizeof(LAYOUT[i][0]);
    for (int j=0; j<row_size; j++) {
      pinMode(LAYOUT[i][j], INPUT);
    }
  }

  // Turn Off the LEDs
  digitalWrite(RXLED, HIGH);
  TXLED0;

  Keyboard.begin();
}

void loop() {

  // Pause everything if the switch is activated
  // while (true) {
  //   effect.ENABLE = readSwitch();
  //   if (!effect.ENABLE) {
  //     continue;
  //   }
  //   break;
  // }

  Effects::ENABLE = readSwitch();
  readAllKeys();
  readVarResistor();

  // Test the variable resistor
  // while (true){
  //   int debugdelay = readVarResistor();
  //   digitalWrite(RXLED, LOW);// DEBUGGING
  //   delay(debugdelay);
  //   digitalWrite(RXLED, HIGH);// DEBUGGING
  //   delay(debugdelay);
  // }
  

  // Scan for key presses
  int row_count = 3;
  for (int i=0; i<row_count; i++) {
    int row_size = sizeof(PRESSED[i])/sizeof(PRESSED[i][0]);
    for (int j=0; j<row_size; j++) {
      if (PRESSED[i][j]) {

        // Apply the effect
        (Effects().*EFFECTS[i][j])();
        
        // digitalWrite(RXLED, LOW);// DEBUGGING

        // Wait for the key to release
        while (readKey(i, j)){
          delay(10);
        }
        // digitalWrite(RXLED, HIGH);// DEBUGGING
      }
    }
  }
}
