#include "effects.h"
#include "Keyboard.h"

#define KEY_VOLUMEUP 0x80
#define KEY_VOLUMEDOWN 0x81
#define KEY_VOLUMETOGGLEMUTE 0xE2

void Effects_::NoEffect() {
    /**
     * No operation, just blink an LED 3 times
     */
    int i = 0;
    while(i<=2) {
        TXLED1;
        delay(100);
        TXLED0;
        delay(100);
        i++;
    }
}

void Effects_::toggleCapsLock() {
    Keyboard.press(KEY_CAPS_LOCK);
    delay(100);
    Keyboard.release(KEY_CAPS_LOCK);
}

void Effects_::variableVolumeControl(int percentage) {
    // TODO: Control the volume based on input percentage
    /**
     * On init, set the volume on the percentage.
     * Split the scale into parts (with buffer zones).
     * If its in the buffer zone, make no change, otherwise apply the change.
     */
}

void Effects_::toggleMute() {
    Keyboard.press(KEY_VOLUMETOGGLEMUTE);
    Keyboard.release(KEY_VOLUMETOGGLEMUTE);
}
