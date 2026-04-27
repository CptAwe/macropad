#include "effects.h"
#include "HID-Project.h"

#define KEY_VOLUMEUP 0x80
#define KEY_VOLUMEDOWN 0x81
#define KEY_VOLUMETOGGLEMUTE 0xE2

Effects::Effects() {
    Effects::ENABLE = true;
}

void Effects::NoEffect() {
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

void Effects::toggleCapsLock() {
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.write(KEY_CAPS_LOCK);
}

void Effects::variableVolumeControl(int percentage) {
    // TODO: Control the volume based on input percentage
    /**
     * On init, set the volume on the percentage.
     * Split the scale into parts (with buffer zones).
     * If its in the buffer zone, make no change, otherwise apply the change.
     */
    if (!Effects::ENABLE) {Effects::NoEffect();}
}

void Effects::toggleMute() {
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.write(MEDIA_VOL_MUTE);
}
