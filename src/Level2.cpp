#include "../include/Level2.h"
#include <iostream>

void Level2::load() {
    // Load Textures
    groundTex.Load("assets/textures/bedroom_floor.bmp");
    wallTex.Load("assets/textures/wall_bedroom.bmp");

    // Load Models
    loadModel("bed", "assets/models/bedroom/bed.3ds");
    loadModel("toy", "assets/models/bedroom/toy.3ds");
    loadModel("desk", "assets/models/bedroom/desk.3ds");
    loadModel("gear", "assets/models/collectibles/gear.3DS");
    loadModel("toybox", "assets/models/bedroom/toybox.3ds");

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
    addObject("bed", Vector3(0, 0, -15), Vector3(0, 0, 0), Vector3(3, 3, 3), false, false, 4.0f);
    addObject("desk", Vector3(15, 0, 0), Vector3(0, -90, 0), Vector3(3, 3, 3), false, false, 3.0f);
    addObject("toy", Vector3(-10, 0, 10), Vector3(0, 0, 0), Vector3(2, 2, 2), false, false, 1.0f);

    // Add Collectibles (5 Gears - Small)
    addObject("gear", Vector3(5, 1, 5), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("gear", Vector3(-5, 1, -5), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("gear", Vector3(10, 1, 10), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("gear", Vector3(-10, 1, -10), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);
    addObject("gear", Vector3(0, 1, 15), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), true, false, 1.0f);

    // Add Target (Toy Box)
    addObject("toybox", Vector3(0, 0, 20), Vector3(0, 180, 0), Vector3(0.1, 0.1, 0.1), false, true, 2.0f);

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
