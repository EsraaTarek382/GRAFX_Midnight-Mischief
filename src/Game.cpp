#include "../include/Game.h"
#include "../include/Level1.h"
#include "../include/Level2.h"
#include <iostream>
#include <string>
#include <cmath>
#include <windows.h>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

Game::Game() {
    score = 0;
    currentLevel = new Level1(); // Start with Level 1
    lightAngle = 0.0f;
    timeLeft = 100.0f; // 100 seconds for the entire game
    gameOver = false;
    hasKey = false;
    firstMouse = true;
    lastMouseX = 0;
    lastMouseY = 0;
    isWinningAnimation = false;
    isLosingAnimation = false;
    animationTime = 0.0f;
    isTransitioning = false;
    transitionTime = 0.0f;
    transitionDuration = 2.0f;
    hasTrampoline = false;
    trampolinePosition = Vector3(0, 0, 0);    
}

void Game::init() {
    // Initialize OpenGL settings
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glShadeModel(GL_SMOOTH);

    // Lighting Setup
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Load assets
    player.loadModel("assets/models/robot/robot.3ds");
    
    if (currentLevel) {
        currentLevel->load();
    }

    // Init camera
    camera.setMode(THIRD_PERSON);

    // Start Background Music (Looping)
    // Using mciSendString allows BGM to play alongside PlaySound effects
    
    // 1. Close any previous instance
    mciSendStringA("close bgm", NULL, 0, NULL);

    // 2. Find the absolute path to the sound file
    char pathBuffer[MAX_PATH];
    const char* relPath = "assets/sounds/background.wav";
    
    // Check if file exists at relative path
    if (GetFileAttributesA(relPath) == INVALID_FILE_ATTRIBUTES) {
        std::cout << "[ERROR] background.wav NOT FOUND at: " << relPath << std::endl;
        // Try parent directory (common in VS Debug builds)
        relPath = "../assets/sounds/background.wav";
        if (GetFileAttributesA(relPath) == INVALID_FILE_ATTRIBUTES) {
             std::cout << "[ERROR] background.wav NOT FOUND at: " << relPath << std::endl;
        } else {
             std::cout << "[INFO] Found background.wav at: " << relPath << std::endl;
        }
    } else {
        std::cout << "[INFO] Found background.wav at: " << relPath << std::endl;
    }

    // Get absolute path to be safe
    if (GetFullPathNameA(relPath, MAX_PATH, pathBuffer, NULL) == 0) {
        std::cout << "[ERROR] Failed to resolve full path." << std::endl;
    } else {
        std::cout << "[INFO] Absolute Path: " << pathBuffer << std::endl;
    }

    // 3. Open the file
    std::string openCmd = "open \"" + std::string(pathBuffer) + "\" type waveaudio alias bgm";
    MCIERROR err = mciSendStringA(openCmd.c_str(), NULL, 0, NULL);
    
    if (err) {
        char errBuf[128];
        mciGetErrorStringA(err, errBuf, 128);
        std::cout << "[MCI ERROR] Open Failed: " << err << " - " << errBuf << std::endl;
    } else {
        // 4. Play the file
        // We play without 'repeat' because some drivers fail with it.
        // The loop is handled manually in Game::update()
        err = mciSendStringA("play bgm from 0", NULL, 0, NULL);
        if (err) {
            char errBuf[128];
            mciGetErrorStringA(err, errBuf, 128);
            std::cout << "[MCI ERROR] Play Failed: " << errBuf << std::endl;
        } else {
            std::cout << "[MCI INFO] Background music started." << std::endl;
        }
    }
}

void Game::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity(); // Reset the modelview matrix

    // Handle Transition Screen
    if (isTransitioning) {
        // Calculate fade alpha (fade out then fade in)
        float fadeAlpha;
        if (transitionTime < transitionDuration / 2.0f) {
            // First half: fade to black
            fadeAlpha = (transitionTime / (transitionDuration / 2.0f));
        } else {
            // Second half: fade from black
            fadeAlpha = 1.0f - ((transitionTime - transitionDuration / 2.0f) / (transitionDuration / 2.0f));
        }

        // Draw black overlay
        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(0, width, 0, height);
        
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.0f, fadeAlpha);
        glBegin(GL_QUADS);
            glVertex2f(0, 0);
            glVertex2f(width, 0);
            glVertex2f(width, height);
            glVertex2f(0, height);
        glEnd();
        glDisable(GL_BLEND);

        // Draw "Loading..." text in the middle of transition
        if (transitionTime > transitionDuration * 0.4f && transitionTime < transitionDuration * 0.6f) {
            glColor3f(1.0f, 1.0f, 1.0f);
            glRasterPos2i(width / 2 - 50, height / 2);
            std::string loadingText = "Loading Level 2...";
            for (char c : loadingText) {
                glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
            }
        }
        
        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        
        glEnable(GL_LIGHTING);
        glEnable(GL_DEPTH_TEST);
        
        glutSwapBuffers();
        return;
    }

    if (gameOver && timeLeft > 0) {
        // Winning Camera View: Show player on top of toybox
        // Toybox is at (0, 0, -40). Player is on top.
        // Position camera exactly above looking straight down, but higher up to see everything
        gluLookAt(0.0, 20.0, -40.0,  // Eye position (Higher up for better view)
                  0.0, 0.0, -40.0,   // Look at point (Center of the box)
                  0.0, 0.0, -1.0);   // Up vector (Top of screen is -Z)
    } else {
        camera.update(player.position, player.rotation);
        camera.look();
    }

    // Update Light Position (Static)
    // Fixed light position for consistent illumination
    GLfloat light_position[] = { 10.0f, 10.0f, 10.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    // Static White Light
    GLfloat diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // White light
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    // Draw Level
    if (currentLevel) {
        currentLevel->renderGround();
        currentLevel->renderWalls();
        currentLevel->renderCeiling();
        currentLevel->draw();
    }

    // Draw Player
    // Always draw player when game is over (win state) so it's visible in top view
    // Otherwise only draw in third person mode
    if (camera.mode == THIRD_PERSON || (gameOver && timeLeft > 0)) {
        player.draw();
    }

    // Draw Score (HUD)
    renderScore();
    renderCollectibles();
    renderTimer();

    if (gameOver) {
        // Render Game Over Text
        // ... (Simplified: just print to console or freeze)
    }

    glutSwapBuffers();
}

void Game::update() {
    // Handle Transition
    if (isTransitioning) {
        transitionTime += 0.016f; // Approx 60 FPS
        
        // At halfway point, actually switch the level
        if (transitionTime >= transitionDuration / 2.0f && currentLevel && level1Complete && !dynamic_cast<Level2*>(currentLevel)) {
            delete currentLevel;
            currentLevel = new Level2();
            currentLevel->load();
            player.position = Vector3(0, 0, 20);
            player.rotation = 180.0f;
            player.pitch = 0.0f;
            // timeLeft continues from Level 1 - no reset
            hasKey = false;
            player.hasKey = false;
            hasTrampoline = false; // Reset to search for trampoline in new level
        }
        
        // End transition
        if (transitionTime >= transitionDuration) {
            isTransitioning = false;
            transitionTime = 0.0f;
        }
        
        glutPostRedisplay();
        return;
    }

    if (gameOver) {
        // Update losing animation if active
        if (isLosingAnimation) {
            animationTime += 0.016f;
            float duration = 1.5f; // 1.5 seconds to collapse
            float t = animationTime / duration;
            if (t > 1.0f) t = 1.0f;

            // Smooth easing function
            float easeT = t * t * (3.0f - 2.0f * t);

            // Tilt the robot forward (collapsing)
            player.pitch = easeT * 90.0f; // Tilt forward 90 degrees
            
            // Keep player on the ground - stay at current Y position (no sinking)
            // player.position.y remains unchanged - robot collapses on ground
            
            // Slight stumble rotation
            player.rotation = animationStartRot + sin(t * 3.14159f) * 15.0f;
        }
        
        glutPostRedisplay(); // Keep rendering for the game over screen
        return;
    }

    // Winning Animation Logic
    if (isWinningAnimation) {
        animationTime += 0.016f; // Approx 60 FPS
        float duration = 2.0f;
        float t = animationTime / duration;
        
        if (t >= 1.0f) {
            t = 1.0f;
            switchLevel();
            return;
        }
        
        // Target position (Top of toybox)
        // Raised Y to 3.5f to ensure player is clearly above all toys
        Vector3 targetPos = Vector3(0, 3.5f, -40.0f);
        
        // Lerp Position
        player.position.x = animationStartPos.x + (targetPos.x - animationStartPos.x) * t;
        player.position.z = animationStartPos.z + (targetPos.z - animationStartPos.z) * t;
        
        // Parabolic Jump for Y
        float jumpHeight = 5.0f;
        float linearY = animationStartPos.y + (targetPos.y - animationStartPos.y) * t;
        player.position.y = linearY + jumpHeight * sin(t * 3.14159f);
        
        // Rotate to lay on back (Pitch from 0 to -90)
        player.pitch = -90.0f * t;
        
        // Rotate Y to face the camera or align with box? 
        // Let's keep Y rotation or lerp it to 0 (facing forward)
        // player.rotation = animationStartRot + (0 - animationStartRot) * t;
        
        glutPostRedisplay();
        return; // Skip rest of update
    }

    // Manual Loop for Background Music
    // Since 'repeat' command failed, we check status and restart if stopped
    char status[128];
    mciSendStringA("status bgm mode", status, 128, NULL);
    if (strcmp(status, "stopped") == 0) {
        mciSendStringA("play bgm from 0", NULL, 0, NULL);
    }

    // Game loop logic
    if (currentLevel) {
        currentLevel->update();
        
        // Find trampoline position in Level 2
        if (!hasTrampoline) {
            for (auto& obj : currentLevel->objects) {
                if (obj.modelKey == "trampoline" && obj.isActive) {
                    trampolinePosition = obj.position;
                    hasTrampoline = true;
                    break;
                }
            }
        }
    }
    
    // Update player animations
    player.update(0.016f);

    // Update Timer
    timeLeft -= 0.016f; // Approx 60 FPS
    if (timeLeft <= 0) {
        if (!gameOver) {
            // Play Lose Sound once
            PlaySound(TEXT("assets/sounds/lose.wav"), NULL, SND_FILENAME | SND_ASYNC);
            // Stop Background Music
            mciSendString(TEXT("stop bgm"), NULL, 0, NULL);
            // Start losing animation
            isLosingAnimation = true;
            animationTime = 0.0f;
            animationStartPos = player.position;
            animationStartRot = player.rotation;
        }
        timeLeft = 0;
        gameOver = true;
        std::cout << "TIME UP! GAME OVER" << std::endl;
    }

    checkCollisions();

    glutPostRedisplay();
}

// (what happens when I'm here?)
void Game::checkCollisions() {
    if (!currentLevel) return;

    for (auto& obj : currentLevel->objects) {
        if (!obj.isActive) continue;

        bool isColliding = false;

        if (obj.collisionType == COLLISION_CIRCLE) {
            // Circle to Circle collision check
            float dx = player.position.x - obj.position.x;
            float dz = player.position.z - obj.position.z;
            float dist = sqrt(dx*dx + dz*dz);
            if (dist < (1.0f + obj.radius)) { // Player radius approx 1.0
                isColliding = true;
            }
        }
        else if (obj.collisionType == COLLISION_BOX) {
            // Circle to Box collision check
            float closestX = player.position.x;
            if (closestX < obj.position.x - obj.boxSize.x) closestX = obj.position.x - obj.boxSize.x;
            if (closestX > obj.position.x + obj.boxSize.x) closestX = obj.position.x + obj.boxSize.x;

            float closestZ = player.position.z;
            if (closestZ < obj.position.z - obj.boxSize.z) closestZ = obj.position.z - obj.boxSize.z;
            if (closestZ > obj.position.z + obj.boxSize.z) closestZ = obj.position.z + obj.boxSize.z;

            float dx = player.position.x - closestX;
            float dz = player.position.z - closestZ;
            float distSquared = dx * dx + dz * dz;

            if (distSquared < (1.0f * 1.0f)) { // Player radius squared
                isColliding = true;
            }
        }

        if (isColliding) {
            // Special Logic for Key
            if (obj.modelKey == "key") {
                obj.isActive = false;
                hasKey = true;
                player.hasKey = true; // Update player visual state
                if (currentLevel) currentLevel->isDoorOpen = true; // Notify level
                std::cout << "Key Collected! Go to the door!" << std::endl;
                PlaySound(TEXT("assets/sounds/collect.wav"), NULL, SND_FILENAME | SND_ASYNC);
                continue;
            } else if (obj.modelKey == "door" && hasKey) {
                // Special Logic for Door - THIS IS THE TRIGGER
                std::cout << "Door Unlocked! Switching level..." << std::endl;
                switchLevel();
                return; // Exit immediately after switching
            } else if (obj.isCollectible) {
                // Collect
                obj.isActive = false;
                score += 10;
                std::cout << "Collected! Score: " << score << std::endl;
                PlaySound(TEXT("assets/sounds/collect.wav"), NULL, SND_FILENAME | SND_ASYNC);
            } else if (obj.isTarget) {
                // Win Level / Switch Level (Legacy target logic, kept for Level 2)
                if (!isWinningAnimation) {
                    isWinningAnimation = true;
                    animationTime = 0.0f;
                    animationStartPos = player.position;
                    animationStartRot = player.rotation;
                    std::cout << "Target Reached! Starting Animation..." << std::endl;
                    PlaySound(TEXT("assets/sounds/wee.wav"), NULL, SND_FILENAME | SND_ASYNC);

                }
            }
        }
    }
}
        
// (can I move here?) 
bool Game::checkCollisionAtPosition(const Vector3& pos, std::string* collidedObjectKey) {
    if (!currentLevel) return false;
    
    const float playerRadius = 1.0f; // Player's collision radius
    
    for (auto& obj : currentLevel->objects) {
        if (!obj.isActive) continue;
        
        // Skip collectibles, targets, and the door (door is a trigger, not a blocker) because I can collide with them
        if (obj.isCollectible || obj.isTarget || (obj.modelKey == "door" && player.hasKey)) {
            continue;
        }
        
        if (obj.collisionType == COLLISION_CIRCLE) {
            if (obj.radius <= 0.0f) continue; // Skip decorative objects
            
            // Circle to Circle collision
            float dx = pos.x - obj.position.x;
            float dz = pos.z - obj.position.z;
            float dist = sqrt(dx*dx + dz*dz);
            
            if (dist < (playerRadius + obj.radius)) {
                // Set the collided object key if parameter provided
                if (collidedObjectKey) {
                    *collidedObjectKey = obj.modelKey;
                }
                return true; // Collision detected
            }
        } 
        else if (obj.collisionType == COLLISION_BOX) {
            // Circle to Axis-Aligned Bounding Box (AABB) collision
            // Find the closest point on the box to the circle center
            
            float closestX = pos.x;
            float closestZ = pos.z;
            
            // Clamp the circle center to the box bounds
            float boxMinX = obj.position.x - obj.boxSize.x;
            float boxMaxX = obj.position.x + obj.boxSize.x;
            float boxMinZ = obj.position.z - obj.boxSize.z;
            float boxMaxZ = obj.position.z + obj.boxSize.z;
            
            if (closestX < boxMinX) closestX = boxMinX;
            if (closestX > boxMaxX) closestX = boxMaxX;
            if (closestZ < boxMinZ) closestZ = boxMinZ;
            if (closestZ > boxMaxZ) closestZ = boxMaxZ;
            
            // Calculate distance from circle center to closest point
            float dx = pos.x - closestX;
            float dz = pos.z - closestZ;
            float distSquared = dx*dx + dz*dz;
            
            // Check if distance is less than player radius
            if (distSquared < (playerRadius * playerRadius)) {
                // Set the collided object key if parameter provided
                if (collidedObjectKey) {
                    *collidedObjectKey = obj.modelKey;
                }
                return true; // Collision detected
            }
        }
    }
    
    // Wall collision - walls are at -50 and 50 for both X and Z
    // Player stops when their center reaches wallLimit (50 - playerRadius)
    const float wallLimit = 50.0f - playerRadius;
    
    // Exception for door area: allow player to pass through back wall near door
    // Door is at (0, 0, -54), so allow movement beyond back wall if X is near 0
    bool inDoorArea = (pos.x > -5.0f && pos.x < 5.0f && pos.z < -wallLimit && pos.z > -55.0f);
    
    if (!inDoorArea) {
        if (pos.x < -wallLimit || pos.x > wallLimit || pos.z < -wallLimit || pos.z > wallLimit) {
            return true; // Wall collision
        }
    }
    
    return false; // No collision
}

void Game::switchLevel() {
    if (!level1Complete) {
        // Level Up Sound
        PlaySound(TEXT("assets/sounds/levelup.wav"), NULL, SND_FILENAME | SND_ASYNC);
        
        level1Complete = true;
        
        // Start transition instead of immediate switch
        isTransitioning = true;
        transitionTime = 0.0f;
    } else {
        std::cout << "Game Over! You Win!" << std::endl;             
        // Game Win Sound
        PlaySound(TEXT("assets/sounds/win.wav"), NULL, SND_FILENAME | SND_ASYNC);
        // Stop Background Music
        mciSendString(TEXT("stop bgm"), NULL, 0, NULL);
        
        gameOver = true;
        // exit(0); // Don't exit immediately, let them see the score
    }
}

void Game::renderScore() {
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);
    
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    // Draw score icon (trophy icon to represent score/achievement)
    float iconX = 10.0f;
    float iconY = height - 20.0f;
    float iconSize = 12.0f;
    
    // Draw icon background circle (matching collectibles style)
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(iconX + iconSize, iconY);
    for (int i = 0; i <= 12; i++) {
        float angle = i * 2.0f * 3.14159f / 12.0f;
        glVertex2f(iconX + iconSize + cos(angle) * iconSize, iconY + sin(angle) * iconSize);
    }
    glEnd();
    
    // Draw trophy icon
    glColor3f(1.0f, 0.85f, 0.0f); // Gold color for trophy
    
    // Trophy cup (trapezoid shape)
    glBegin(GL_QUADS);
    glVertex2f(iconX + iconSize - 5, iconY + 3);
    glVertex2f(iconX + iconSize + 5, iconY + 3);
    glVertex2f(iconX + iconSize + 7, iconY + 9);
    glVertex2f(iconX + iconSize - 7, iconY + 9);
    glEnd();
    
    // Trophy handles (left)
    glLineWidth(2.5f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(iconX + iconSize - 7, iconY + 7);
    glVertex2f(iconX + iconSize - 9, iconY + 6);
    glVertex2f(iconX + iconSize - 9, iconY + 4);
    glVertex2f(iconX + iconSize - 7, iconY + 3);
    glEnd();
    
    // Trophy handles (right)
    glBegin(GL_LINE_STRIP);
    glVertex2f(iconX + iconSize + 7, iconY + 7);
    glVertex2f(iconX + iconSize + 9, iconY + 6);
    glVertex2f(iconX + iconSize + 9, iconY + 4);
    glVertex2f(iconX + iconSize + 7, iconY + 3);
    glEnd();
    
    // Trophy stem
    glBegin(GL_QUADS);
    glVertex2f(iconX + iconSize - 2, iconY - 2);
    glVertex2f(iconX + iconSize + 2, iconY - 2);
    glVertex2f(iconX + iconSize + 2, iconY + 3);
    glVertex2f(iconX + iconSize - 2, iconY + 3);
    glEnd();
    
    // Trophy base
    glBegin(GL_QUADS);
    glVertex2f(iconX + iconSize - 5, iconY - 5);
    glVertex2f(iconX + iconSize + 5, iconY - 5);
    glVertex2f(iconX + iconSize + 4, iconY - 2);
    glVertex2f(iconX + iconSize - 4, iconY - 2);
    glEnd();
    
    // Draw score text
    glColor3f(1.0f, 0.9f, 0.2f); // Gold/yellow to match trophy
    glRasterPos2i(35, (int)(iconY - 5));
    
    std::string scoreStr = "Score: " + std::to_string(score);
    for (char c : scoreStr) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void Game::renderTimer() {
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    if (timeLeft < 10.0f) glColor3f(1.0f, 0.0f, 0.0f); // Red if low time
    else glColor3f(0.0f, 0.0f, 0.0f); // Black for visibility on white walls

    glRasterPos2i(width - 100, height - 20);

    std::string timeStr = "Time: " + std::to_string((int)timeLeft);
    for (char c : timeStr) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    
    if (gameOver) {
        glRasterPos2i(width / 2 - 50, height / 2);
        std::string msg = (timeLeft > 0) ? "YOU WIN!" : "GAME OVER";
        for (char c : msg) {
            glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, c);
        }
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_LIGHTING);
}

void Game::renderCollectibles() {
    if (!currentLevel) return;
    
    int collected = getCollectedCount();
    int total = getTotalCollectibles();
    
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    // Draw collectible icon (simple shape based on level)
    float iconX = 10.0f;
    float iconY = height - 50.0f;
    float iconSize = 12.0f;
    
    // Draw icon background circle
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(iconX + iconSize, iconY);
    for (int i = 0; i <= 12; i++) {
        float angle = i * 2.0f * 3.14159f / 12.0f;
        glVertex2f(iconX + iconSize + cos(angle) * iconSize, iconY + sin(angle) * iconSize);
    }
    glEnd();
    
    // Determine collectible type based on current level
    bool isLevel1 = !level1Complete;
    
    if (isLevel1) {
        // Battery icon - Yellow/Green cylinder shape
        glColor3f(0.2f, 0.8f, 0.2f); // Green battery
        glBegin(GL_QUADS);
        // Battery body
        glVertex2f(iconX + 5, iconY - 8);
        glVertex2f(iconX + 19, iconY - 8);
        glVertex2f(iconX + 19, iconY + 8);
        glVertex2f(iconX + 5, iconY + 8);
        glEnd();
        // Battery top
        glColor3f(0.9f, 0.9f, 0.0f); // Yellow top
        glBegin(GL_QUADS);
        glVertex2f(iconX + 8, iconY + 8);
        glVertex2f(iconX + 16, iconY + 8);
        glVertex2f(iconX + 16, iconY + 12);
        glVertex2f(iconX + 8, iconY + 12);
        glEnd();
    } else {
        // Gear icon - Orange/Gold gear shape
        glColor3f(1.0f, 0.7f, 0.0f); // Gold gear
        // Draw gear teeth
        for (int i = 0; i < 8; i++) {
            float angle = i * 2.0f * 3.14159f / 8.0f;
            float x1 = iconX + iconSize + cos(angle) * 6.0f;
            float y1 = iconY + sin(angle) * 6.0f;
            float x2 = iconX + iconSize + cos(angle) * 11.0f;
            float y2 = iconY + sin(angle) * 11.0f;
            glBegin(GL_LINES);
            glVertex2f(x1, y1);
            glVertex2f(x2, y2);
            glEnd();
        }
        // Center circle
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(iconX + iconSize, iconY);
        for (int i = 0; i <= 12; i++) {
            float angle = i * 2.0f * 3.14159f / 12.0f;
            glVertex2f(iconX + iconSize + cos(angle) * 6.0f, iconY + sin(angle) * 6.0f);
        }
        glEnd();
    }
    
    // Draw collectible count text
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow text
    glRasterPos2i(35, (int)(iconY - 5));
    
    std::string collectStr = std::to_string(collected) + "/" + std::to_string(total);
    for (char c : collectStr) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

int Game::getCollectedCount() {
    if (!currentLevel) return 0;
    
    int collected = 0;
    for (const auto& obj : currentLevel->objects) {
        // Count inactive collectibles (they were collected)
        if (obj.isCollectible && !obj.isActive && obj.modelKey != "key") {
            collected++;
        }
    }
    return collected;
}

int Game::getTotalCollectibles() {
    if (!currentLevel) return 0;
    
    int total = 0;
    for (const auto& obj : currentLevel->objects) {
        // Count all collectibles except key
        if (obj.isCollectible && obj.modelKey != "key") {
            total++;
        }
    }
    return total;
}

void Game::handleInput(unsigned char key, int x, int y) {
    if (isWinningAnimation || isTransitioning) return;

    switch (key) {
    case 'w': player.moveWithCollisionCheck(0.5f, 0, this); break;
    case 's': player.moveWithCollisionCheck(-0.5f, 0, this); break;
    case 'a': player.moveWithCollisionCheck(0, 5.0f, this); break;
    case 'd': player.moveWithCollisionCheck(0, -5.0f, this); break;
    case ' ': // Space bar
        if (hasTrampoline) {
            if (!player.isJumpingOnTrampoline && player.isNearTrampoline(trampolinePosition)) {
                // Jump onto trampoline
                player.startTrampolineJump(trampolinePosition);
            } else if (player.isJumpingOnTrampoline) {
                // Jump off trampoline
                player.exitTrampoline();
            }
        }
        break;
    case '1': camera.setMode(FIRST_PERSON); break;
    case '3': camera.setMode(THIRD_PERSON); break;
    }
}

void Game::handleMouseMove(int x, int y) {
    if (isWinningAnimation) return;

    if (firstMouse) {
        lastMouseX = x;
        lastMouseY = y;
        firstMouse = false;
        return;
    }

    int dx = x - lastMouseX;
    int dy = y - lastMouseY;

    lastMouseX = x;
    lastMouseY = y;
    
    float sensitivity = 0.2f;
    
    // Update Player Rotation (Yaw)
    player.rotation -= dx * sensitivity; 
    
    // Update Camera Pitch
    camera.pitch -= dy * sensitivity;
    
    // Clamp pitch
    if (camera.pitch > 89.0f) camera.pitch = 89.0f;
    if (camera.pitch < -89.0f) camera.pitch = -89.0f;
}

void Game::handleSpecialInput(int key, int x, int y) {
    // Handle arrow keys if needed
}

void Game::reshape(int w, int h) {
    width = w;
    height = h;
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 0.1, 1000.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
