#include <GL/glut.h>
#include <cmath>

const float PI = 3.1415926;

// Rabbit positions
float rabbitX = -0.82;
float rabbitPathY = 0;
float jumpAngle = 0;

const float rabbitHome = -0.82;
const float emergePoint = -0.65;
const float firstTree = 0.38;
const float rightTree = 0.78;
const float leftTree = -0.28;

// Sun and Moon
float sunX = -0.80;
float sunY = 0.55;

float moonX = 0.80;
float moonY = -0.10;

float dayLevel = 1.0;
float tearY = 0;

// Clouds
float cloud1 = -0.80;
float cloud2 = -0.20;
float cloud3 = 0.45;

// Animation control
int phase = 0;
int searchStage = 0;
int timerCount = 0;

float transition = 0;

// Circle
void circle(float x, float y, float r)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 100; i++)
    {
        float a = 2 * PI * i / 100;
        glVertex2f(x + r * cos(a),
                   y + r * sin(a));
    }

    glEnd();
}

// Ellipse
void ellipse(float x, float y, float rx, float ry)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 100; i++)
    {
        float a = 2 * PI * i / 100;
        glVertex2f(x + rx * cos(a),
                   y + ry * sin(a));
    }

    glEnd();
}

// Cloud
void cloud(float x, float y)
{
    glColor3f(1, 1, 1);

    circle(x, y, 0.065);
    circle(x + 0.07, y + 0.025, 0.075);
    circle(x + 0.15, y, 0.065);
    circle(x + 0.08, y - 0.02, 0.06);
}

// Tree
void tree(float x, float y, float s)
{
    // Trunk
    glColor3f(0.35, 0.16, 0.06);

    glBegin(GL_QUADS);
    glVertex2f(x - 0.035 * s, y);
    glVertex2f(x + 0.035 * s, y);
    glVertex2f(x + 0.035 * s, y + 0.35 * s);
    glVertex2f(x - 0.035 * s, y + 0.35 * s);
    glEnd();

    // Leaves
    glColor3f(0.04, 0.35, 0.10);
    circle(x, y + 0.40 * s, 0.15 * s);

    glColor3f(0.08, 0.48, 0.13);
    circle(x - 0.09 * s, y + 0.36 * s, 0.11 * s);
    circle(x + 0.09 * s, y + 0.36 * s, 0.11 * s);
    circle(x, y + 0.52 * s, 0.11 * s);
}

// Small Bush at Starting Position
void startBush()
{
    // Bush base
    glColor3f(0.03, 0.25, 0.06);
    ellipse(-0.82, -0.37, 0.17, 0.09);

    // Main leaves
    glColor3f(0.05, 0.42, 0.10);
    circle(-0.91, -0.34, 0.085);
    circle(-0.82, -0.30, 0.105);
    circle(-0.73, -0.34, 0.085);

    // Bright leaves
    glColor3f(0.10, 0.52, 0.14);
    circle(-0.86, -0.28, 0.065);
    circle(-0.77, -0.28, 0.065);
}

// Flower
void flower(float x, float y)
{
    glColor3f(1, 0.3, 0.55);

    circle(x - 0.018, y, 0.018);
    circle(x + 0.018, y, 0.018);
    circle(x, y + 0.018, 0.018);
    circle(x, y - 0.018, 0.018);

    glColor3f(1, 1, 0);
    circle(x, y, 0.012);

    glColor3f(0.05, 0.35, 0.05);

    glBegin(GL_LINES);
    glVertex2f(x, y - 0.02);
    glVertex2f(x, y - 0.10);
    glEnd();
}

// Star
void star(float x, float y)
{
    glColor3f(1, 1, 0.85);
    circle(x, y, 0.009);
}

// Forest
void forest()
{
    // Back hills
    glColor3f(0.12, 0.38, 0.20);

    glBegin(GL_POLYGON);
    glVertex2f(-1, -0.05);
    glVertex2f(-0.7, 0.18);
    glVertex2f(-0.3, 0.05);
    glVertex2f(0.1, 0.20);
    glVertex2f(0.5, 0.04);
    glVertex2f(0.8, 0.18);
    glVertex2f(1, 0.05);
    glVertex2f(1, -0.38);
    glVertex2f(-1, -0.38);
    glEnd();

    // Ground
    glColor3f(0.08 + 0.05 * dayLevel,
              0.28 + 0.20 * dayLevel,
              0.08 + 0.03 * dayLevel);

    glBegin(GL_QUADS);
    glVertex2f(-1, -1);
    glVertex2f(1, -1);
    glVertex2f(1, -0.38);
    glVertex2f(-1, -0.38);
    glEnd();

    // Trees
    tree(-0.95, -0.38, 1.1);
    tree(-0.78, -0.38, 0.9);
    tree(-0.55, -0.38, 0.75);

    tree(0.38, -0.38, 1.15);
    tree(-0.12, -0.38, 0.85);
    tree(-0.28, -0.38, 0.75);

    tree(0.18, -0.38, 0.85);
    tree(0.78, -0.38, 1.15);
    tree(0.58, -0.38, 0.9);
    tree(0.98, -0.38, 1.0);

    // Flowers
    flower(-0.85, -0.67);
    flower(-0.60, -0.75);
    flower(-0.20, -0.70);
    flower(0.05, -0.65);
    flower(0.32, -0.75);
    flower(0.55, -0.68);
    flower(0.82, -0.75);
}

// Forest Path
void path()
{
    glColor3f(0.55, 0.37, 0.20);

    glBegin(GL_POLYGON);
    glVertex2f(-0.20, -1);
    glVertex2f(0.35, -1);
    glVertex2f(0.12, -0.38);
    glVertex2f(-0.10, -0.38);
    glEnd();
}

// Sun
void drawSun()
{
    if (phase == 0 || phase == 2)
    {
        glColor3f(1, 0.85, 0.05);
        circle(sunX, sunY, 0.10);
    }
}

// Moon
void drawMoon()
{
    if (phase == 1)
    {
        glColor3f(1, 1, 0.80);
        circle(moonX, moonY, 0.085);

        glColor3f(0.04, 0.06, 0.18);
        circle(moonX + 0.035,
               moonY + 0.025, 0.075);
    }
}

// Sky Objects
void skyObjects()
{
    drawSun();
    drawMoon();

    if (phase == 1)
    {
        glColor3f(1, 1, 1);

        star(-0.85, 0.75);
        star(-0.60, 0.55);
        star(-0.35, 0.82);
        star(-0.10, 0.68);
        star(0.15, 0.85);
        star(0.40, 0.65);
        star(0.65, 0.82);
        star(0.90, 0.55);
        star(-0.75, 0.30);
        star(0.30, 0.35);
    }
}

// Baby Rabbit
void rabbit()
{
    float jump = 0;

    // Small jumps while travelling
    if (phase == 0 || phase == 3)
    {
        jump = fabs(sin(jumpAngle)) * 0.025;
    }

    if (phase == 1 && searchStage >= 1 &&
        searchStage <= 3)
    {
        jump = fabs(sin(jumpAngle)) * 0.022;
    }

    glPushMatrix();

    glTranslatef(rabbitX,
                 -0.196 + rabbitPathY + jump, 0);

    glScalef(0.75, 0.75, 1);

    // Face left while moving left
    if (phase == 3 ||
        (phase == 1 && searchStage == 2))
    {
        glScalef(-1, 1, 1);
    }

    // Body
    glColor3f(0.95, 0.90, 0.82);
    ellipse(0, -0.12, 0.16, 0.11);

    // Tail
    glColor3f(1, 1, 1);
    circle(-0.16, -0.10, 0.04);

    // Legs
    glColor3f(0.85, 0.78, 0.68);
    ellipse(-0.07, -0.21, 0.07, 0.035);
    ellipse(0.08, -0.21, 0.07, 0.035);

    // Head
    glColor3f(0.95, 0.90, 0.82);
    circle(0.13, 0.02, 0.11);

    // Ears
    glColor3f(0.95, 0.90, 0.82);
    ellipse(0.08, 0.18, 0.035, 0.12);
    ellipse(0.17, 0.18, 0.035, 0.12);

    // Inner ears
    glColor3f(1, 0.55, 0.65);
    ellipse(0.08, 0.18, 0.015, 0.08);
    ellipse(0.17, 0.18, 0.015, 0.08);

    // Eye
    glColor3f(0, 0, 0);
    circle(0.17, 0.04, 0.012);

    // Nose
    glColor3f(1, 0.4, 0.5);
    circle(0.24, -0.01, 0.018);

    // Mouth
    glColor3f(0, 0, 0);

    glBegin(GL_LINES);
    glVertex2f(0.23, -0.04);
    glVertex2f(0.21, -0.06);
    glVertex2f(0.21, -0.06);
    glVertex2f(0.19, -0.04);
    glEnd();

    // Tears while crying
    if (phase == 1 && searchStage == 4)
    {
        glColor3f(0.1, 0.55, 1);
        ellipse(0.17, 0.01 - tearY, 0.012, 0.025);
    }

    glPopMatrix();
}

// Move rabbit gradually to a target
bool moveRabbit(float target, float speed)
{
    if (rabbitX < target)
    {
        rabbitX += speed;

        if (rabbitX > target)
            rabbitX = target;
    }
    else if (rabbitX > target)
    {
        rabbitX -= speed;

        if (rabbitX < target)
            rabbitX = target;
    }

    return fabs(rabbitX - target) < 0.0001;
}

// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Sky
    float r = 0.04 + 0.40 * dayLevel;
    float g = 0.05 + 0.60 * dayLevel;
    float b = 0.16 + 0.75 * dayLevel;

    glColor3f(r, g, b);

    glBegin(GL_QUADS);
    glVertex2f(-1, -0.38);
    glVertex2f(1, -0.38);
    glVertex2f(1, 1);
    glVertex2f(-1, 1);
    glEnd();

    forest();
    path();

    // Clouds
    cloud(cloud1, 0.70);
    cloud(cloud2, 0.83);
    cloud(cloud3, 0.62);

    skyObjects();

    // Draw rabbit
    rabbit();

    // Bush appears in front while rabbit is behind/near it
    if ((phase == 0 && rabbitX < emergePoint) ||
        (phase == 3 && rabbitX < emergePoint))
    {
        startBush();
    }

    glutSwapBuffers();
}

// Update Animation
void update(int value)
{
    // Cloud movement
    cloud1 += 0.0007;
    cloud2 += 0.0009;
    cloud3 += 0.0008;

    if (cloud1 > 1.3) cloud1 = -1.3;
    if (cloud2 > 1.3) cloud2 = -1.3;
    if (cloud3 > 1.3) cloud3 = -1.3;

    jumpAngle += 0.09;

    // PHASE 0: Rabbit comes out of bush and moves toward first tree
    if (phase == 0)
    {
        rabbitPathY = 0;

        bool emerged = true;

        // First come out of the bush
        if (rabbitX < emergePoint)
        {
            emerged = moveRabbit(emergePoint, 0.0018);
        }

        // Then move toward the first tree
        bool reached = false;

        if (emerged)
        {
            reached = moveRabbit(firstTree, 0.0018);
        }

        // Sun moves slowly
        sunX += 0.0009;

        sunY = 0.20 + 0.48 *
               sin((sunX + 0.80) * PI / 1.60);

        if (reached)
        {
            phase = 1;
            searchStage = 0;
            timerCount = 0;
            transition = 0;
        }
    }

    // PHASE 1: Rabbit gets lost
    else if (phase == 1)
    {
        timerCount++;

        // Day to night transition
        transition += 0.0009;

        if (transition > 1)
            transition = 1;

        dayLevel = 1.0 - transition;

        // Sun goes down
        sunY = -0.10 - 0.35 * transition;

        // Moon rises
        moonX = 0.80 - 1.60 * transition;
        moonY = -0.10 + 0.65 * transition;

        // Stage 0: Wait for 2 seconds
        if (searchStage == 0)
        {
            rabbitX = firstTree;
            rabbitPathY = 0;

            if (timerCount >= 120)
            {
                searchStage = 1;
            }
        }

        // Stage 1: Search towards right tree
        else if (searchStage == 1)
        {
            rabbitPathY = 0;

            if (moveRabbit(rightTree, 0.0025))
            {
                searchStage = 2;
                rabbitPathY = 0;
            }
        }

        // Stage 2: Search towards left tree
        else if (searchStage == 2)
        {
            rabbitPathY = 0;

            if (moveRabbit(leftTree, 0.0025))
            {
                searchStage = 3;
                rabbitPathY = 0;
            }
        }

        // Stage 3: Return to first tree
        else if (searchStage == 3)
        {
            rabbitPathY = 0;

            if (moveRabbit(firstTree, 0.0025))
            {
                searchStage = 4;
                rabbitPathY = 0;
                tearY = 0;
            }
        }

        // Stage 4: Sit under first tree and cry
        else if (searchStage == 4)
        {
            rabbitX = firstTree;
            rabbitPathY = 0;

            tearY += 0.003;

            if (tearY > 0.20)
                tearY = 0;
        }

        // Cry for some time
        if (timerCount > 2400 && searchStage == 4)
        {
            phase = 2;
            timerCount = 0;
            transition = 0;
        }
    }

    // PHASE 2: Sunrise
    else if (phase == 2)
    {
        timerCount++;

        transition += 0.0009;

        if (transition > 1)
            transition = 1;

        dayLevel = transition;

        // Moon disappears
        moonY = 0.55 - 0.65 * transition;

        // Sun rises
        sunX = -0.80 + 1.60 * transition;
        sunY = -0.10 + 0.65 * transition;

        if (timerCount > 1000)
        {
            phase = 3;
            timerCount = 0;
        }
    }

    // PHASE 3: Rabbit returns to the bush
    else if (phase == 3)
    {
        rabbitPathY = 0;

        if (moveRabbit(rabbitHome, 0.0018))
        {
            rabbitX = rabbitHome;

            phase = 0;
            searchStage = 0;
            timerCount = 0;

            dayLevel = 1.0;
            transition = 0;

            sunX = -0.80;
            sunY = 0.55;

            moonX = 0.80;
            moonY = -0.10;

            tearY = 0;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// Initialization
void init()
{
    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-1, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000, 650);
    glutInitWindowPosition(100, 50);

    glutCreateWindow("Baby Rabbit Lost in the Forest");

    init();

    glutDisplayFunc(display);
    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
