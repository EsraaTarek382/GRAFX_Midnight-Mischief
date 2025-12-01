#pragma once
#include "Level.h"

class Level2 : public Level {
public:
    GLTexture toyboxTex;
    void load() override;
    void draw() override;
    void update() override;
};
