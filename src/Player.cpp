#include "../include/Player.h"
#include "../include/Game.h"
#include "../include/glut.h"
#include <cmath>
#include <windows.h>

#define PI 3.14159265

Player::Player() {
    position = Vector3(0, 0, 35);
    rotation = 180;
    pitch = 0;
    hasKey = false;
    isBumping = false;
    bumpTime = 0.0f;
    bumpDirection = 0.0f;
    bumpOffset = Vector3(0, 0, 0);
    stumbleRotation = 0.0f;
    isOnTrampoline = false;
    isJumpingOnTrampoline = false;
    isMountingTrampoline = false;
    isDismountingTrampoline = false;
    trampolineJumpTime = 0.0f;
    trampolineJumpHeight = 6.0f; 
    transitionTime = 0.0f;
    trampolineCenter = Vector3(0, 0, 0);
    mountStartPos = Vector3(0, 0, 0);
    dismountTargetPos = Vector3(0, 0, 0);
    
    // Walking animation
    isWalking = false;
    walkAnimTime = 0.0f;
    limbSwingAngle = 0.0f;
    walkBounce = 0.0f;
}

void Player::loadModel(char* path) {
    model.Load(path);
    playerTex.Load("assets/textures/player.bmp");
    
    // Load Key Model and Texture
    keyModel.Load("assets/models/living_room/key.3ds");
    keyTex.Load("assets/textures/golden.bmp");
    
    // Apply texture to key
    for (int i = 0; i < keyModel.numMaterials; i++) {
        keyModel.Materials[i].tex = keyTex;
        keyModel.Materials[i].textured = true;
    }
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
    
    // Apply cartoon bounce during walking
    float bounceY = walkBounce;
    glTranslatef(position.x + bumpOffset.x, position.y + 0.5f + bumpOffset.y + bounceY, position.z + bumpOffset.z);
    glRotatef(rotation, 0, 1, 0);
    glRotatef(pitch, 1, 0, 0);
    
    // Enable textures
    glEnable(GL_TEXTURE_2D);
    playerTex.Use();
    
    // Auto texture coords for primitives
    glEnable(GL_TEXTURE_GEN_S);
    glEnable(GL_TEXTURE_GEN_T);
    glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
    glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);

    // --- Robot Torso ---
    glColor3f(0.15f, 0.55f, 0.65f); // Darker Teal base
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.0f);
    glScalef(0.8f, 1.0f, 0.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Chest Detail (White Panel with glow effect)
    glColor3f(0.95f, 0.95f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.26f);
    glScalef(0.6f, 0.6f, 0.05f);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Chest light (cyan glow)
    glColor3f(0.3f, 0.9f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.29f);
    glutSolidSphere(0.12, 12, 12);
    glPopMatrix();
    
    // Belt detail
    glColor3f(0.6f, 0.6f, 0.6f);
    glPushMatrix();
    glTranslatef(0.0f, 0.35f, 0.0f);
    glScalef(0.85f, 0.1f, 0.55f);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Belt buckle
    glColor3f(1.0f, 0.8f, 0.0f); // Gold
    glPushMatrix();
    glTranslatef(0.0f, 0.35f, 0.28f);
    glScalef(0.15f, 0.12f, 0.05f);
    glutSolidCube(1.0);
    glPopMatrix();

    // --- Robot Head ---
    glColor3f(0.2f, 0.6f, 0.7f); // Teal/Blue
    glPushMatrix();
    glTranslatef(0.0f, 1.65f, 0.0f);
    glScalef(0.6f, 0.6f, 0.5f);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Face visor (dark)
    glColor3f(0.1f, 0.1f, 0.15f);
    glPushMatrix();
    glTranslatef(0.0f, 1.65f, 0.26f);
    glScalef(0.5f, 0.3f, 0.02f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Eyes (Bright Yellow/Orange glow)
    glColor3f(1.0f, 0.9f, 0.2f);
    glPushMatrix();
    glTranslatef(-0.12f, 1.68f, 0.27f);
    glutSolidSphere(0.08, 10, 10);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.12f, 1.68f, 0.27f);
    glutSolidSphere(0.08, 10, 10);
    glPopMatrix();

    // Ears (Red sensors)
    glColor3f(0.9f, 0.15f, 0.15f);
    glPushMatrix();
    glTranslatef(-0.35f, 1.65f, 0.0f);
    glScalef(0.1f, 0.25f, 0.25f);
    glutSolidSphere(1.0, 10, 10);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.35f, 1.65f, 0.0f);
    glScalef(0.1f, 0.25f, 0.25f);
    glutSolidSphere(1.0, 10, 10);
    glPopMatrix();

    // Antenna
    glColor3f(0.7f, 0.7f, 0.7f);
    glPushMatrix();
    glTranslatef(0.0f, 2.0f, 0.0f);
    glScalef(0.05f, 0.3f, 0.05f);
    glutSolidCube(1.0);
    glPopMatrix();
    glColor3f(1.0f, 0.2f, 0.2f); // Bright red tip
    glPushMatrix();
    glTranslatef(0.0f, 2.2f, 0.0f);
    glutSolidSphere(0.1, 10, 10);
    glPopMatrix();

    // --- Animated Arms ---
    glColor3f(0.2f, 0.6f, 0.7f);
    
    // Left Arm (swings with walking)
    glPushMatrix();
    glTranslatef(-0.55f, 1.3f, 0.0f); // Shoulder pivot
    glRotatef(limbSwingAngle, 1, 0, 0); // Swing forward/back
    glTranslatef(0.0f, -0.3f, 0.0f); // Offset to arm center
    glScalef(0.25f, 0.7f, 0.25f);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Left Hand
    glColor3f(0.9f, 0.75f, 0.6f); // Skin tone
    glPushMatrix();
    glTranslatef(-0.55f, 1.3f, 0.0f);
    glRotatef(limbSwingAngle, 1, 0, 0);
    glTranslatef(0.0f, -0.7f, 0.0f);
    glutSolidSphere(0.12, 8, 8);
    glPopMatrix();
    
    // Right Arm (opposite swing)
    glColor3f(0.2f, 0.6f, 0.7f);
    glPushMatrix();
    glTranslatef(0.55f, 1.3f, 0.0f);
    glRotatef(-limbSwingAngle, 1, 0, 0); // Opposite direction
    glTranslatef(0.0f, -0.3f, 0.0f);
    glScalef(0.25f, 0.7f, 0.25f);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Right Hand
    glColor3f(0.9f, 0.75f, 0.6f);
    glPushMatrix();
    glTranslatef(0.55f, 1.3f, 0.0f);
    glRotatef(-limbSwingAngle, 1, 0, 0);
    glTranslatef(0.0f, -0.7f, 0.0f);
    glutSolidSphere(0.12, 8, 8);
    glPopMatrix();

    // --- Key (If Collected) ---
    if (hasKey) {
        glPushMatrix();
        glTranslatef(0.55f, 1.3f, 0.0f);
        glRotatef(-limbSwingAngle, 1, 0, 0);
        glTranslatef(0.1f, -0.5f, 0.3f);
        glRotatef(90, 0, 1, 0);
        glRotatef(45, 0, 0, 1);
        glScalef(0.3f, 0.3f, 0.3f);
        glColor3f(1.0f, 1.0f, 1.0f);
        keyModel.Draw();
        glPopMatrix();
        
        // Re-enable player texture after drawing key to prevent texture bleeding
        playerTex.Use();
    }

    // --- Animated Legs ---
    glColor3f(0.15f, 0.5f, 0.6f); // Slightly darker teal
    
    // Left Leg (opposite swing to left arm)
    glPushMatrix();
    glTranslatef(-0.25f, 0.35f, 0.0f); // Hip pivot
    glRotatef(-limbSwingAngle, 1, 0, 0); // Opposite to left arm
    glTranslatef(0.0f, -0.35f, 0.0f);
    glScalef(0.25f, 0.7f, 0.3f);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Right Leg (opposite swing to right arm)
    glPushMatrix();
    glTranslatef(0.25f, 0.35f, 0.0f);
    glRotatef(limbSwingAngle, 1, 0, 0); // Opposite to right arm
    glTranslatef(0.0f, -0.35f, 0.0f);
    glScalef(0.25f, 0.7f, 0.3f);
    glutSolidCube(1.0);
    glPopMatrix();

    // --- Feet (Red Boots) ---
    glColor3f(0.9f, 0.15f, 0.15f);
    
    // Left Foot (follows leg rotation)
    glPushMatrix();
    glTranslatef(-0.25f, 0.35f, 0.0f);
    glRotatef(-limbSwingAngle, 1, 0, 0);
    glTranslatef(0.0f, -0.75f, 0.1f);
    glScalef(0.3f, 0.2f, 0.5f);
    glutSolidCube(1.0);
    glPopMatrix();
    
    // Right Foot
    glPushMatrix();
    glTranslatef(0.25f, 0.35f, 0.0f);
    glRotatef(limbSwingAngle, 1, 0, 0);
    glTranslatef(0.0f, -0.75f, 0.1f);
    glScalef(0.3f, 0.2f, 0.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Disable texture gen
    glDisable(GL_TEXTURE_GEN_S);
    glDisable(GL_TEXTURE_GEN_T);

    glColor3f(1.0f, 1.0f, 1.0f);

    glPopMatrix();
}

void Player::update(float deltaTime) {
    // Update mounting animation (jumping onto trampoline)
    if (isMountingTrampoline) {
        transitionTime += deltaTime;
        float mountDuration = 0.8f; // Slightly longer for smoother motion
        float t = transitionTime / mountDuration;
        
        if (t >= 1.0f) {
            // Finish mounting, start bouncing
            isMountingTrampoline = false;
            isJumpingOnTrampoline = true;
            trampolineJumpTime = 0.0f;
            position.x = trampolineCenter.x;
            position.z = trampolineCenter.z;
            position.y = 0.0f;
        } else {
            // Smooth parabolic jump onto trampoline
            float smoothT = t * t * (3.0f - 2.0f * t); // Smoothstep
            position.x = mountStartPos.x + (trampolineCenter.x - mountStartPos.x) * smoothT;
            position.z = mountStartPos.z + (trampolineCenter.z - mountStartPos.z) * smoothT;
            
            // Parabolic arc (goes up then down) - same as dismount
            float jumpHeight = 4.5f;
            float arc = sin(t * 3.14159f);
            position.y = jumpHeight * arc * arc; // Squared for smoother peak
        }
    }
    
    // Update dismounting animation (jumping off trampoline)
    if (isDismountingTrampoline) {
        transitionTime += deltaTime;
        float dismountDuration = 0.8f; // Match mounting duration
        float t = transitionTime / dismountDuration;
        
        if (t >= 1.0f) {
            // Finish dismounting
            isDismountingTrampoline = false;
            isOnTrampoline = false;
            position = dismountTargetPos;
            position.y = 0.0f;
        } else {
            // Smooth parabolic jump off trampoline
            float smoothT = t * t * (3.0f - 2.0f * t); // Smoothstep
            position.x = trampolineCenter.x + (dismountTargetPos.x - trampolineCenter.x) * smoothT;
            position.z = trampolineCenter.z + (dismountTargetPos.z - trampolineCenter.z) * smoothT;
            
            // Parabolic arc (goes up then down) - smoother curve
            float jumpHeight = 4.5f;
            float arc = sin(t * 3.14159f);
            position.y = jumpHeight * arc * arc; // Squared for smoother peak
        }
    }
    
    // Update trampoline bouncing animation
    if (isJumpingOnTrampoline) {
        trampolineJumpTime += deltaTime * 0.5f; // Slowed down for more realistic bouncing
        
        // Continuous bouncing with sine wave
        float bouncePhase = trampolineJumpTime * 3.14159f * 2.0f;
        float bounce = fabs(sin(bouncePhase)) * trampolineJumpHeight;
        position.y = bounce;
        
        // Keep player centered on trampoline
        position.x = trampolineCenter.x;
        position.z = trampolineCenter.z;
    }
    
    // Update bump animation
    if (isBumping) {
        bumpTime += deltaTime;
        
        float duration = 0.2f;
        float t = bumpTime / duration;
        
        if (t >= 1.0f) {
            isBumping = false;
            bumpTime = 0.0f;
            bumpOffset = Vector3(0, 0, 0);
            stumbleRotation = 0.0f;
        } else {
            float pushback = 0.5f * (1.0f - pow(t, 3));
            bumpOffset.x = -pushback * cos(bumpDirection);
            bumpOffset.z = -pushback * sin(bumpDirection);
            bumpOffset.y = 0.0f;
            stumbleRotation = 0.0f;
        }
    }
    
    // Walking animation - CARTOON STYLE!
    if (isWalking) {
        walkAnimTime += deltaTime * 18.0f; // Fast frantic toy robot speed
        
        // Exaggerated limb swing (±55 degrees) with snappy easing
        float rawSwing = sin(walkAnimTime);
        float snappySwing = rawSwing * fabs(rawSwing); // Sharper at peaks
        limbSwingAngle = snappySwing * 55.0f;
        
        // Bouncy vertical hop (double frequency for that wind-up toy feel)
        walkBounce = fabs(sin(walkAnimTime * 2.0f)) * 0.15f;
        
        isWalking = false; // Reset each frame, set again if moving
    } else {
        // Quickly snap back to neutral pose (toy-like abrupt stop)
        limbSwingAngle *= 0.7f;
        walkBounce *= 0.7f;
        if (fabs(limbSwingAngle) < 1.0f) {
            limbSwingAngle = 0.0f;
            walkBounce = 0.0f;
        }
    }
}

Vector3 Player::getNextPosition(float d, float r) const {
    Vector3 nextPos = position;
    float nextRot = rotation + r;
    
    float rad = nextRot * PI / 180.0;
    nextPos.x += d * sin(rad);
    nextPos.z += d * cos(rad);
    
    return nextPos;
}

void Player::move(float d, float r) {
    rotation += r;
    
    float rad = rotation * PI / 180.0;
    position.x += d * sin(rad);
    position.z += d * cos(rad);
    
    // Trigger walking animation if moving forward/backward
    if (fabs(d) > 0.01f) {
        isWalking = true;
    }
}

void Player::moveWithCollisionCheck(float d, float r, Game* game) {
    // Don't allow movement while on trampoline or during transitions
    if (isJumpingOnTrampoline || isMountingTrampoline || isDismountingTrampoline) return;
    
    // Get the next position if we were to move
    Vector3 nextPos = getNextPosition(d, r);
    
    // Check if moving would cause a collision
    Vector3 collisionNormal;
    std::string collidedObjectKey = "";
    if (!game->checkCollisionAtPosition(nextPos, &collidedObjectKey)) {
        // Safe to move
        move(d, r);
        // Walking animation is triggered in move()
    } else {
        // Can't move - trigger bump animation
        rotation += r; // Still allow rotation
        
        // Start bump animation
        isBumping = true;
        bumpTime = 0.0f;
        
        // Bump direction is opposite to movement direction
        float moveRad = (rotation + r) * PI / 180.0;
        float moveDirX = d * sin(moveRad);
        float moveDirZ = d * cos(moveRad);
        bumpDirection = atan2(moveDirZ, moveDirX);
        
        // Only play collision sound if NOT colliding with trampoline, key, or toybox
        if (collidedObjectKey != "trampoline" && collidedObjectKey != "key" && collidedObjectKey != "toybox") {
            PlaySound(TEXT("assets/sounds/bump.wav"), NULL, SND_FILENAME | SND_ASYNC);
        }
    }
}

void Player::startTrampolineJump(const Vector3& trampolinePos) {
    isOnTrampoline = true;
    isMountingTrampoline = true;
    isJumpingOnTrampoline = false; // Don't start bouncing yet
    transitionTime = 0.0f;
    trampolineCenter = trampolinePos;
    mountStartPos = position; // Save current position as starting point
}

void Player::exitTrampoline() {
    isJumpingOnTrampoline = false;
    isDismountingTrampoline = true;
    transitionTime = 0.0f;
    
    // Calculate landing position (jump forward)
    float rad = rotation * PI / 180.0;
    float exitDistance = 6.0f;
    
    dismountTargetPos.x = trampolineCenter.x + exitDistance * sin(rad);
    dismountTargetPos.z = trampolineCenter.z + exitDistance * cos(rad);
    dismountTargetPos.y = 0.0f;
}

bool Player::isNearTrampoline(const Vector3& trampolinePos) const {
    float dx = position.x - trampolinePos.x;
    float dz = position.z - trampolinePos.z;
    float distance = sqrt(dx * dx + dz * dz);
    return distance < 5.0f; // Within 5 units of the trampoline
}
