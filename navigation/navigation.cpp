#include "navigation.h"

// public intstance
Navigation navigation;

DirectionType Navigation::decideDirection(const Distances& distances) {
    // Use structured binding to unpack the distances into individual variables
    const auto& [right, right45, front, left45, left] = distances;

    // Prefer going straight if there is enough space.
    if (distances.isSafe(front)) {
        Serial.println("FRONT");
        return DirectionType::FRONT;
    }

    DirectionType bestDirection = DirectionType::UNKNOWN;
    uint8_t maxDistance = 0;

    // Front is blocked.
    // Find the best available direction.
    // Check from right to left.
    if (distances.isSafe(right) && right > maxDistance) {
        maxDistance = distances.right;
        bestDirection = DirectionType::RIGHT;
        Serial.println("RIGHT");
    }

    if (distances.isSafe(right45) && right45 > maxDistance) {
        maxDistance = distances.right45;
        bestDirection = DirectionType::RIGHT45;
        Serial.println("RIGHT45");
    }

    if (distances.isSafe(left45) && left45 > maxDistance) {
        maxDistance = distances.left45;
        bestDirection = DirectionType::LEFT45;
        Serial.println("LEFT45");
    }

    if (distances.isSafe(left) && left > maxDistance) {
        maxDistance = distances.left;
        bestDirection = DirectionType::LEFT;
        Serial.println("LEFT");
    }

    // Nothing is safe.
    if (maxDistance <= distances.MIN_SAFE_DISTANCE) {
        bestDirection = DirectionType::BACK;
        Serial.println("BACK");
    }

    return bestDirection;
}

void Navigation::drive(DirectionType directionType) {
    switch (directionType) {
        case DirectionType::FRONT:
            // there is no need rotation
            motor(Forward, DRIVE_SPEED);
            delay(DRIVING_DELAY);
            break;

        case DirectionType::RIGHT:
            startRotationIfNeeded(directionType);
            motor(Clockwise, ROTATION_SPEED);
            delay(ROTATION_DELAY);
            break;

        case DirectionType::RIGHT45:
            startRotationIfNeeded(directionType);
            motor(Clockwise, ROTATION_SPEED);
            delay(ROTATION_DELAY);
            break;

        case DirectionType::LEFT45:
            startRotationIfNeeded(directionType);
            motor(ContraClockwise, ROTATION_SPEED);
            delay(ROTATION_DELAY);
            break;

        case DirectionType::LEFT:
            startRotationIfNeeded(directionType);
            motor(ContraClockwise, ROTATION_SPEED);
            delay(ROTATION_DELAY);
            break;

        case DirectionType::BACK:
            // Boxed in on every scanned angle: actually reverse instead of
            // just stopping, so the car isn't stuck here forever.
            motor(Backward, DRIVE_SPEED);
            delay(DRIVING_DELAY);
            break;

        case DirectionType::STOP:
        case DirectionType::UNKNOWN:
        default:
            Serial.println("STOP | UNKNOWN ");
            motor(Stop, 0);
            delay(DRIVING_DELAY);
            break;
    }
}

void Navigation::startRotationIfNeeded(const DirectionType& directionType) {
    if (!direction.isRotationInProcess()) {
        activeRotationDirection = directionType;

        // Flush any time elapsed since the last update() (e.g. the several
        // seconds spent scanning) into its own reading now, while the robot
        // is still stationary. Otherwise that long idle gap gets lumped
        // together with the upcoming spin on the *next* update() call, and
        // since MPU6050_light's update() samples the rate only once and
        // multiplies it by the whole elapsed dt, a long near-zero-rate wait
        // immediately followed by a short burst causes that burst's actual
        // rotation to be almost entirely missed.
        giroscope.update();
        direction.startRotation(giroscope.getAngleZ(), direction.getRotationAngle(directionType));
    }
}

void Navigation::continueRotation() {
    drive(activeRotationDirection);
}