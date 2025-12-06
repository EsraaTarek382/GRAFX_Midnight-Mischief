#pragma once
#include "Level.h"

class Level2 : public Level {
public:
    GLTexture toyboxTex;
    float lavaLampLightPhase; // For animating light color
    void load() override;
    void draw() override;
    void update() override;
};
