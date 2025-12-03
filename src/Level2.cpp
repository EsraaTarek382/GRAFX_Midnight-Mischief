#include "../include/Level2.h"
#include <iostream>

void Level2::load() {
    // Load Textures
    groundTex.Load("assets/textures/bedroom_floor.bmp");
    wallTex.Load("assets/textures/wall_bedroom.bmp");

    // Load Models
    loadModel("bed", "assets/models/bedroom/bed.3ds");

    // Apply textures to the bed manually
    if (models.find("bed") != models.end()) {
        Model_3DS* bed = models["bed"];
        GLTexture tex_bed_wood, tex_bed_sh, tex_bed_sh1, tex_light_wood;
        
        // Load textures from the bed folder
        tex_bed_wood.Load("assets/textures/bed/seamless-wood-texture-free-22.bmp");
        tex_bed_sh.Load("assets/textures/bed/Bed_Sh.bmp");
        tex_bed_sh1.Load("assets/textures/bed/Bed_Sh1.bmp");
        tex_light_wood.Load("assets/textures/bed/light-wood-texture_1.bmp");

        for (int i = 0; i < bed->numMaterials; i++) {
            std::string matName = bed->Materials[i].name;
            
            if (matName.find("Bed Wood") != std::string::npos) {
                bed->Materials[i].tex = tex_bed_wood;
                bed->Materials[i].textured = true;
            } else if (matName.find("Bed Sh") != std::string::npos) {
                bed->Materials[i].tex = tex_bed_sh;
                bed->Materials[i].textured = true;
            } else if (matName.find("Sh") != std::string::npos) {
                bed->Materials[i].tex = tex_bed_sh1;
                bed->Materials[i].textured = true;
            } else if (matName.find("Pellow") != std::string::npos || matName.find("Mat") != std::string::npos) {
                // Use sheet texture for pillow and mattress
                bed->Materials[i].tex = tex_bed_sh;
                bed->Materials[i].textured = true;
            } else if (matName.find("Bed Few Portion") != std::string::npos) {
                bed->Materials[i].tex = tex_light_wood;
                bed->Materials[i].textured = true;
            } else {
                // Default fallback if needed, or leave untextured
                // bed->Materials[i].tex = tex_bed_wood;
                // bed->Materials[i].textured = true;
            }
        }
    }

    loadModel("toy", "assets/models/bedroom/toy.3ds");

    // Apply textures to the toy manually
    if (models.find("toy") != models.end()) {
        Model_3DS* toy = models["toy"];
        GLTexture tex_gold, tex_player;
        tex_gold.Load("assets/textures/gold.bmp");
        tex_player.Load("assets/textures/player.bmp");

        for (int i = 0; i < toy->numMaterials; i++) {
            std::string matName = toy->Materials[i].name;
            
            if (matName.find("slide") != std::string::npos) {
                toy->Materials[i].tex = tex_gold;
                toy->Materials[i].textured = true;
            } else {
                // Apply player texture to "light" and "BOX YELLOW"
                toy->Materials[i].tex = tex_player;
                toy->Materials[i].textured = true;
            }
        }
    }
    loadModel("desk", "assets/models/bedroom/desk.3ds");
    loadModel("gear", "assets/models/collectibles/gear.3DS");
    loadModel("toybox", "assets/models/bedroom/toybox.3ds");
    loadModel("carpet", "assets/models/living_room/carpet.3ds");

    // Load and apply texture to toybox
    toyboxTex.Load("assets/textures/toyboxtext.bmp");
    Model_3DS* toyboxModel = models["toybox"];
    for (int i = 0; i < toyboxModel->numObjects; i++) {
        if (toyboxModel->Objects[i].numMatFaces > 0) {
            int matIndex = toyboxModel->Objects[i].MatFaces[0].MatIndex;
            toyboxModel->Materials[matIndex].tex = toyboxTex;
            toyboxModel->Materials[matIndex].textured = true;
        }
    }

    // Apply mat texture to carpet
    if (models.find("carpet") != models.end()) {
        Model_3DS* carpet = models["carpet"];
        GLTexture tex_mat;
        tex_mat.Load("assets/textures/doorMat.bmp");
        for (int i = 0; i < carpet->numMaterials; i++) {
            carpet->Materials[i].tex = tex_mat;
            carpet->Materials[i].textured = true;
        }
    }

    // Load and apply texture to gear
    // gearTex.Load("assets/textures/gold.bmp");
    // Model_3DS* gearModel = models["gear"];
    // for (int i = 0; i < gearModel->numObjects; i++) {
    //     if (gearModel->Objects[i].numMatFaces > 0) {
    //         int matIndex = gearModel->Objects[i].MatFaces[0].MatIndex;
    //         gearModel->Materials[matIndex].tex = gearTex;
    //         gearModel->Materials[matIndex].textured = true;
    //     }
    // }

    Model_3DS* gearModel = models["gear"];
    for (int i = 0; i < gearModel->numObjects; i++) {
    if (gearModel->Objects[i].numMatFaces > 0) {
        int matIndex = gearModel->Objects[i].MatFaces[0].MatIndex;
        // Load directly into the material's texture - creates unique texture ID
        gearModel->Materials[matIndex].tex.Load("assets/textures/gold.bmp");
        gearModel->Materials[matIndex].textured = true;
    }
}

    // Add Obstacles (Furniture scaled up)
    addObject("bed", Vector3(-30, 0, -37), Vector3(0, 0, 0), Vector3(0.03, 0.03, 0.03), false, false, 4.0f);
    addObject("desk", Vector3(15, 0, 0), Vector3(0, -90, 0), Vector3(3, 3, 3), false, false, 3.0f);
    addObject("toy", Vector3(-10, 5, 10), Vector3(0, 0, 0), Vector3(1, 1, 2), false, false, 1.0f);
    addObject("carpet", Vector3(0, 0.1, 0), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), false, false, 0.0f);

    // Add Collectibles (5 Gears - Small)
    addObject("gear", Vector3(5, 1, 5), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("gear", Vector3(-5, 1, -5), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("gear", Vector3(10, 1, 10), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("gear", Vector3(-10, 1, -10), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("gear", Vector3(0, 1, 15), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);

    // Add Target (Toy Box)
    // Moved to the other side of the room (opposite to door at z=20)
    // Assuming room is -50 to 50, door is at 20 (spawn), so other side is -40
    addObject("toybox", Vector3(0, 0, -40), Vector3(0, 0, 0), Vector3(0.1, 0.1, 0.1), false, true, 2.0f);

    std::cout << "Level 2 Loaded" << std::endl;
}

void Level2::draw() {
    Level::draw();
}

void Level2::update() {
    // Rotate collectibles
    for (auto& obj : objects) {
        if (obj.isCollectible) {
            obj.rotation.y += 1.0f;
        }
    }
}
