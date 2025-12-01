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
    currentLevel = new Level2(); // Start with Level 2
    lightAngle = 0.0f;
    level1Complete = true; // Mark level 1 as complete since we're starting on level 2
    timeLeft = 100000.0f; // 60 seconds for level 1
    gameOver = false;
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
    
    // Manually load and assign texture to ensure it appears
    robotTex.Load("assets/textures/robot_tex.bmp");
    
    // Apply texture to all objects in the player model
    for (int i = 0; i < player.model.numObjects; i++) {
        player.setMaterialTexture(i, robotTex);
    }

    if (currentLevel) {
        currentLevel->load();
    }

    // Init camera
    camera.setMode(THIRD_PERSON);
}

void Game::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity(); // Reset the modelview matrix
    camera.update(player.position, player.rotation);
    camera.look();

    // Update Light Position (Lava Lamp Animation)
    // Light rotates around the center
    float lightX = 10.0f * sin(lightAngle);
    float lightZ = 10.0f * cos(lightAngle);
    GLfloat light_position[] = { lightX, 10.0f, lightZ, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    // Change Light Color Intensity (Lava Lamp Effect)
    float intensity = (sin(lightAngle) + 1.0f) / 2.0f; // 0.0 to 1.0
    GLfloat diffuse[] = { intensity, 0.5f, 1.0f - intensity, 1.0f }; // Shift between Red and Blue
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    // Draw Level
    if (currentLevel) {
        currentLevel->renderGround();
        currentLevel->renderWalls();
        currentLevel->draw();
    }

    // Draw Player
    player.draw();

    // Draw Score (HUD)
    renderScore();
    renderTimer();

    if (gameOver) {
        // Render Game Over Text
        // ... (Simplified: just print to console or freeze)
    }

    glutSwapBuffers();
}

void Game::update() {
    if (gameOver) return;

    // Game loop logic
    if (currentLevel) {
        currentLevel->update();
    }
    
    // Animate Light
    lightAngle += 0.01f;
    if (lightAngle > 360) lightAngle -= 360;

    // Update Timer
    timeLeft -= 0.016f; // Approx 60 FPS
    if (timeLeft <= 0) {
        timeLeft = 0;
        gameOver = true;
        std::cout << "TIME UP! GAME OVER" << std::endl;
    }

    checkCollisions();

    glutPostRedisplay();
}

void Game::checkCollisions() {
    if (!currentLevel) return;

    Vector3 nextPos = player.position; // Simplified: check current pos
    
    for (auto& obj : currentLevel->objects) {
        if (!obj.isActive) continue;

        // Simple distance check (Circle collision)
        float dx = player.position.x - obj.position.x;
        float dz = player.position.z - obj.position.z;
        float dist = sqrt(dx*dx + dz*dz);

        if (dist < (1.0f + obj.radius)) { // Player radius approx 1.0
            if (obj.isCollectible) {
                // Collect
                obj.isActive = false;
                score += 10;
                std::cout << "Collected! Score: " << score << std::endl;
                PlaySound(TEXT("assets/sounds/collect.wav"), NULL, SND_FILENAME | SND_ASYNC);
            } else if (obj.isTarget) {
                // Win Level
                std::cout << "Target Reached!" << std::endl;
                PlaySound(TEXT("assets/sounds/win.wav"), NULL, SND_FILENAME | SND_ASYNC);
                switchLevel();
            } else {
                // Obstacle Collision - Push back
                // Simple response: move player back
                float overlap = (1.0f + obj.radius) - dist;
                float angle = atan2(dz, dx);
                player.position.x += cos(angle) * overlap;
                player.position.z += sin(angle) * overlap;
                
                // Play bump sound (limit frequency if needed, but for now simple is fine)
                PlaySound(TEXT("assets/sounds/bump.wav"), NULL, SND_FILENAME | SND_ASYNC);
            }
        }
    }
}

void Game::switchLevel() {
    if (!level1Complete) {
        level1Complete = true;
        delete currentLevel;
        currentLevel = new Level2();
        currentLevel->load();
        player.position = Vector3(0, 0, 0); // Reset player
        timeLeft = 100000.0f; // 60 seconds for level 1
    } else {
        std::cout << "Game Over! You Win!" << std::endl;
        gameOver = true;
        // exit(0); // Don't exit immediately, let them see the score
    }
}

void Game::renderScore() {
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2i(10, height - 20);
    
    std::string scoreStr = "Score: " + std::to_string(score);
    for (char c : scoreStr) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    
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
    else glColor3f(1.0f, 1.0f, 1.0f);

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

void Game::handleInput(unsigned char key, int x, int y) {
    switch (key) {
    case 'w': player.move(0.5f, 0); break;
    case 's': player.move(-0.5f, 0); break;
    case 'a': player.move(0, 5.0f); break;
    case 'd': player.move(0, -5.0f); break;
    case '1': camera.setMode(FIRST_PERSON); break;
    case '3': camera.setMode(THIRD_PERSON); break;
    case 27: exit(0); break;
    }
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
