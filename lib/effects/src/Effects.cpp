#include "effects.h"
#include "Keyboard.h"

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
