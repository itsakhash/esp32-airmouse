// ESP32-S3 + MPU-6050 USB air mouse. BOOT button = left click.
#include <Arduino.h>
#include <Wire.h>
#include "USB.h"
#include "USBHIDMouse.h"
#include "airmouse.h"

constexpr int PIN_SDA = 8;
constexpr int PIN_SCL = 9;
constexpr int PIN_BUTTON = 0;           // BOOT button, low when pressed
constexpr uint8_t MPU_ADDR = 0x68;
constexpr float GYRO_LSB_PER_DPS = 65.5f;  // +/-500 deg/s range
constexpr uint32_t PERIOD_US = 10000;   // 100 Hz
constexpr bool INVERT_Y = false;         // flips vertical cursor movement

USBHIDMouse Mouse;
airmouse::Pointer pointer(15.0f, 2.0f);  // speed (counts/deg), deadzone (deg/s)
airmouse::Debouncer button(20);
float biasX = 0, biasZ = 0;

bool writeReg(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

bool readRegs(uint8_t reg, uint8_t* buf, size_t len) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(MPU_ADDR, static_cast<uint8_t>(len)) != len) return false;
    for (size_t i = 0; i < len; ++i) buf[i] = Wire.read();
    return true;
}

bool readGyro(float& x, float& y, float& z) {
    uint8_t b[6];
    if (!readRegs(0x43, b, sizeof b)) return false;
    x = static_cast<int16_t>((b[0] << 8) | b[1]) / GYRO_LSB_PER_DPS;
    y = static_cast<int16_t>((b[2] << 8) | b[3]) / GYRO_LSB_PER_DPS;
    z = static_cast<int16_t>((b[4] << 8) | b[5]) / GYRO_LSB_PER_DPS;
    return true;
}

void setup() {
    Serial.begin(115200);
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    Wire.begin(PIN_SDA, PIN_SCL, 400000);
    delay(200);

    uint8_t id = 0;
    while (!(readRegs(0x75, &id, 1) && writeReg(0x6B, 0x01) &&
        writeReg(0x1A, 0x03) && writeReg(0x1B, 0x08))) {
        Serial.println("MPU-6050 not found. Check wiring.");
        delay(1000);
    }
    Serial.printf("MPU WHO_AM_I = 0x%02X\n", id);

    Serial.println("Calibrating, keep the board still...");
    delay(500);
    airmouse::BiasEstimator bias;
    while (bias.count() < 200) {
        float x, y, z;
        if (readGyro(x, y, z)) bias.add(x, y, z);
        delay(5);
    }
    biasX = bias.x();
    biasZ = bias.z();
    Serial.printf("Bias x=%.2f z=%.2f deg/s\n", biasX, biasZ);

    Mouse.begin();
    USB.begin();
    Serial.println("Ready.");
}

void loop() {
    static uint32_t last = micros();
    uint32_t now = micros();
    if (now - last < PERIOD_US) return;
    float dt = (now - last) * 1e-6f;
    last = now;

    if (button.update(digitalRead(PIN_BUTTON) == LOW, millis())) {
        if (button.pressed()) Mouse.press(MOUSE_LEFT);
        else Mouse.release(MOUSE_LEFT);
    }

    float x, y, z;
    if (!readGyro(x, y, z)) return;
    float pitch = x - biasX;
    if (INVERT_Y) pitch = -pitch;
    airmouse::Move m = pointer.update(pitch, z - biasZ, dt);
    if (m.dx || m.dy) Mouse.move(m.dx, m.dy);
}