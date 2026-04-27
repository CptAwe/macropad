#pragma once

#include <Arduino.h>

class Effects {
public:
    bool ENABLE = true;

    Effects();
    void NoEffect();
    void toggleCapsLock();
    void variableVolumeControl(int percentage);
    void toggleMute();
};

// extern Effects_ Effects;
