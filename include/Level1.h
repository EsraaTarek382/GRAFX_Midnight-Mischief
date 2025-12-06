#pragma once
#include "Level.h"

class Level1 : public Level {
public:
    GLTexture doorTex; // Texture for the door
    GLTexture doorMatTex; // Texture for the door mat
    GLTexture carpetTex; // Texture for the carpet
    float lavaLampLightPhase; // For animating light color
    void load() override;
    void draw() override;
    void update() override;
};
