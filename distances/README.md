# Distances

This folder contains the distance snapshot used by obstacle-avoidance and navigation code. A servo-mounted ultrasonic sensor measures five directions, and the `Distances` object stores those readings and reports whether each direction clears the safe-distance threshold.

## Files

- `distances.h` declares the `Distances` class and the shared `distances` instance.
- `distances.cpp` implements scanning, printing, and the safe-distance check.

## Measurements

`Distances::scan()` points the servo to each angle, calls `getDistance()`, and saves the result in centimeters:

| Field | Servo angle | Direction |
| --- | ---: | --- |
| `right` | 0 degrees | Right |
| `right45` | 45 degrees | Right diagonal |
| `front` | 90 degrees | Forward |
| `left45` | 135 degrees | Left diagonal |
| `left` | 180 degrees | Left |

After measuring, the servo returns to 90 degrees. The scan includes settling delays between servo movements, so it takes several seconds; ultrasonic measurement time can add to that.

The sensor must be initialized with `setupUltrasonicSensor()` and the servo with `setupServo()` before scanning. `getDistance()` is implemented by the `ultrasonic-sensor` module.

## Safety checks

`MIN_SAFE_DISTANCE` is 25 cm. `isSafe(distance)` returns `true` only when the supplied distance is **greater than** 25 cm; a reading of exactly 25 cm is considered unsafe. The class no longer provides direction-specific `canGo...()` methods, so pass the field you want to check:

```cpp
distances.scan();

if (distances.isSafe(distances.front)) {
    // Forward reading is greater than 25 cm.
}
```

The readings are stored in `uint8_t` fields, so fractional centimeter results from `getDistance()` are truncated when stored. Call `scan()` before using these fields: the global instance starts with zero-valued readings, which the safety checks treat as unsafe.

`print()` writes all five stored readings to the Arduino serial console.
