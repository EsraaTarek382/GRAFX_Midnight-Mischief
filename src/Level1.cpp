#include "../include/Level1.h"
#include <iostream>

void Level1::load() {
    // Load Textures
    groundTex.Load("assets/textures/bedroom_floor.bmp");
    wallTex.Load("assets/textures/wall_living.bmp");

    // Load Models
    loadModel("sofa", "assets/models/living_room/sofa.3ds");

    // Apply textures to the sofa manually
    if (models.find("sofa") != models.end()) {
        Model_3DS* sofa = models["sofa"];
        GLTexture tex_s3;
        tex_s3.Load("assets/textures/fabric.bmp");
        for (int i = 0; i < sofa->numMaterials; i++) {
            std::string matName = sofa->Materials[i].name;
            sofa->Materials[i].tex = tex_s3; 
            sofa->Materials[i].textured = true; 
        }
    }

    loadModel("table", "assets/models/living_room/table.3ds");
    // Apply textures to the table manually
    if (models.find("table") != models.end()) {
        Model_3DS* table = models["table"];
        GLTexture tex_wood, tex_reflection;
        tex_wood.Load("assets/textures/wood.bmp"); 

        for (int i = 0; i < table->numMaterials; i++) {
            std::string matName = table->Materials[i].name;
            if (matName.find("Wood_Tabl") != std::string::npos) {
                table->Materials[i].tex = tex_wood;
                table->Materials[i].textured = true;
            } else if (matName.find("Reflexion") != std::string::npos) {
                table->Materials[i].tex = tex_reflection;
                table->Materials[i].textured = true;
            }
        }
    }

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

    // Apply textures to the battery manually and debug material names
    if (models.find("battery") != models.end()) {
        Model_3DS* battery = models["battery"];
        GLTexture tex_battery_body, tex_battery_detail;

        // Load textures
        tex_battery_body.Load("assets/textures/player.bmp"); // Replace with the correct texture file
        tex_battery_detail.Load("assets/textures/golden.bmp"); // Replace with the correct texture file

        for (int i = 0; i < battery->numMaterials; i++) {
            std::string matName = battery->Materials[i].name;
            std::cout << "Battery Material [" << i << "]: " << matName << std::endl;

            // Apply textures based on material names
            if (matName.find("12_Volt_Economy_Battery_0") != std::string::npos) {
                battery->Materials[i].tex = tex_battery_body;
                battery->Materials[i].textured = true;
            } else if (matName.find("Material_1") != std::string::npos) {
                battery->Materials[i].tex = tex_battery_detail;
                battery->Materials[i].textured = true;
            }
        }
    }

    loadModel("key", "assets/models/living_room/key.3ds");

    // Add Obstacles (Furniture scaled up to look huge)
    // Sofa 1 (Moved forward, Scaled down to 2.0)
    addObject("sofa", Vector3(0, 0, -5), Vector3(0, 0, 0), Vector3(2, 2, 2), false, false, 2.0f);
    // Sofa 2 (L-shape, moved forward to match, Scaled down to 2.0)
    addObject("sofa", Vector3(15, 0, -18), Vector3(0, 270, 0), Vector3(2, 2, 2), false, false, 2.0f);
    
    addObject("table", Vector3(13, 0, 1), Vector3(0, 90, 0), Vector3(8, 8, 8), false, false, 2.0f);
    // Scaled down chair to be more reasonable (1.5 instead of 3)
    addObject("chair", Vector3(-10, 0, 5), Vector3(0, 45, 0), Vector3(1.5, 1.5, 1.5), false, false, 1.5f);

    // Add Collectibles (5 Batteries - Small)
    addObject("battery", Vector3(5, 1, 5), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    addObject("battery", Vector3(-5, 1, -5), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    addObject("battery", Vector3(15, 1, 10), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    addObject("battery", Vector3(-15, 1, -10), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    addObject("battery", Vector3(0, 1, 15), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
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
