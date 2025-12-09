#include "../include/Level2.h"
#include <iostream>

void Level2::load() {
    // Initialize lavalamp light animation
    lavaLampLightPhase = 0.0f;
    
    // Load Textures
    groundTex.Load("assets/textures/bedroom_floor.bmp");
    wallTex.Load("assets/textures/kidsBedroomWall.bmp");
    ceilingTex.Load("assets/textures/kidsBedroomWall.bmp"); // Using wall texture for ceiling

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
    loadModel("gear", "assets/models/collectibles/Gear.3DS");
    loadModel("toybox", "assets/models/bedroom/toybox.3ds");
    loadModel("carpet", "assets/models/living_room/carpet.3ds");
    loadModel("toygirl", "assets/models/bedroom/Toy girl.3ds");
    loadModel("toyelephant", "assets/models/bedroom/toyelephant.3DS");
    loadModel("toycat", "assets/models/bedroom/toycat.3DS");
    loadModel("trampoline", "assets/models/bedroom/trampoline.3ds");
    loadModel("lavalamp", "assets/models/lava.3ds");

    // Apply textures to the trampoline manually
    if (models.find("trampoline") != models.end()) {
        Model_3DS* trampoline = models["trampoline"];
        GLTexture tex_trampoline;
        tex_trampoline.Load("assets/textures/trampolinetext.bmp");

        for (int i = 0; i < trampoline->numMaterials; i++) {
            trampoline->Materials[i].tex = tex_trampoline;
            trampoline->Materials[i].textured = true;
        }
    }

    // Apply textures to the lavalamp manually
    if (models.find("lavalamp") != models.end())
    {
        Model_3DS *lavalamp = models["lavalamp"];

        // Calculate center of mass to fix rotation pivot
        float minX = 100000.0f, minY = 100000.0f, minZ = 100000.0f;
        float maxX = -100000.0f, maxY = -100000.0f, maxZ = -100000.0f;
        bool hasVerts = false;

        for (int i = 0; i < lavalamp->numObjects; i++)
        {
            for (int j = 0; j < lavalamp->Objects[i].numVerts; j++)
            {
                float x = lavalamp->Objects[i].Vertexes[3*j];
                float y = lavalamp->Objects[i].Vertexes[3*j+1];
                float z = lavalamp->Objects[i].Vertexes[3*j+2];

                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
                if (z < minZ) minZ = z;
                if (z > maxZ) maxZ = z;
                hasVerts = true;
            }
        }

        if (hasVerts)
        {
            float centerX = (minX + maxX) / 2.0f;
            float centerY = (minY + maxY) / 2.0f;
            float centerZ = (minZ + maxZ) / 2.0f;

            lavalamp->pos.x = -centerX;
            lavalamp->pos.y = -centerY;
            lavalamp->pos.z = -centerZ;
        }

        GLTexture tex_lavalamp_metal, tex_lavalamp_body;
        tex_lavalamp_metal.Load("assets/textures/lavalampmetal.bmp");
        tex_lavalamp_body.Load("assets/textures/lavalampbody.bmp");

        // Debug: print material names
        std::cout << "Lavalamp has " << lavalamp->numMaterials << " materials:" << std::endl;
        for (int i = 0; i < lavalamp->numMaterials; i++)
        {
            std::string matName = lavalamp->Materials[i].name;
            std::cout << "Material [" << i << "]: " << matName << std::endl;
        }

        // Apply textures: metal to top and bottom (first and last materials), body to the rest
        for (int i = 0; i < lavalamp->numMaterials; i++)
        {
            // Set solid white color to prevent texture blending
            lavalamp->Materials[i].color.r = 255;
            lavalamp->Materials[i].color.g = 255;
            lavalamp->Materials[i].color.b = 255;
            lavalamp->Materials[i].color.a = 255;
            
            // First and last materials are metallic (top cap and bottom base)
            if (i == 0 || i == lavalamp->numMaterials - 1)
            {
                lavalamp->Materials[i].tex = tex_lavalamp_metal;
                lavalamp->Materials[i].textured = true;
            }
            else
            {
                // All middle materials are the glowing body
                lavalamp->Materials[i].tex = tex_lavalamp_body;
                lavalamp->Materials[i].textured = true;
            }
        }
    }

    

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

    if (models.find("desk") != models.end()) {
        Model_3DS* carpet = models["desk"];
        GLTexture tex_mat;
        tex_mat.Load("assets/textures/bed/seamless-wood-texture-free-22.bmp");
        for (int i = 0; i < carpet->numMaterials; i++) {
            carpet->Materials[i].tex = tex_mat;
            carpet->Materials[i].textured = true;
        }
    }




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
    addObjectWithBox("bed", Vector3(-30, 0, -37), Vector3(0, 0, 0), Vector3(0.03, 0.03, 0.03), false, false, Vector3(7.5f, 3.0f, 12.0f));
    addObjectWithBox("desk", Vector3(15, 0, 0), Vector3(0, 0, 0), Vector3(10, 10, 10), false, false, Vector3(3.5f, 6.0f, 8.0f));
    addObjectWithBox("toy", Vector3(-10, 5, 10), Vector3(0, 0, 0), Vector3(1, 1, 2), false, false, Vector3(6.0f, 6.0f, 0.5f));
    
    // Add Trampoline in front of the slide/toy (circular collision)
    addObject("trampoline", Vector3(-10, 0, -10), Vector3(0, 0, 0), Vector3(0.09, 0.09, 0.09), false, false, 3.0f);
    
    
    // Add Lavalamp on desk
    addObject("lavalamp", Vector3(13, 5.25, 1), Vector3(90, 0, 0), Vector3(0.3, 0.3, 0.3), false, false, 0.0f);
     addObjectWithBox("toyelephant", Vector3(1, 0, 5), Vector3(0, 90, 0), Vector3(0.012f, 0.012f, 0.012f), false, false,Vector3(1.0f, 1.0f, 1.0f));
    addObject("carpet", Vector3(0, 0.1, 0), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), false, false, 0.0f);

    // Add Collectibles (5 Gears - Small)
    addObject("gear", Vector3(25, 1, -5), Vector3(0, 0, 0), Vector3(0.00012, 0.00012, 0.00012), true, false, 1.0f);
   // addObject("gear", Vector3(-2, 1, -5), Vector3(0, 0, 0), Vector3(0.00012, 0.00012, 0.00012), true, false, 1.0f);
    addObject("gear", Vector3(20, 1, 10), Vector3(0, 0, 0), Vector3(0.00012, 0.00012, 0.00012), true, false, 1.0f);
    addObject("gear", Vector3(-10, 1, -10), Vector3(0, 0, 0), Vector3(0.00012, 0.00012, 0.00012), true, false, 1.0f);
    addObject("gear", Vector3(0, 1, 15), Vector3(0, 0, 0), Vector3(0.00012, 0.00012, 0.00012), true, false, 1.0f);
    // addObject("gear", Vector3(-10, 3, -10), Vector3(0, 0, 0), Vector3(0.00012, 0.00012, 0.00012), true, false, 1.0f);
      addObject("gear", Vector3(-10, 5, -10), Vector3(0, 0, 0), Vector3(0.00012, 0.00012, 0.00012), true, false, 1.0f);
    
    // Add Target (Toy Box)
    // Increased radius from 2.0f to 5.0f so player triggers it sooner
    addObject("toybox", Vector3(0, 0, -40), Vector3(0, 0, 0), Vector3(0.2, 0.2, 0.2), false, true, 5.0f);
    
    // Fill toybox with duplicate toys - Bottom layer
    addObject("toyelephant", Vector3(-2.0f, 0.3f, -39.5f), Vector3(45, 90, 0), Vector3(0.012f, 0.012f, 0.012f), false, false, 0.0f);
    addObject("toycat", Vector3(1.8f, 0.3f, -40.8f), Vector3(30, 180, 0), Vector3(0.008f, 0.008f, 0.008f), false, false, 0.0f);
    addObject("toygirl", Vector3(0.5f, 0.3f, -39.2f), Vector3(70, 45, 0), Vector3(0.0012f, 0.0012f, 0.0012f), false, false, 0.0f);
    addObject("toyelephant", Vector3(-0.8f, 0.3f, -41.5f), Vector3(60, 270, 0), Vector3(0.013f, 0.013f, 0.013f), false, false, 0.0f);
    
    // Middle layer - more toys for fullness
    addObject("toycat", Vector3(-1.5f, 0.5f, -40.3f), Vector3(20, 90, 0), Vector3(0.009f, 0.009f, 0.009f), false, false, 0.0f);
    addObject("toygirl", Vector3(1.2f, 0.5f, -41.0f), Vector3(85, 270, 0), Vector3(0.0013f, 0.0013f, 0.0013f), false, false, 0.0f);
    addObject("toyelephant", Vector3(0.3f, 0.5f, -39.8f), Vector3(50, 180, 0), Vector3(0.011f, 0.011f, 0.011f), false, false, 0.0f);
    addObject("toycat", Vector3(-2.5f, 0.5f, -41.2f), Vector3(40, 0, 0), Vector3(0.0085f, 0.0085f, 0.0085f), false, false, 0.0f);
    addObject("toygirl", Vector3(2.0f, 0.5f, -40.5f), Vector3(65, 135, 0), Vector3(0.0014f, 0.0014f, 0.0014f), false, false, 0.0f);
    
    // Upper layer - additional toys
    addObject("toyelephant", Vector3(-1.8f, 0.7f, -40.8f), Vector3(35, 45, 0), Vector3(0.0105f, 0.0105f, 0.0105f), false, false, 0.0f);
    addObject("toycat", Vector3(0.8f, 0.7f, -40.2f), Vector3(25, 225, 0), Vector3(0.0075f, 0.0075f, 0.0075f), false, false, 0.0f);
    addObject("toygirl", Vector3(-0.5f, 0.7f, -39.5f), Vector3(55, 315, 0), Vector3(0.0011f, 0.0011f, 0.0011f), false, false, 0.0f);
    addObject("toyelephant", Vector3(2.2f, 0.7f, -41.0f), Vector3(40, 120, 0), Vector3(0.0095f, 0.0095f, 0.0095f), false, false, 0.0f);
    
    // Higher layer (y=0.85) - filling more space
    addObject("toycat", Vector3(-2.2f, 0.85f, -40.0f), Vector3(15, 60, 0), Vector3(0.008f, 0.008f, 0.008f), false, false, 0.0f);
    addObject("toygirl", Vector3(1.5f, 0.85f, -39.7f), Vector3(75, 200, 0), Vector3(0.0012f, 0.0012f, 0.0012f), false, false, 0.0f);
    addObject("toyelephant", Vector3(-0.3f, 0.85f, -40.6f), Vector3(45, 150, 0), Vector3(0.01f, 0.01f, 0.01f), false, false, 0.0f);
    addObject("toycat", Vector3(0.9f, 0.85f, -41.3f), Vector3(30, 300, 0), Vector3(0.0082f, 0.0082f, 0.0082f), false, false, 0.0f);
    
    // Near-top layer (y=1.0) - dense packing
    addObject("toygirl", Vector3(-1.6f, 1.0f, -40.5f), Vector3(60, 90, 0), Vector3(0.0013f, 0.0013f, 0.0013f), false, false, 0.0f);
    addObject("toyelephant", Vector3(0.6f, 1.0f, -39.8f), Vector3(50, 180, 0), Vector3(0.0108f, 0.0108f, 0.0108f), false, false, 0.0f);
    addObject("toycat", Vector3(-2.8f, 1.0f, -40.8f), Vector3(35, 270, 0), Vector3(0.0078f, 0.0078f, 0.0078f), false, false, 0.0f);
    
    // Top layer - Main toys prominently displayed at the top (y=1.2-1.3)
    addObject("toygirl", Vector3(-1.0f, 1.3f, -40.0f), Vector3(90, 180, 0), Vector3(0.0015f, 0.0015f, 0.0015f), false, false, 0.0f);
    addObject("toyelephant", Vector3(1.5f, 1.2f, -40.5f), Vector3(90, 270, 0), Vector3(0.015f, 0.015f, 0.015f), false, false, 0.0f);
    addObject("toycat", Vector3(-0.2f, 1.35f, -41.0f), Vector3(0, 45, 0), Vector3(0.01f, 0.01f, 0.01f), false, false, 0.0f);

    std::cout << "Level 2 Loaded" << std::endl;
}

void Level2::draw() {
    // Enable and setup lavalamp light (GL_LIGHT1)
    glEnable(GL_LIGHT1);
    
    // Lavalamp position (same as the lavalamp object position)
    GLfloat lavalamp_position[] = { 15.0f, 6.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, lavalamp_position);
    
    // Calculate interpolation factor (oscillates between 0 and 1)
    float t = (sin(lavaLampLightPhase) + 1.0f) / 2.0f;
    
    // Dark red color (when t = 0)
    float darkRed_r = 0.5f, darkRed_g = 0.0f, darkRed_b = 0.0f;
    // Light orange color (when t = 1)
    float lightOrange_r = 1.0f, lightOrange_g = 0.7f, lightOrange_b = 0.3f;
    
    // Interpolate between dark red and light orange
    float r = darkRed_r + t * (lightOrange_r - darkRed_r);
    float g = darkRed_g + t * (lightOrange_g - darkRed_g);
    float b = darkRed_b + t * (lightOrange_b - darkRed_b);
    
    GLfloat lavalamp_diffuse[] = { r, g, b, 1.0f };
    GLfloat lavalamp_ambient[] = { r * 0.3f, g * 0.3f, b * 0.3f, 1.0f };
    GLfloat lavalamp_specular[] = { r, g, b, 1.0f };
    
    glLightfv(GL_LIGHT1, GL_DIFFUSE, lavalamp_diffuse);
    glLightfv(GL_LIGHT1, GL_AMBIENT, lavalamp_ambient);
    glLightfv(GL_LIGHT1, GL_SPECULAR, lavalamp_specular);
    
    // Set attenuation for realistic light falloff
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.05f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.01f);
    
    Level::draw();
}

void Level2::update() {
    // Update lavalamp light phase
    lavaLampLightPhase += 0.05f;

    // Rotate collectibles
    for (auto& obj : objects) {
        if (obj.isCollectible) {
            obj.rotation.y += 1.0f;
        }
        if (obj.modelKey == "lavalamp")
        {
            obj.rotation.z += 1.0f;
        }
    }
}
