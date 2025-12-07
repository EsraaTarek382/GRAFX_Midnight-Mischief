#include "../include/Level.h"
#include "../include/glut.h"

void Level::loadModel(std::string key, char* path) {
    Model_3DS* m = new Model_3DS();
    m->Load(path);
    models[key] = m;
    isDoorOpen = false; // Default closed
}

void Level::addObject(std::string modelKey, Vector3 pos, Vector3 rot, Vector3 scale, bool collectible, bool target, float radius) {
    GameObject obj;
    obj.position = pos;
    obj.rotation = rot;
    obj.scale = scale;
    obj.modelKey = modelKey;
    obj.isCollectible = collectible;
    obj.isTarget = target;
    obj.isActive = true;
    obj.radius = radius;
    obj.collisionType = COLLISION_CIRCLE;
    obj.boxSize = Vector3(0, 0, 0);
    objects.push_back(obj);
}

void Level::addObjectWithBox(std::string modelKey, Vector3 pos, Vector3 rot, Vector3 scale, bool collectible, bool target, Vector3 boxSize) {
    GameObject obj;
    obj.position = pos;
    obj.rotation = rot;
    obj.scale = scale;
    obj.modelKey = modelKey;
    obj.isCollectible = collectible;
    obj.isTarget = target;
    obj.isActive = true;
    obj.radius = 0.0f;
    obj.collisionType = COLLISION_BOX;
    obj.boxSize = boxSize;
    objects.push_back(obj);
}

void Level::draw() {
    for (auto& obj : objects) {
        if (!obj.isActive) continue;

        glPushMatrix();
        glTranslatef(obj.position.x, obj.position.y, obj.position.z);
        glRotatef(obj.rotation.x, 1, 0, 0);
        glRotatef(obj.rotation.y, 0, 1, 0);
        glRotatef(obj.rotation.z, 0, 0, 1);
        glScalef(obj.scale.x, obj.scale.y, obj.scale.z);
        
        if (models.find(obj.modelKey) != models.end() && models[obj.modelKey]->numObjects > 0) {
            // Reset color to white to ensure textures are not tinted
            glColor3f(1.0f, 1.0f, 1.0f);
            models[obj.modelKey]->Draw();
        } else {
            // Fallback - skip for debug collision objects
            if (obj.modelKey.find("kitchen_collision_") != std::string::npos) {
                // Don't render anything - wireframe is drawn in Level1::draw()
            } else if (obj.isCollectible) {
                glColor3f(1.0f, 1.0f, 0.0f); // Yellow Collectible
                glutSolidSphere(0.5, 10, 10);
            } else if (obj.isTarget) {
                glColor3f(1.0f, 0.0f, 1.0f); // Magenta Target
                glutSolidTeapot(1.0);
            } else {
                glColor3f(1.0f, 0.0f, 0.0f); // Red Obstacle
                glutSolidCube(2.0);
            }
        }
        glPopMatrix();

        // DEBUG: Draw collision box wireframe
        // if (obj.collisionType == COLLISION_BOX && obj.boxSize.x > 0) {
        //     glPushMatrix();
        //     glTranslatef(obj.position.x, obj.position.y + obj.boxSize.y, obj.position.z);
            
        //     glDisable(GL_LIGHTING);
        //     glDisable(GL_TEXTURE_2D);
        //     glColor3f(1.0f, 0.0f, 0.0f); // Red wireframe
        //     glLineWidth(2.0f);
            
        //     float x = obj.boxSize.x;
        //     float y = obj.boxSize.y;
        //     float z = obj.boxSize.z;
            
        //     glBegin(GL_LINES);
        //     // Bottom face
        //     glVertex3f(-x, -y, -z); glVertex3f(x, -y, -z);
        //     glVertex3f(x, -y, -z); glVertex3f(x, -y, z);
        //     glVertex3f(x, -y, z); glVertex3f(-x, -y, z);
        //     glVertex3f(-x, -y, z); glVertex3f(-x, -y, -z);
        //     // Top face
        //     glVertex3f(-x, y, -z); glVertex3f(x, y, -z);
        //     glVertex3f(x, y, -z); glVertex3f(x, y, z);
        //     glVertex3f(x, y, z); glVertex3f(-x, y, z);
        //     glVertex3f(-x, y, z); glVertex3f(-x, y, -z);
        //     // Vertical edges
        //     glVertex3f(-x, -y, -z); glVertex3f(-x, y, -z);
        //     glVertex3f(x, -y, -z); glVertex3f(x, y, -z);
        //     glVertex3f(x, -y, z); glVertex3f(x, y, z);
        //     glVertex3f(-x, -y, z); glVertex3f(-x, y, z);
        //     glEnd();
            
        //     glEnable(GL_LIGHTING);
        //     glPopMatrix();
        // }
    }
}

void Level::renderGround() {
    glDisable(GL_LIGHTING);
    glColor3f(1.0, 1.0, 1.0);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, groundTex.texture[0]);

    glPushMatrix();
    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0); glVertex3f(-50, 0, -50);
    glTexCoord2f(10, 0); glVertex3f(50, 0, -50);
    glTexCoord2f(10, 10); glVertex3f(50, 0, 50);
    glTexCoord2f(0, 10); glVertex3f(-50, 0, 50);
    glEnd();
    glPopMatrix();

    glEnable(GL_LIGHTING);
}

void Level::renderWalls() {
    // Simple walls
    glDisable(GL_LIGHTING);
    glColor3f(1.0, 1.0, 1.0);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, wallTex.texture[0]);

    // Back Wall
    glPushMatrix();
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0); glVertex3f(-50, 0, -50);
    glTexCoord2f(5, 0); glVertex3f(50, 0, -50);
    glTexCoord2f(5, 5); glVertex3f(50, 20, -50);
    glTexCoord2f(0, 5); glVertex3f(-50, 20, -50);
    glEnd();
    glPopMatrix();
    
    // Left Wall
    glPushMatrix();
    glBegin(GL_QUADS);
    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(-50, 0, 50);
    glTexCoord2f(5, 0); glVertex3f(-50, 0, -50);
    glTexCoord2f(5, 5); glVertex3f(-50, 20, -50);
    glTexCoord2f(0, 5); glVertex3f(-50, 20, 50);
    glEnd();
    glPopMatrix();

    // Right Wall
    glPushMatrix();
    glBegin(GL_QUADS);
    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(50, 0, -50);
    glTexCoord2f(5, 0); glVertex3f(50, 0, 50);
    glTexCoord2f(5, 5); glVertex3f(50, 20, 50);
    glTexCoord2f(0, 5); glVertex3f(50, 20, -50);
    glEnd();
    glPopMatrix();

    // Front Wall
    glPushMatrix();
    glBegin(GL_QUADS);
    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0); glVertex3f(50, 0, 50);
    glTexCoord2f(5, 0); glVertex3f(-50, 0, 50);
    glTexCoord2f(5, 5); glVertex3f(-50, 20, 50);
    glTexCoord2f(0, 5); glVertex3f(50, 20, 50);
    glEnd();
    glPopMatrix();

    glEnable(GL_LIGHTING);
}

void Level::renderCeiling() {
    glDisable(GL_LIGHTING);
    glColor3f(1.0, 1.0, 1.0);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, ceilingTex.texture[0]);

    // Ceiling at y=20 (same height as wall tops)
    glPushMatrix();
    glBegin(GL_QUADS);
    glNormal3f(0, -1, 0); // Normal pointing down into the room
    glTexCoord2f(0, 0); glVertex3f(-50, 20, 50);
    glTexCoord2f(10, 0); glVertex3f(50, 20, 50);
    glTexCoord2f(10, 10); glVertex3f(50, 20, -50);
    glTexCoord2f(0, 10); glVertex3f(-50, 20, -50);
    glEnd();
    glPopMatrix();

    glEnable(GL_LIGHTING);
}
