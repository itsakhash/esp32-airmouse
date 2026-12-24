#include "airmouse.h"

namespace airmouse {

void BiasEstimator::add(float x, float y, float z) {
    sx_ += x;
    sy_ += y;
    sz_ += z;
    ++n_;
}

float Pointer::applyDeadzone(float v) const {
    // Subtract the threshold so motion starts from zero instead of jumping.
    if (v > deadzone_) return v - deadzone_;
    if (v < -deadzone_) return v + deadzone_;
    return 0.0f;
}

int8_t Pointer::take(float &acc) {
    if (acc > 127.0f) acc = 127.0f;
    if (acc < -127.0f) acc = -127.0f;
    int8_t whole = static_cast<int8_t>(acc);  // truncates toward zero
    acc -= whole;                             // keep the fraction for slow moves
    return whole;
}

Move Pointer::update(float pitchDps, float yawDps, float dtSeconds) {
    // Screen x grows rightward and y grows downward, so both are negated.
    accX_ += -applyDeadzone(yawDps) * gain_ * dtSeconds;
    accY_ += -applyDeadzone(pitchDps) * gain_ * dtSeconds;
    Move m;
    m.dx = take(accX_);
    m.dy = take(accY_);
    return m;
}

bool Debouncer::update(bool rawPressed, uint32_t nowMs) {
    if (rawPressed != last_) {
        last_ = rawPressed;
        since_ = nowMs;
    }
    if (rawPressed != stable_ && nowMs - since_ >= hold_) {
        stable_ = rawPressed;
        return true;
    }
    return false;
}

}  // namespace airmouse
