#include "effects.h"
#include "Keyboard.h"

void Effects_::toggleCapsLock() {
    Keyboard.press(KEY_CAPS_LOCK);
    delay(100);
    Keyboard.release(KEY_CAPS_LOCK);
}
