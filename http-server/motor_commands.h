#pragma once

#include <stdint.h>

namespace MotorCommands {

    // Motor directions
    const uint8_t LeftUpBack = 128;
    const uint8_t LeftUpForw = 64;
    const uint8_t LeftDownForw = 16;
    const uint8_t LeftDownBack = 32;
    const uint8_t RightDownBack = 1;
    const uint8_t RightDownForw = 8;
    const uint8_t RightUpForw = 4;
    const uint8_t RightUpBack = 2;

    constexpr uint8_t Forward = LeftUpForw | LeftDownForw | RightDownForw | RightUpForw;
    constexpr uint8_t Backward = LeftUpBack | LeftDownBack | RightDownBack | RightUpBack;
    constexpr uint8_t Turn_Left = LeftUpBack | LeftDownForw | RightUpForw | RightDownBack;
    constexpr uint8_t Turn_Right = LeftUpForw | LeftDownBack | RightUpBack | RightDownForw;
    constexpr uint8_t Top_Left = LeftDownForw | RightUpForw;
    constexpr uint8_t Bottom_Left = LeftUpBack | RightDownBack;
    constexpr uint8_t Top_Right = LeftUpForw | RightDownForw;
    constexpr uint8_t Bottom_Right = LeftDownBack | RightUpBack;
    constexpr uint8_t Stop = 0;
    constexpr uint8_t ContraClockwise = LeftUpBack | LeftDownBack | RightDownForw | RightUpForw;
    constexpr uint8_t Clockwise = LeftUpForw | LeftDownForw | RightDownBack | RightUpBack;
}
