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
        tex_reflection.Load("assets/textures/Reflexion.bmp");

        for (int i = 0; i < table->numMaterials; i++) {
            std::string matName = table->Materials[i].name;
            // Check for both "Reflexion" and the potential mangled name from the warning
            if (matName.find("Wood_Tabl") != std::string::npos) {
                table->Materials[i].tex = tex_wood;
                table->Materials[i].textured = true;
            } else if (matName.find("Reflexion") != std::string::npos || matName.find("Reflexionbmp") != std::string::npos) {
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
        tex_battery_body.Load("assets/textures/battery_body.bmp"); // Replace with the correct texture file
        tex_battery_detail.Load("assets/textures/battery_detail.bmp"); // Replace with the correct texture file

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
    
    // Apply golden texture to the key
    if (models.find("key") != models.end()) {
        Model_3DS* key = models["key"];
        GLTexture tex_gold;
        tex_gold.Load("assets/textures/golden.bmp");
        for (int i = 0; i < key->numMaterials; i++) {
            key->Materials[i].tex = tex_gold;
            key->Materials[i].textured = true;
        }
    }

    // Load Door Texture
    doorTex.Load("assets/textures/door.bmp");
    doorMatTex.Load("assets/textures/doorMat.bmp");
    carpetTex.Load("assets/textures/carpet.bmp");

    // Load new models for Carpet and DoorMat
    loadModel("carpet", "assets/models/living_room/carpet.3ds");
    loadModel("door_mat", "assets/models/living_room/carpet.3ds"); // Use carpet model for door_mat
    loadModel("door", "assets/models/living_room/Inside door.3ds");

    // Apply texture to carpet model
    if (models.find("carpet") != models.end()) {
        Model_3DS* carpet = models["carpet"];
        for (int i = 0; i < carpet->numMaterials; i++) {
            carpet->Materials[i].tex = carpetTex;
            carpet->Materials[i].textured = true;
        }
    }

    // Apply texture to doorMat model
    if (models.find("door_mat") != models.end()) {
        Model_3DS* mat = models["door_mat"];
        for (int i = 0; i < mat->numMaterials; i++) {
            mat->Materials[i].tex = doorMatTex;
            mat->Materials[i].textured = true;
        }
    }

    // Apply texture to door model
    if (models.find("door") != models.end()) {
        Model_3DS* door = models["door"];
        for (int i = 0; i < door->numMaterials; i++) {
            door->Materials[i].tex = doorTex;
            door->Materials[i].textured = true;
        }
    }

    // Add Obstacles (Furniture scaled up to look huge)
    // Sofa 1 (L-shaped) - Using box collision for better accuracy
	// Position at (0, 0, -5), approximate L-shape with box: 3.5*10 units
    addObjectWithBox("sofa", Vector3(0, 0, -5), Vector3(0, 0, 0), Vector3(2, 2, 2), false, false, Vector3(3.5f, 2.0f, 10.0f));
    
    // Sofa 2 (L-shaped, rotated 270 degrees) - Using box collision
	// Position at (15, 0, -18), approximate L-shape with box:  10*3.5 units
    addObjectWithBox("sofa", Vector3(15, 0, -18), Vector3(0, 270, 0), Vector3(2, 2, 2), false, false, Vector3(10.0f, 2.0f, 3.5f));
    
    // Table - Using box collision for rectangular shape
    // Large table scaled 8x, approximate box: 2*2 units
    addObjectWithBox("table", Vector3(13, 0, 1), Vector3(0, 90, 0), Vector3(8, 8, 8), false, false, Vector3(2.0f, 4.0f, 2.0f));
    
    // Chair - Keep circle collision since it's roughly circular
    addObject("chair", Vector3(-10, 0, 5), Vector3(0, 45, 0), Vector3(1.5, 1.5, 1.5), false, false, 2.0f);

    // Add Collectibles (5 Batteries - Small)
    addObject("battery", Vector3(5, 1, 5), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    addObject("battery", Vector3(-5, 1, -5), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    addObject("battery", Vector3(15, 1, 10), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    addObject("battery", Vector3(-15, 1, -10), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    addObject("battery", Vector3(0, 1, 15), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), true, false, 1.0f);
    
    // Add Key (Collectible now, not immediate target)
    addObject("key", Vector3(0, 1, -20), Vector3(0, 0, 0), Vector3(0.5, 0.5, 0.5), true, false, 1.0f);

    // Add Door Mat Trigger (Invisible, logic handled in Game.cpp)
    // Positioned at (0, 0, -45) which is in front of the back wall (-50)
    // Note: We use the same key "door_mat" for the trigger logic in Game.cpp
    // But now we also render the model.
    addObject("doorMat", Vector3(0, 0.1, -45), Vector3(0, 0, 0), Vector3(0.05, 0.05, 0.05), false, false, 0.0f);
    
    // Add Carpet Model under furniture
    addObject("carpet", Vector3(11, 0.1, -5), Vector3(0, 180, 0), Vector3(0.2, 0.3, 0.2), false, false, 0.0f);

    // Add Door Model
    // Positioned at the back wall (-50), slightly forward to avoid z-fighting
    addObject("door", Vector3(0, 0, -53), Vector3(0, 0, 0), Vector3(3, 3, 3), false, false, 0.5f);

    // Add invisible trigger for door logic (using "door_mat" key as expected by Game.cpp)
    addObject("door_mat", Vector3(2, 0, -45), Vector3(0, 0, 0), Vector3(0, 0, 0), false, false, 0.0f);

    std::cout << "Level 1 Loaded" << std::endl;
}

void Level1::draw() {
    Level::draw();
    // Door is now drawn as part of the objects list
}

void Level1::update() {
    // Rotate collectibles
    for (auto& obj : objects) {
        if (obj.isCollectible || obj.isTarget) {
            obj.rotation.y += 1.0f;
        }
    }
}
