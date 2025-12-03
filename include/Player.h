#pragma once
#include "Utils.h"
#include "Model_3DS.h"

class Player {
public:
    Vector3 position;
    float rotation; // Y-axis rotation in degrees
    Model_3DS model;
    Model_3DS keyModel; // Model for the key
    GLTexture playerTex;
    GLTexture keyTex; // Texture for the key
    bool hasKey; // Does player have the key?
    
    Player();
    void loadModel(char* path);
    void setMaterialTexture(int objectIndex, GLTexture& texture);
    void draw();
    void move(float d, float r); // d: distance (forward/back), r: rotation (left/right)
};
