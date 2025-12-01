#include "../include/Level1.h"
#include <iostream>

void Level1::load() {
    // Load Textures
    groundTex.Load("assets/textures/bedroom_floor.bmp");
    wallTex.Load("assets/textures/wall_living.bmp");

    // Load Models
    loadModel("sofa", "assets/models/living_room/sofa.3ds");
    loadModel("table", "assets/models/living_room/table.3ds");
    // Use the chair model that we know exists
    loadModel("chair", "assets/models/chair1/Modern Chair of mine1.3ds");
    
    // Apply textures to the chair manually (as it was in the original code)
    if (models.find("chair") != models.end()) {
        Model_3DS* chair = models["chair"];
        GLTexture tex_wood, tex_fabric;
        tex_wood.Load("assets/textures/wood.bmp");
        tex_fabric.Load("assets/textures/fabric.bmp");

        // Helper to set texture on a specific object index
        auto setTex = [&](int objIdx, GLTexture& tex) {
            if (objIdx < chair->numObjects && chair->Objects[objIdx].numMatFaces > 0) {
                int matIndex = chair->Objects[objIdx].MatFaces[0].MatIndex;
                chair->Materials[matIndex].tex = tex;
                chair->Materials[matIndex].textured = true;
            }
        };

        setTex(1, tex_fabric);
        setTex(2, tex_wood);
        setTex(3, tex_wood);
    }

    loadModel("battery", "assets/models/collectibles/battery.3ds");
    loadModel("key", "assets/models/living_room/key.3ds");

    // Add Obstacles (Furniture scaled up to look huge)
    addObject("sofa", Vector3(0, 0, -10), Vector3(0, 0, 0), Vector3(3, 3, 3), false, false, 3.0f);
    addObject("table", Vector3(10, 0, 0), Vector3(0, 90, 0), Vector3(3, 3, 3), false, false, 2.0f);
    // Scaled down chair to be more reasonable (1.5 instead of 3)
    addObject("chair", Vector3(-10, 0, 5), Vector3(0, 45, 0), Vector3(1.5, 1.5, 1.5), false, false, 1.5f);

    // Add Collectibles (5 Batteries - Small)
    addObject("battery", Vector3(5, 1, 5), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("battery", Vector3(-5, 1, -5), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("battery", Vector3(15, 1, 10), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("battery", Vector3(-15, 1, -10), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("battery", Vector3(0, 1, 15), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);

    // Add Target (Key)
    addObject("key", Vector3(0, 1, -20), Vector3(0, 0, 0), Vector3(0.5, 0.5, 0.5), false, true, 1.0f);

    std::cout << "Level 1 Loaded" << std::endl;
}

void Level1::draw() {
    Level::draw();
}

void Level1::update() {
    // Rotate collectibles
    for (auto& obj : objects) {
        if (obj.isCollectible || obj.isTarget) {
            obj.rotation.y += 1.0f;
        }
    }
}
