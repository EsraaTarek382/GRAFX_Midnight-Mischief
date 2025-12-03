// Main Entry Point
#include "include/Game.h"
#include "include/glut.h"

Game game;

void Display() {
    game.render();
}

void Keyboard(unsigned char key, int x, int y) {
    game.handleInput(key, x, y);
    glutPostRedisplay();
}

void Special(int key, int x, int y) {
    game.handleSpecialInput(key, x, y);
    glutPostRedisplay();
}

void MouseMotion(int x, int y) {
    game.handleMouseMove(x, y);
}

void Reshape(int w, int h) {
    game.reshape(w, h);
}

void Idle() {
    game.update();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutInitWindowPosition(100, 150);
    glutCreateWindow("Midnight Mischief");

    game.init();

    glutDisplayFunc(Display);
    glutKeyboardFunc(Keyboard);
    glutSpecialFunc(Special);
    glutPassiveMotionFunc(MouseMotion);
    glutReshapeFunc(Reshape);
    glutIdleFunc(Idle);

    glutMainLoop();
    return 0;
}
