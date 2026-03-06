#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <iostream>

float pacX = -0.8f;  // Pacman x position
float pacY = 0.0f;   // Pacman y position
float jumpY = 0.0f;
bool isJumping = false;
float jumpSpeed = 0.02f;

struct Obstacle {
    float x, y;
    float size;
};

std::vector<Obstacle> obstacles;
int score = 0;

void spawnObstacle() {
    Obstacle ob;
    ob.x = 1.0f;
    ob.y = 0.0f;
    ob.size = 0.1f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.1f));
    obstacles.push_back(ob);
}

void drawPacman() {
    glColor3f(1.0f, 1.0f, 0.0f); // Yellow
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(pacX, pacY + jumpY);
    for(int i = 0; i <= 360; i++) {
        float angle = i * 3.1415926f / 180.0f;
        glVertex2f(pacX + 0.05f * cosf(angle), pacY + jumpY + 0.05f * sinf(angle));
    }
    glEnd();
}

void drawObstacle(Obstacle ob) {
    glColor3f(1.0f, 0.0f, 0.0f); // Red obstacles
    glBegin(GL_QUADS);
    glVertex2f(ob.x, ob.y);
    glVertex2f(ob.x + ob.size, ob.y);
    glVertex2f(ob.x + ob.size, ob.y + ob.size);
    glVertex2f(ob.x, ob.y + ob.size);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawPacman();

    for(int i = 0; i < obstacles.size(); i++)
        drawObstacle(obstacles[i]);

    glFlush();
}

void update(int value) {
    // Move obstacles to the left
    for(int i = 0; i < obstacles.size(); i++)
        obstacles[i].x -= 0.02f;

    // Remove obstacles out of screen
    for(int i = obstacles.size() - 1; i >= 0; i--) {
        if(obstacles[i].x < -1.0f)
            obstacles.erase(obstacles.begin() + i);
    }

    // Randomly spawn obstacles
    if(rand() % 50 == 0)
        spawnObstacle();

    // Jump physics
    if(isJumping) {
        jumpY += jumpSpeed;
        if(jumpY >= 0.3f)
            jumpSpeed = -jumpSpeed;
        else if(jumpY <= 0.0f) {
            jumpY = 0.0f;
            jumpSpeed = 0.02f;
            isJumping = false;
        }
    }

    // Collision detection
    for(int i = 0; i < obstacles.size(); i++) {
        Obstacle ob = obstacles[i];
        if(pacX + 0.05f > ob.x && pacX - 0.05f < ob.x + ob.size &&
           pacY + jumpY + 0.05f > ob.y && pacY + jumpY - 0.05f < ob.y + ob.size) {
            std::cout << "Game Over! Score: " << score << std::endl;
            exit(0);
        }
    }

    score++;
    glutPostRedisplay();
    glutTimerFunc(30, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if(key == ' ' && !isJumping) // Space to jump
        isJumping = true;
}

void init() {
    glClearColor(0,0,0,1);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1,1,0,1);
    srand(time(0));
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800,400);
    glutCreateWindow("Chrome-Dino Style Pac-Man");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(30, update, 0);

    glutMainLoop();
    return 0;
}
