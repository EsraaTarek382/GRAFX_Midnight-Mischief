#pragma once
#include "Utils.h"
#include "glut.h"

enum CameraMode {
    FIRST_PERSON,
    THIRD_PERSON
};

class Camera {
public:
    Vector3 eye;
    Vector3 at;
    Vector3 up;
    CameraMode mode;
    float pitch;

    Camera();
    void look();
    void setMode(CameraMode newMode);
    void update(Vector3 playerPos, float playerRot);
    void handleMouse(int x, int y);
};
