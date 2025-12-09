#pragma once
#include "Player.h"
#include "Camera.h"
#include "Level.h"

class Game {
public:
    Player player;
    Camera camera;
    Level* currentLevel;
    GLTexture robotTex; // Added texture for robot
    int score;
    float timeLeft;
    int width, height;
    float lightAngle; // For light animation
    bool level1Complete;
    bool gameOver;
    bool hasKey; // Track if player has the key
    
    // Mouse control variables
    int lastMouseX, lastMouseY;
    bool firstMouse;

    // Animation variables
    bool isWinningAnimation;
    bool isLosingAnimation;
    float animationTime;
    Vector3 animationStartPos;
    float animationStartRot;

    // Transition variables
    bool isTransitioning;
    float transitionTime;
    float transitionDuration;

    // Trampoline tracking
    Vector3 trampolinePosition;
    bool hasTrampoline;

    Game();
    void init();
    void render();
    void update();
    void handleInput(unsigned char key, int x, int y);
    void handleMouseMove(int x, int y);
    void handleSpecialInput(int key, int x, int y);
    void reshape(int w, int h);
    void checkCollisions();
    void renderScore();
    void renderTimer();
    void renderCollectibles(); // Render collectible counter with icon
    void switchLevel();
    bool checkCollisionAtPosition(const Vector3& pos, std::string* collidedObjectKey = nullptr); // Check if position collides with obstacles
    
    // Collectible tracking
    int getCollectedCount();
    int getTotalCollectibles();
};
