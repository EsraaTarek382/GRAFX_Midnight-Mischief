#include "../include/Camera.h"
#include <cmath>

#define PI 3.14159265

Camera::Camera() {
    eye = Vector3(0, 5, 10);
    at = Vector3(0, 0, 0);
    up = Vector3(0, 1, 0);
    mode = THIRD_PERSON;
    pitch = 0.0f;
}

void Camera::look() {
    gluLookAt(eye.x, eye.y, eye.z, at.x, at.y, at.z, up.x, up.y, up.z);
}

void Camera::setMode(CameraMode newMode) {
    mode = newMode;
}

void Camera::update(Vector3 playerPos, float playerRot) {
    float rad = playerRot * PI / 180.0;
    float pitchRad = pitch * PI / 180.0;

    if (mode == FIRST_PERSON) {
        // Eye is at player position (plus some height)
        eye.x = playerPos.x;
        eye.y = playerPos.y + 2.0f; // Eye height
        eye.z = playerPos.z;

        // Looking forward with pitch
        at.x = eye.x + cos(pitchRad) * sin(rad);
        at.y = eye.y + sin(pitchRad);
        at.z = eye.z + cos(pitchRad) * cos(rad);
    } else {
        // Third person: Behind and above
        // Adjust height and distance based on pitch
        float dist = 10.0f * cos(pitchRad);
        if (dist < 1.0f) dist = 1.0f; // Prevent flipping
        float height = 5.0f + sin(pitchRad) * 10.0f;

        eye.x = playerPos.x - dist * sin(rad);
        eye.y = playerPos.y + height;
        eye.z = playerPos.z - dist * cos(rad);

        at = playerPos;
        at.y += 2.0f; // Look at player's head/center
    }
}

void Camera::handleMouse(int x, int y) {
    // Implement mouse look logic here if needed
    // For now, rotation is controlled by player movement
}
