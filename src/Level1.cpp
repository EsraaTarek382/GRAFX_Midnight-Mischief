#include "../include/Level1.h"
#include <iostream>

void Level1::load()
{
    // Initialize lavalamp light animation
    lavaLampLightPhase = 0.0f;
    
    // Load Textures
    groundTex.Load("assets/textures/bedroom_floor.bmp");
    wallTex.Load("assets/textures/wall_living.bmp");

    // Load Models
    loadModel("sofa", "assets/models/living_room/sofa.3ds");

    // Apply textures to the sofa manually
    if (models.find("sofa") != models.end())
    {
        Model_3DS *sofa = models["sofa"];
        GLTexture tex_s3;
        tex_s3.Load("assets/textures/fabric.bmp");
        for (int i = 0; i < sofa->numMaterials; i++)
        {
            std::string matName = sofa->Materials[i].name;
            sofa->Materials[i].tex = tex_s3;
            sofa->Materials[i].textured = true;
        }
    }

    loadModel("table", "assets/models/living_room/table.3ds");
    // Apply textures to the table manually
    if (models.find("table") != models.end())
    {
        Model_3DS *table = models["table"];
        GLTexture tex_wood, tex_reflection;
        tex_wood.Load("assets/textures/wood.bmp");
        tex_reflection.Load("assets/textures/Reflexion.bmp");

        for (int i = 0; i < table->numMaterials; i++)
        {
            std::string matName = table->Materials[i].name;
            // Check for both "Reflexion" and the potential mangled name from the warning
            if (matName.find("Wood_Tabl") != std::string::npos)
            {
                table->Materials[i].tex = tex_wood;
                table->Materials[i].textured = true;
            }
            else if (matName.find("Reflexion") != std::string::npos || matName.find("Reflexionbmp") != std::string::npos)
            {
                table->Materials[i].tex = tex_reflection;
                table->Materials[i].textured = true;
            }
        }
    }

    loadModel("chair", "assets/models/chair1/Modern Chair of mine1.3ds");

    // Apply textures to the chair manually (as it was in the original code)
    if (models.find("chair") != models.end())
    {
        Model_3DS *chair = models["chair"];
        GLTexture tex_wood, tex_fabric;
        tex_wood.Load("assets/textures/wood.bmp");
        tex_fabric.Load("assets/textures/fabric.bmp");

        // Helper to set texture on a specific object index
        auto setTex = [&](int objIdx, GLTexture &tex)
        {
            if (objIdx < chair->numObjects && chair->Objects[objIdx].numMatFaces > 0)
            {
                int matIndex = chair->Objects[objIdx].MatFaces[0].MatIndex;
                chair->Materials[matIndex].tex = tex;
                chair->Materials[matIndex].textured = true;
            }
        };

        // Hide object 0 (unwanted rectangle above chair) by scaling it to zero
        if (chair->numObjects > 0) {
            chair->Objects[0].pos.y = -1000.0f; // Move it far below to hide it
        }
        setTex(1, tex_fabric);
        setTex(2, tex_wood);
        setTex(3, tex_wood);
    }

    loadModel("battery", "assets/models/collectibles/battery.3ds");

    // Apply textures to the battery manually and debug material names
    if (models.find("battery") != models.end())
    {
        Model_3DS *battery = models["battery"];
        GLTexture tex_battery_body, tex_battery_detail;

        // Load textures
        tex_battery_body.Load("assets/textures/battery_body.bmp");     // Replace with the correct texture file
        tex_battery_detail.Load("assets/textures/battery_detail.bmp"); // Replace with the correct texture file

        for (int i = 0; i < battery->numMaterials; i++)
        {
            std::string matName = battery->Materials[i].name;
            std::cout << "Battery Material [" << i << "]: " << matName << std::endl;

            // Apply textures based on material names
            if (matName.find("12_Volt_Economy_Battery_0") != std::string::npos)
            {
                battery->Materials[i].tex = tex_battery_body;
                battery->Materials[i].textured = true;
            }
            else if (matName.find("Material_1") != std::string::npos)
            {
                battery->Materials[i].tex = tex_battery_detail;
                battery->Materials[i].textured = true;
            }
        }
    }

    loadModel("key", "assets/models/living_room/key.3ds");

    // Apply golden texture to the key
    if (models.find("key") != models.end())
    {
        Model_3DS *key = models["key"];
        GLTexture tex_gold;
        tex_gold.Load("assets/textures/golden.bmp");
        for (int i = 0; i < key->numMaterials; i++)
        {
            key->Materials[i].tex = tex_gold;
            key->Materials[i].textured = true;
        }
    }

    loadModel("lavalamp", "assets/models/lava.3ds");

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
        tex_lavalamp_body.Load("assets/textures/lavalamplight.bmp");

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

    // Load Door Texture
    doorTex.Load("assets/textures/door.bmp");
    doorMatTex.Load("assets/textures/doorMat.bmp");
    carpetTex.Load("assets/textures/carpet.bmp");

    // Load new models for Carpet and DoorMat
    loadModel("carpet", "assets/models/living_room/carpet.3ds");
    loadModel("doorMat", "assets/models/living_room/carpet.3ds"); // Use carpet model for doorMat
    loadModel("door", "assets/models/living_room/Inside door.3ds");

    // Apply texture to carpet model
    if (models.find("carpet") != models.end())
    {
        Model_3DS *carpet = models["carpet"];
        for (int i = 0; i < carpet->numMaterials; i++)
        {
            carpet->Materials[i].tex = carpetTex;
            carpet->Materials[i].textured = true;
        }
    }

    // Apply texture to doorMat model
    if (models.find("doorMat") != models.end())
    {
        Model_3DS *mat = models["doorMat"];
        for (int i = 0; i < mat->numMaterials; i++)
        {
            mat->Materials[i].tex = doorMatTex;
            mat->Materials[i].textured = true;
        }
    }

    // Apply texture to door model
    if (models.find("door") != models.end())
    {
        Model_3DS *door = models["door"];
        for (int i = 0; i < door->numMaterials; i++)
        {
            door->Materials[i].tex = doorTex;
            door->Materials[i].textured = true;
        }
    }

    // Load Kitchen Model (Open Kitchen in Living Room)
    loadModel("kitchen", "assets/models/kitchen/Kitchen.3ds");

    // Debug: Print kitchen material names to find required textures
    if (models.find("kitchen") != models.end())
    {
        Model_3DS *kitchen = models["kitchen"];
        std::cout << "========================================" << std::endl;
        std::cout << "Kitchen Model Debug Info:" << std::endl;
        std::cout << "Number of Materials: " << kitchen->numMaterials << std::endl;
        std::cout << "Number of Objects: " << kitchen->numObjects << std::endl;
        std::cout << "----------------------------------------" << std::endl;
        
        for (int i = 0; i < kitchen->numMaterials; i++)
        {
            std::string matName = kitchen->Materials[i].name;
            std::cout << "Material [" << i << "]: " << matName << std::endl;
            std::cout << "  - Has texture: " << (kitchen->Materials[i].textured ? "Yes" : "No") << std::endl;
        }
        
        std::cout << "----------------------------------------" << std::endl;
        for (int i = 0; i < kitchen->numObjects; i++)
        {
            std::cout << "Object [" << i << "]: " << kitchen->Objects[i].name << std::endl;
        }
        std::cout << "========================================" << std::endl;
    }

    // Apply texture to kitchen model
    if (models.find("kitchen") != models.end())
    {
        Model_3DS *kitchen = models["kitchen"];
        GLTexture tex_kitchen;
        tex_kitchen.Load("assets/textures/kitchen.bmp");
        for (int i = 0; i < kitchen->numMaterials; i++)
        {
            kitchen->Materials[i].tex = tex_kitchen;
            kitchen->Materials[i].textured = true;
        }
    }

    // Add Obstacles (Furniture scaled up to look huge)
    // Sofa 1 (L-shaped) - Using box collision for better accuracy
    addObjectWithBox("sofa", Vector3(0, 0, -5), Vector3(0, 0, 0), Vector3(2, 2, 2), false, false, Vector3(3.5f, 2.0f, 10.0f));

    // Sofa 2 (L-shaped, rotated 270 degrees) - Using box collision
    addObjectWithBox("sofa", Vector3(15, 0, -18), Vector3(0, 270, 0), Vector3(2, 2, 2), false, false, Vector3(10.0f, 2.0f, 3.5f));

    // Table - Using box collision for rectangular shape
    addObjectWithBox("table", Vector3(13, 0, 1), Vector3(0, 90, 0), Vector3(8, 8, 8), false, false, Vector3(2.0f, 4.0f, 2.0f));

    // Add Lavalamp on table
    addObject("lavalamp", Vector3(13, 5.25f, 1), Vector3(90, 0, 0), Vector3(0.3f, 0.3f, 0.3f), false, false, 0.0f);

    // Dining Table with Four Chairs - All obstacles
    addObjectWithBox("table", Vector3(-10, 0, 5), Vector3(0, 0, 0), Vector3(8, 8, 8), false, false, Vector3(2.0f, 4.0f, 2.0f));
    
    // Chair 1 - Front of table
    addObject("chair", Vector3(-10, 0, 9), Vector3(0, 180, 0), Vector3(1.5f, 1.5f, 1.5f), false, false, 1.0f);
    
    // Chair 2 - Back of table
    addObject("chair", Vector3(-10, 0, 1), Vector3(0, 0, 0), Vector3(1.5f, 1.5f, 1.5f), false, false, 1.0f);
    
    // Chair 3 - Left of table
    addObject("chair", Vector3(-14, 0, 5), Vector3(0, 90, 0), Vector3(1.5f, 1.5f, 1.5f), false, false, 1.0f);
    
    // Chair 4 - Right of table
    addObject("chair", Vector3(-6, 0, 5), Vector3(0, 270, 0), Vector3(1.5f, 1.5f, 1.5f), false, false, 1.0f);

    // Open Kitchen - Visual only (no collision)
    addObject("kitchen", Vector3(-35, 0, -10), Vector3(0, 270, 0), Vector3(5, 5, 5), false, false, 0.0f);

    // DEBUG: Kitchen collision boxes - adjust these positions manually
    // Box 1 (RED wireframe) - Kitchen counter area
    addObjectWithBox("kitchen_collision_1", Vector3(-47, 0, -11), Vector3(0, 90, 0), Vector3(1, 1, 1), false, false, Vector3(5.0f, 14.0f, 36.0f));
    // Box 2 (BLUE wireframe) - Kitchen cabinet area  
    addObjectWithBox("kitchen_collision_2", Vector3(-26, 0, -9), Vector3(0, 90, 0), Vector3(1, 1, 1), false, false, Vector3(3.0f, 10.0f, 6.0f));

    // Add Collectibles (5 Batteries - Small)
    addObject("battery", Vector3(5, 1, 5), Vector3(0, 0, 0), Vector3(0.1f, 0.1f, 0.1f), true, false, 1.0f);
    addObject("battery", Vector3(-5, 1, -5), Vector3(0, 0, 0), Vector3(0.1f, 0.1f, 0.1f), true, false, 1.0f);
    addObject("battery", Vector3(15, 1, 10), Vector3(0, 0, 0), Vector3(0.1f, 0.1f, 0.1f), true, false, 1.0f);
    addObject("battery", Vector3(-15, 1, -10), Vector3(0, 0, 0), Vector3(0.1f, 0.1f, 0.1f), true, false, 1.0f);
    addObject("battery", Vector3(-36, 1, -10), Vector3(0, 0, 0), Vector3(0.1f, 0.1f, 0.1f), true, false, 1.0f); // Between kitchen obstacles

    // Add Key (Collectible)
    addObject("key", Vector3(0, 1, -20), Vector3(0, 0, 0), Vector3(0.5f, 0.5f, 0.5f), true, false, 1.0f);

    // Add Door Mat (Visual only - no collision)
    addObject("doorMat", Vector3(1, 0.1f, -45), Vector3(0, 0, 0), Vector3(0.05f, 0.05f, 0.05f), false, false, 0.0f);

    // Add Carpet Model under furniture
    addObject("carpet", Vector3(11, 0.1f, -5), Vector3(0, 180, 0), Vector3(0.2f, 0.3f, 0.2f), false, false, 0.0f);

    // Add Door Model - THIS IS THE TRIGGER
    addObjectWithBox("door", Vector3(0, 0, -54), Vector3(0, 0, 0), Vector3(3, 3, 3), false, false, Vector3(4.5f, 6.0f, 4.0f));

    std::cout << "Level 1 Loaded" << std::endl;
}

void Level1::draw()
{
    // Enable and setup lavalamp light (GL_LIGHT1)
    glEnable(GL_LIGHT1);
    
    // Lavalamp position (same as the lavalamp object position)
    GLfloat lavalamp_position[] = { 13.0f, 4.0f, 1.0f, 1.0f };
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

void Level1::update()
{
    // Update lavalamp light phase
    lavaLampLightPhase += 0.05f;

    // Rotate collectibles
    for (auto &obj : objects)
    {
        if (obj.isCollectible || obj.isTarget )
        {
            obj.rotation.y += 1.0f;
        }
        if (obj.modelKey == "lavalamp")
        {
            obj.rotation.z += 1.0f;
        }
    }
}
