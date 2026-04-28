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

// NOTE: Not supported by just a keyboard
// void Effects::variableVolumeControl(int percentage) {
//     // TODO: Control the volume based on input percentage
//     /**
//      * On init, set the volume on the percentage.
//      * Split the scale into parts (with buffer zones).
//      * If its in the buffer zone, make no change, otherwise apply the change.
//      */
//     if (!Effects::ENABLE) {Effects::NoEffect();}
// }

void Effects::toggleVolumeMute() {
    /**
     * Mute the Volume
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.write(KEY_MUTE);
}

void Effects::volumeUp() {
    /**
     * Volume Up
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.write(KEY_VOLUME_UP);
}

void Effects::volumeDown() {
    /**
     * Volume Down
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.write(KEY_VOLUME_DOWN);
}

void Effects::CollapseWindows() {
    /**
     * Collapse Windows - Press Win + D
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    // BootKeyboard.press(KEY_LEFT_CTRL);
    // BootKeyboard.press(KEY_LEFT_ALT);
    BootKeyboard.press(KEY_LEFT_GUI);
    BootKeyboard.press(KEY_D);
    delay(100);
    // BootKeyboard.release(KEY_LEFT_CTRL);
    // BootKeyboard.release(KEY_LEFT_ALT);
    BootKeyboard.release(KEY_LEFT_GUI);
    BootKeyboard.release(KEY_D);
}

void Effects::Lock() {
    /**
     * Lock the sessions - Press Ctrl + Alt + L
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.press(KEY_LEFT_CTRL);
    BootKeyboard.press(KEY_LEFT_ALT);
    BootKeyboard.press(KEY_L);
    delay(100);
    BootKeyboard.release(KEY_LEFT_CTRL);
    BootKeyboard.release(KEY_LEFT_ALT);
    BootKeyboard.release(KEY_L);
}

void Effects::toggleMic() {
    /**
     * Toggle Microphone - Press Ctrl + Alt + K
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.press(KEY_LEFT_CTRL);
    BootKeyboard.press(KEY_LEFT_ALT);
    BootKeyboard.press(KEY_K);
    delay(100);
    BootKeyboard.release(KEY_LEFT_CTRL);
    BootKeyboard.release(KEY_LEFT_ALT);
    BootKeyboard.release(KEY_K);
}

void Effects::openTaskManager() {
    /**
     * Open Task Manager - Press Shift + Ctrl + Esc
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.press(KEY_LEFT_CTRL);
    BootKeyboard.press(KEY_LEFT_SHIFT);
    BootKeyboard.press(KEY_ESC);
    delay(100);
    BootKeyboard.release(KEY_LEFT_CTRL);
    BootKeyboard.release(KEY_LEFT_SHIFT);
    BootKeyboard.release(KEY_ESC);
}

void Effects::mediaPlayPauseToggle() {
    /**
     * Media Play/Pause toggle
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.press(MEDIA_PLAY_PAUSE);
    delay(100);
    BootKeyboard.release(MEDIA_PLAY_PAUSE);
}

void Effects::mediaNext() {
    /**
     * Media Forward
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.press(MEDIA_NEXT);
    delay(100);
    BootKeyboard.release(MEDIA_NEXT);
}

void Effects::mediaPrevious() {
    /**
     * Media Previous
     */
    if (not Effects::ENABLE) {Effects::NoEffect();}
    BootKeyboard.press(MEDIA_PREVIOUS);
    delay(100);
    BootKeyboard.release(MEDIA_PREVIOUS);
}
