#include "../include/Player.h"
#include "../include/glut.h"
#include <cmath>

#define PI 3.14159265

Player::Player() {
    position = Vector3(0, 0, 0);
    rotation = 0;
}

void Player::loadModel(char* path) {
    model.Load(path);
}

void Player::setMaterialTexture(int objectIndex, GLTexture& texture) {
    if (objectIndex < model.numObjects && model.Objects[objectIndex].numMatFaces > 0) {
        int matIndex = model.Objects[objectIndex].MatFaces[0].MatIndex;
        model.Materials[matIndex].tex = texture;
        model.Materials[matIndex].textured = true;
    }
}

void Player::draw() {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    glRotatef(rotation, 0, 1, 0);
    
    if (model.numObjects > 0) {
        // Scale down the player to be a small toy robot
        glScalef(0.2f, 0.2f, 0.2f);
        model.Draw();
    } else {
        // Fallback if model not loaded
        glPushMatrix();
        glScalef(1.0f, 2.0f, 1.0f);
        glColor3f(0.0f, 1.0f, 0.0f); // Green Player
        glutSolidCube(1.0);
        glPopMatrix();
    }

    glPopMatrix();
}

void Player::move(float d, float r) {
    rotation += r;
    
    float rad = rotation * PI / 180.0;
    position.x += d * sin(rad);
    position.z += d * cos(rad);
}
