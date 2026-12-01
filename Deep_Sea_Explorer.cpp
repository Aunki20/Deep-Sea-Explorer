
#ifndef __APPLE__
#include <GL/glut.h>
#else
#include <GLUT/glut.h>
#endif

#include <stdlib.h>
#include <math.h>
#include <ctime>
#include <string>
#include <sstream>

using namespace std;

float dx = 100, dy = 300;

float fx[3] = {300, 500, 700};
float fy[3] = {200, 400, 150};

float px[8], py[8];
float bx[8], by[8];

bool collected[8] = {false};

int score = 0;
int lives = 3;
int hitTimer = 0;
int messageTimer = 0;

float oxygen = 100;

bool gameOver = false;
bool gameWin = false;

string message = "";

// Draw Circle
void circle(float x, float y, float r)
{
    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x, y);

    for (int i = 0; i <= 100; i++)
    {
        float angle = 2 * 3.1416 * i / 100;

        glVertex2f(
            x + cos(angle) * r,
            y + sin(angle) * r
        );
    }

    glEnd();
}

// Display Text
void text(float x, float y, string str)
{
    glRasterPos2f(x, y);

    for (int i = 0; i < str.length(); i++)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, str[i]);
    }
}

// Background
void background()
{
    glBegin(GL_QUADS);

    glColor3f(0.0, 0.2, 0.4);
    glVertex2f(0, 0);
    glVertex2f(900, 0);

    glColor3f(0.0, 0.5, 0.8);
    glVertex2f(900, 600);
    glVertex2f(0, 600);

    glEnd();

    // Sea Floor
    glColor3f(0.8, 0.7, 0.3);

    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(900, 0);
    glVertex2f(900, 50);
    glVertex2f(0, 50);
    glEnd();
}

// Diver
void diver()
{
    // Body
    glColor3f(1.0, 0.7, 0.2);
    circle(dx, dy, 22);

    // Face
    glColor3f(1, 1, 1);
    circle(dx + 10, dy + 7, 8);

    // Eye
    glColor3f(0, 0, 0);
    circle(dx + 13, dy + 8, 3);

    // Oxygen Tank
    glColor3f(0.7, 0.7, 0.7);

    glBegin(GL_QUADS);
    glVertex2f(dx - 25, dy - 12);
    glVertex2f(dx - 17, dy - 12);
    glVertex2f(dx - 17, dy + 15);
    glVertex2f(dx - 25, dy + 15);
    glEnd();
}

// Fish: Head right, tail left
void fish(float x, float y)
{
    // Body
    glColor3f(1.0, 0.3, 0.2);
    circle(x, y, 18);

    // Tail on left
    glColor3f(1.0, 0.6, 0.1);

    glBegin(GL_TRIANGLES);
    glVertex2f(x - 15, y);
    glVertex2f(x - 35, y + 12);
    glVertex2f(x - 35, y - 12);
    glEnd();

    // Eye on right
    glColor3f(1, 1, 1);
    circle(x + 7, y + 5, 5);

    glColor3f(0, 0, 0);
    circle(x + 8, y + 5, 2);
}

// Pearl
void pearl(float x, float y)
{
    glColor3f(1, 1, 0.8);
    circle(x, y, 10);

    glColor3f(1, 1, 1);
    circle(x - 3, y + 4, 3);
}

// Rock
void rock(float x, float y)
{
    glColor3f(0.35, 0.35, 0.35);
    circle(x, y, 30);
}

// Information
void information()
{
    glColor3f(1, 1, 1);

    stringstream ss;

    ss << "Score: " << score;
    text(20, 570, ss.str());

    ss.str("");
    ss.clear();

    ss << "Lives: " << lives;
    text(180, 570, ss.str());

    ss.str("");
    ss.clear();

    ss << "Oxygen: " << (int)oxygen << "%";
    text(320, 570, ss.str());

    text(600, 570, "Collect 8 Pearls!");

    if (messageTimer > 0)
    {
        text(330, 520, message);
    }
}

// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    background();

    // Draw Rocks
    rock(250, 70);
    rock(600, 75);
    rock(800, 65);

    // Draw Pearls
    for (int i = 0; i < 8; i++)
    {
        if (!collected[i])
        {
            pearl(px[i], py[i]);
        }
    }

    // Draw Fish
    for (int i = 0; i < 3; i++)
    {
        fish(fx[i], fy[i]);
    }

    // Draw Bubbles
    glColor3f(0.7, 0.9, 1.0);

    for (int i = 0; i < 8; i++)
    {
        circle(bx[i], by[i], 5);
    }

    diver();

    information();

    if (gameOver)
    {
        glColor3f(1, 0.2, 0.2);
        text(370, 320, "GAME OVER!");

        glColor3f(1, 1, 1);
        text(300, 280, "Press R to Restart");
    }

    if (gameWin)
    {
        glColor3f(0.2, 1, 0.3);
        text(370, 320, "YOU WIN!");

        glColor3f(1, 1, 1);
        text(300, 280, "Press R to Restart");
    }

    glutSwapBuffers();
}

// Reset Game
void resetGame()
{
    dx = 100;
    dy = 300;

    score = 0;
    lives = 3;
    oxygen = 100;

    gameOver = false;
    gameWin = false;

    hitTimer = 0;
    messageTimer = 0;
    message = "";

    for (int i = 0; i < 8; i++)
    {
        collected[i] = false;

        px[i] = 100 + rand() % 700;
       py[i] = 100 + rand() % 400;

        bx[i] = 100 + i * 100;
        by[i] = rand() % 500;
    }

    fx[0] = 300;
    fx[1] = 500;
    fx[2] = 700;
}

// Hit Reaction
void hit()
{
    if (hitTimer == 0)
    {
        lives--;

        dx = 100;
        dy = 300;

        hitTimer = 100;

        message = "Ouch! Fish Hit!";
        messageTimer = 80;

        if (lives <= 0)
        {
            gameOver = true;
        }
    }
}

// Update Game
void update(int value)
{
    if (!gameOver && !gameWin)
    {
        // Fish move RIGHT
        for (int i = 0; i < 3; i++)
        {
            fx[i] += 2;

            if (fx[i] > 850)
            {
                fx[i] = -40;
            }
        }

        // Bubbles move UP
        for (int i = 0; i < 8; i++)
        {
            by[i] += 2;

            if (by[i] > 600)
            {
                by[i] = 50;
                bx[i] = rand() % 900;
            }
        }

        // Oxygen decreases
        oxygen -= 0.03;

        if (oxygen <= 0)
        {
            oxygen = 0;
            gameOver = true;
        }

        // Collision with Fish
        if (hitTimer == 0)
        {
            for (int i = 0; i < 3; i++)
            {
                float distance = sqrt(
                    pow(dx - fx[i], 2) +
                    pow(dy - fy[i], 2)
                );

                if (distance < 35)
                {
                    hit();
                    break;
                }
            }
        }

        // Collision with Rocks
        if (hitTimer == 0)
        {
            if (sqrt(pow(dx - 250, 2) + pow(dy - 70, 2)) < 50 ||
                sqrt(pow(dx - 600, 2) + pow(dy - 75, 2)) < 50 ||
                sqrt(pow(dx - 800, 2) + pow(dy - 65, 2)) < 50)
            {
                hit();
            }
        }

        // Collect Pearls
        for (int i = 0; i < 8; i++)
        {
            if (!collected[i])
            {
                float distance = sqrt(
                    pow(dx - px[i], 2) +
                    pow(dy - py[i], 2)
                );

                if (distance < 30)
                {
                    collected[i] = true;

                    score += 10;

                    message = "Pearl Collected! +10";
                    messageTimer = 60;
                }
            }
        }

        if (score >= 80)
        {
            gameWin = true;
        }

        if (hitTimer > 0)
        {
            hitTimer--;
        }

        if (messageTimer > 0)
        {
            messageTimer--;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(30, update, 0);
}

// Arrow Key Controls
void specialKeys(int key, int x, int y)
{
    if (!gameOver && !gameWin)
    {
        if (key == GLUT_KEY_UP && dy < 550)
            dy += 15;

        if (key == GLUT_KEY_DOWN && dy > 70)
            dy -= 15;

        if (key == GLUT_KEY_LEFT && dx > 30)
            dx -= 15;

        if (key == GLUT_KEY_RIGHT && dx < 870)
            dx += 15;
    }

    glutPostRedisplay();
}

// Keyboard
void keyboard(unsigned char key, int x, int y)
{
    if (key == 'r' || key == 'R')
    {
        resetGame();
    }

    glutPostRedisplay();
}

// Initialize
void init()
{
    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, 900, 0, 600);

    srand(time(0));

    resetGame();
}

// Main
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(900, 600);
    glutInitWindowPosition(100, 50);

    glutCreateWindow("Deep Sea Explorer");

    init();

    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);

    glutTimerFunc(30, update, 0);

    glutMainLoop();

    return 0;
}
