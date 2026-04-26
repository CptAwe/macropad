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


// Type of array of effect functions
using EffectFunctionArray = void (Effects_::*)();

// Functions for each button
EffectFunctionArray EFFECTS[4][4] = {
  { &Effects_::NoEffect,          &Effects_::NoEffect,          &Effects_::NoEffect,          &Effects_::NoEffect},
  { &Effects_::NoEffect,          &Effects_::NoEffect,          &Effects_::NoEffect                              },
  { &Effects_::NoEffect,          &Effects_::toggleCapsLock,    &Effects_::toggleMute                            },

  // Switch
  {                      &Effects_::NoEffect                                          }
};

int DEBUG_SWITCH_PIN = 2;
int VAR_RESIST_PIN = A0;

int LAYOUT[4][4] = {
  {15, 14, 16, 10},
  { 8 , 7,  6},
  { 5,  4,  3},
  {     2    }
};

int PRESSED[4][4] = {
  {0, 0, 0, 0},
  {0, 0, 0},
  {0, 0, 0},
  {   0   }
};

void registerKeys() {
  /**
   * Populate the PRESSED array that saves what key was pressed
   */
  for (int i=0; i<= 3; i++) {
    int row_size = sizeof(LAYOUT[i])/sizeof(LAYOUT[i][0]);
    for (int j=0; j<=row_size-1; j++) {
      PRESSED[i][j] = digitalRead(LAYOUT[i][j]);
    }
  }
}

bool readKey(int row, int column) {
  PRESSED[row][column] = digitalRead(LAYOUT[row][column]);
  return PRESSED[row][column];
}

int readVarResistor() {
  return analogRead(VAR_RESIST_PIN);
}

void registerVarResistor() {
  // TODO: Calculate percentage
  int percentage = 0;
  Effects.variableVolumeControl(percentage);
}

void setup() {
  // Pin Declarations
  pinMode(RXLED, OUTPUT);
  pinMode(VAR_RESIST_PIN, INPUT);
  pinMode(DEBUG_SWITCH_PIN, INPUT);
  for (int i=0; i<= 3; i++) {
    int row_size = sizeof(LAYOUT[i])/sizeof(LAYOUT[i][0]);
    for (int j=0; j<=row_size-1; j++) {
      pinMode(LAYOUT[i][j], INPUT);
    }
  }

  // Turn Off the LEDs
  digitalWrite(RXLED, HIGH);
  TXLED0;

  Keyboard.begin();
}

void loop() {

  // Register key presses
  registerKeys();
  // registerVarResistor();

  // Scan for key presses
  for (int i=0; i<= 3; i++) {
    int row_size = sizeof(PRESSED[i])/sizeof(PRESSED[i][0]);
    for (int j=0; j<=row_size-1; j++) {
      if (PRESSED[i][j]) {

        // Apply the effect
        (Effects_().*EFFECTS[i][j])();
        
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
