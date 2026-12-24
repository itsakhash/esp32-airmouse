// Hardware-free air mouse logic, so it can be tested on the PC.
#pragma once
#include <stdint.h>

namespace airmouse {

// Averages gyro readings taken while the board is still.
class BiasEstimator {
public:
    void add(float x, float y, float z);
    int count() const { return n_; }
    float x() const { return n_ ? sx_ / n_ : 0.0f; }
    float y() const { return n_ ? sy_ / n_ : 0.0f; }
    float z() const { return n_ ? sz_ / n_ : 0.0f; }

private:
    float sx_ = 0, sy_ = 0, sz_ = 0;
    int n_ = 0;
};

struct Move {
    int8_t dx;
    int8_t dy;
};

// Turns rotation rate (deg/s) into mouse counts.
class Pointer {
public:
    Pointer(float countsPerDeg, float deadzoneDps)
        : gain_(countsPerDeg), deadzone_(deadzoneDps) {}

    // pitchDps: rotation about the sensor X axis (nose up is positive).
    // yawDps: rotation about the sensor Z axis (turning left is positive).
    Move update(float pitchDps, float yawDps, float dtSeconds);

private:
    float applyDeadzone(float v) const;
    static int8_t take(float &acc);
    float gain_, deadzone_;
    float accX_ = 0, accY_ = 0;
};

// Accepts a new button state only after it has held for holdMs.
class Debouncer {
public:
    explicit Debouncer(uint32_t holdMs) : hold_(holdMs) {}
    // Returns true when the stable state changes.
    bool update(bool rawPressed, uint32_t nowMs);
    bool pressed() const { return stable_; }

private:
    uint32_t hold_;
    uint32_t since_ = 0;
    bool last_ = false;
    bool stable_ = false;
};

}  // namespace airmouse
