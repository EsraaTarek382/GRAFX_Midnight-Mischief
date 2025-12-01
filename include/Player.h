#pragma once
#include "Utils.h"
#include "Model_3DS.h"

class Player {
public:
    Vector3 position;
    float rotation; // Y-axis rotation in degrees
    Model_3DS model;
    GLTexture playerTex;
    
    Player();
    void loadModel(char* path);
    void setMaterialTexture(int objectIndex, GLTexture& texture);
    void draw();
    void move(float d, float r); // d: distance (forward/back), r: rotation (left/right)
};
