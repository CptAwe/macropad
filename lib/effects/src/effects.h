#pragma once

#include <Arduino.h>

class Effects {
public:
    bool ENABLE = true;

    Effects();
    void NoEffect();
    void toggleCapsLock();
    void variableVolumeControl(int percentage);
    void toggleVolumeMute();
    void volumeUp();
    void volumeDown();
    void CollapseWindows();
    void Lock();
    void toggleMic();
    void openTaskManager();
    void mediaPlayPauseToggle();
    void mediaNext();
    void mediaPrevious();
};

// extern Effects_ Effects;
