#pragma once

#include "../servo/servo.h"
#include "../ultrasonic-sensor/ultrasonic-sensor.h"
#include <Arduino.h>

class Distances {
public:
    static constexpr uint8_t MIN_SAFE_DISTANCE = 25;

    uint8_t right;
    uint8_t right45;
    uint8_t front;
    uint8_t left45;
    uint8_t left;

    bool isSafe(uint8_t distance) const;

    void print() const;

    void scan();
};

extern Distances distances;