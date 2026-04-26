#pragma once

#include <Arduino.h>

class Effects_ {
public:
    // Effects();
    void NoEffect();
    void toggleCapsLock();
    void variableVolumeControl(int percentage);
    void toggleMute();
};

extern Effects_ Effects;
