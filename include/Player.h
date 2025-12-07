#pragma once
#include "Utils.h"
#include "Model_3DS.h"

// Forward declaration
class Game;

class Player {
public:
    Vector3 position;
    float rotation; // Y-axis rotation in degrees
    float pitch;    // X-axis rotation (for laying down)
    Model_3DS model;
    GLTexture playerTex;
    Model_3DS keyModel;
    GLTexture keyTex;
    bool hasKey;

    // Bump animation variables
    bool isBumping;
    float bumpTime;
    float bumpDirection; // Direction of bump pushback
    Vector3 bumpOffset; // Actual pushback offset
    float stumbleRotation; // Side-to-side stumble

    // Trampoline animation variables
    bool isOnTrampoline;
    bool isJumpingOnTrampoline;
    bool isMountingTrampoline; // Jumping onto trampoline
    bool isDismountingTrampoline; // Jumping off trampoline
    float trampolineJumpTime;
    float trampolineJumpHeight;
    float transitionTime;
    Vector3 trampolineCenter;
    Vector3 mountStartPos;
    Vector3 dismountTargetPos;

    // Walking animation variables
    bool isWalking;
    float walkAnimTime;      // Time accumulator for walk cycle
    float limbSwingAngle;    // Current swing angle for arms/legs
    float walkBounce;        // Vertical bounce for cartoon running
    
    Player();
    void loadModel(char* path);
    void setMaterialTexture(int objectIndex, GLTexture& texture);
    void draw();
    void update(float deltaTime); // Update animations
    void move(float d, float r); // d: distance (forward/back), r: rotation (left/right)
    Vector3 getNextPosition(float d, float r) const; // Calculate next position without moving
    void moveWithCollisionCheck(float d, float r, Game* game); // Move with collision detection
    void startTrampolineJump(const Vector3& trampolinePos); // Jump onto trampoline
    void exitTrampoline(); // Jump off trampoline
    bool isNearTrampoline(const Vector3& trampolinePos) const; // Check if near trampoline
};
