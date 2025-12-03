#pragma once
#include "Utils.h"
#include "Model_3DS.h"
#include "GLTexture.h"
#include <vector>
#include <string>
#include <map>

struct GameObject {
    Vector3 position;
    Vector3 rotation;
    Vector3 scale;
    std::string modelKey; // Key to find the model in the map
    bool isCollectible;
    bool isTarget;
    bool isActive;
    float radius; // Collision radius
};

class Level {
public:
    std::map<std::string, Model_3DS*> models;
    std::vector<GameObject> objects;
    GLTexture groundTex;
    GLTexture wallTex;
    bool isDoorOpen; // Track if door is open
    
    virtual void load() = 0;
    virtual void draw();
    virtual void update() = 0;
    
    void renderGround();
    void renderWalls();
    void loadModel(std::string key, char* path);
    void addObject(std::string modelKey, Vector3 pos, Vector3 rot, Vector3 scale, bool collectible, bool target, float radius);
};
