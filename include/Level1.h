#pragma once
#include "Level.h"

class Level1 : public Level {
public:
    void load() override;
    void draw() override;
    void update() override;
};
