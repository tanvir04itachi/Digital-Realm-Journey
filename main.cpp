#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h> // For rand()

// Utility to draw a circle
void drawCircle(float cx, float cy, float r, int num_segments) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i < num_segments; ++i) {
        float theta = 2.0f * 3.1415926f * i / num_segments;
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// Globals for multiple small ships
#define NUM_SHIPS 3
float shipsX[NUM_SHIPS] = { -0.6f, -1.2f, -0.9f };
float shipsY[NUM_SHIPS] = { -0.45f, -0.5f, -0.55f };
float shipsSpeed[NUM_SHIPS] = { 0.004f, 0.006f, 0.005f };
bool shipMoving = true;  // Controls all small ships movement

// Big marine ship globals
float bigShipX = -1.2f;
float bigShipY = -0.6f;
bool bigShipMoving = false;  // Controlled by left mouse click

// Globals for cloud x positions
float cloudX1 = -0.7f;
float cloudX2 = 0.0f;
float cloudX3 = 0.5f;
float cloudX4 = -0.3f;  // New cloud
float cloudX5 = 0.7f;   // New cloud

// Globals for bird positions and movement state
float bird1X = -0.6f;
float bird1Y = 0.8f;
float bird2X = 0.3f;
float bird2Y = 0.85f;
float bird3X = -0.9f;   // New bird
float bird3Y = 0.75f;
float bird4X = 0.1f;    // New bird
float bird4Y = 0.82f;
bool birdsMoving = false;

// Globals for car and bus positions and movement state
float car1X = -0.6f;
float car2X = 0.3f;
float busX = -0.1f;
float carBusY = -0.29f;
bool vehiclesMoving = false;
bool isNight = false;
bool isRaining = false;

// Stars
#define NUM_STARS 100
float starX[NUM_STARS];
float starY[NUM_STARS];
bool starsInitialized = false;

// Initialize star positions once
void initStars() {
    for (int i = 0; i < NUM_STARS; ++i) {
        starX[i] = ((rand() % 2000) / 1000.0f) - 1.0f; // x in [-1,1]
        starY[i] = ((rand() % 1000) / 500.0f);         // y in [0,2]
    }
    starsInitialized = true;
}

// Draw stars using precomputed positions
void drawStars() {
    if (!starsInitialized) return;

    glPointSize(2.0f);
    glBegin(GL_POINTS);
    glColor3f(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < NUM_STARS; ++i) {
        glVertex2f(starX[i], starY[i]);
    }
    glEnd();
}

// Draw sun or moon depending on day/night
void drawSunOrMoon() {
    if (isNight) {
        glColor3f(1.0f, 1.0f, 1.0f);
        drawCircle(0.8f, 0.8f, 0.08f, 100);
        glColor3f(0.02f, 0.02f, 0.2f);
        drawCircle(0.83f, 0.82f, 0.07f, 100);
    } else {
        glColor3f(1.0f, 1.0f, 0.0f);
        drawCircle(0.8f, 0.8f, 0.1f, 100);
    }
}

void drawRain() {
    glColor3f(0.6f, 0.8f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < 1000; ++i) {
        float x = ((rand() % 2000) / 1000.0f) - 1.0f;
        float y = ((rand() % 2000) / 1000.0f);
        glVertex2f(x, y);
        glVertex2f(x, y - 0.1f);
    }
    glEnd();
    glLineWidth(1.0f);
}

// Clouds
void drawCloud(float x, float y) {
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(x, y, 0.05f, 50);
    drawCircle(x + 0.05f, y + 0.02f, 0.06f, 50);
    drawCircle(x + 0.1f, y, 0.05f, 50);
}

// Birds (simple 'V' shape)
void drawBird(float x, float y) {
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex2f(x - 0.02f, y);
    glVertex2f(x, y + 0.02f);
    glVertex2f(x, y + 0.02f);
    glVertex2f(x + 0.02f, y);
    glEnd();
}

// Sea
void drawSea() {
    glColor3f(0.0f, 0.6f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -0.3f);
    glVertex2f(1.0f, -0.3f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);
    glEnd();
}

// Beach
void drawBeach() {
    glColor3f(0.96f, 0.84f, 0.40f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -0.4f);
    glVertex2f(1.0f, -0.2f);
    glVertex2f(3.0f, -0.5f);
    glVertex2f(-1.0f, -0.3f);
    glEnd();
}

// Road
void drawRoad() {
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -0.2f);
    glVertex2f(1.0f, -0.2f);
    glVertex2f(1.0f, -0.3f);
    glVertex2f(-1.0f, -0.3f);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    for (float i = -1.0f; i < 1.0f; i += 0.2f) {
        glBegin(GL_QUADS);
        glVertex2f(i, -0.245f);
        glVertex2f(i + 0.1f, -0.245f);
        glVertex2f(i + 0.1f, -0.255f);
        glVertex2f(i, -0.255f);
        glEnd();
    }
}

// Big Building
void drawBigBuilding(float x) {
    glColor3f(0.2f, 0.2f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.15f, -0.2f);
    glVertex2f(x + 0.15f, -0.2f);
    glVertex2f(x + 0.15f, 0.4f);
    glVertex2f(x - 0.15f, 0.4f);
    glEnd();

    glColor3f(0.9f, 0.9f, 1.0f);
    for (float y = -0.15f; y < 0.35f; y += 0.08f) {
        for (float i = -0.12f; i < 0.12f; i += 0.08f) {
            glBegin(GL_QUADS);
            glVertex2f(x + i, y);
            glVertex2f(x + i + 0.05f, y);
            glVertex2f(x + i + 0.05f, y + 0.05f);
            glVertex2f(x + i, y + 0.05f);
            glEnd();
        }
    }
}

// Medium Building
void drawMediumBuilding(float x) {
    glColor3f(0.4f, 0.4f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.1f, -0.2f);
    glVertex2f(x + 0.1f, -0.2f);
    glVertex2f(x + 0.1f, 0.2f);
    glVertex2f(x - 0.1f, 0.2f);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    for (float y = -0.15f; y < 0.15f; y += 0.07f) {
        for (float i = -0.08f; i < 0.09f; i += 0.06f) {
            glBegin(GL_QUADS);
            glVertex2f(x + i, y);
            glVertex2f(x + i + 0.04f, y);
            glVertex2f(x + i + 0.04f, y + 0.05f);
            glVertex2f(x + i, y + 0.05f);
            glEnd();
        }
    }
}

// Small House
void drawSmallHouse(float x) {
    glColor3f(0.7f, 0.4f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.07f, -0.2f);
    glVertex2f(x + 0.07f, -0.2f);
    glVertex2f(x + 0.07f, 0.0f);
    glVertex2f(x - 0.07f, 0.0f);
    glEnd();

    glColor3f(0.5f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.08f, 0.0f);
    glVertex2f(x + 0.08f, 0.0f);
    glVertex2f(x, 0.08f);
    glEnd();
}

// Ship (small)
void drawShip(float x, float y) {
    glColor3f(0.3f, 0.1f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 0.15f, y);
    glVertex2f(x + 0.15f, y);
    glVertex2f(x + 0.1f, y - 0.07f);
    glVertex2f(x - 0.1f, y - 0.07f);
    glEnd();

    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.05f, y);
    glVertex2f(x + 0.05f, y);
    glVertex2f(x + 0.05f, y + 0.05f);
    glVertex2f(x - 0.05f, y + 0.05f);
    glEnd();
}

// Big Marine Ship (activated on left click)
void drawBigMarineShip(float x, float y) {
    // Hull
    glColor3f(0.1f, 0.1f, 0.3f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 0.25f, y);
    glVertex2f(x + 0.25f, y);
    glVertex2f(x + 0.2f, y - 0.1f);
    glVertex2f(x - 0.2f, y - 0.1f);
    glEnd();

    // Deck
    glColor3f(0.2f, 0.2f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.15f, y);
    glVertex2f(x + 0.15f, y);
    glVertex2f(x + 0.15f, y + 0.1f);
    glVertex2f(x - 0.15f, y + 0.1f);
    glEnd();

    // Bridge
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.05f, y + 0.1f);
    glVertex2f(x + 0.05f, y + 0.1f);
    glVertex2f(x + 0.05f, y + 0.18f);
    glVertex2f(x - 0.05f, y + 0.18f);
    glEnd();

    // Chimney
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(x + 0.07f, y + 0.18f);
    glVertex2f(x + 0.12f, y + 0.18f);
    glVertex2f(x + 0.12f, y + 0.25f);
    glVertex2f(x + 0.07f, y + 0.25f);
    glEnd();
}

// Boat
void drawBoat(float x, float y) {
    glColor3f(0.6f, 0.3f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 0.1f, y);
    glVertex2f(x + 0.1f, y);
    glVertex2f(x + 0.07f, y - 0.05f);
    glVertex2f(x - 0.07f, y - 0.05f);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x, y);
    glVertex2f(x, y + 0.1f);
    glVertex2f(x + 0.05f, y + 0.05f);
    glEnd();
}

// Car
void drawCar(float x, float y) {
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.1f, y);
    glVertex2f(x + 0.1f, y);
    glVertex2f(x + 0.1f, y + 0.05f);
    glVertex2f(x - 0.1f, y + 0.05f);
    glEnd();

    glColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.05f, y + 0.05f);
    glVertex2f(x + 0.05f, y + 0.05f);
    glVertex2f(x + 0.04f, y + 0.09f);
    glVertex2f(x - 0.04f, y + 0.09f);
    glEnd();

    // Wheels
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(x - 0.07f, y - 0.01f, 0.02f, 30);
    drawCircle(x + 0.07f, y - 0.01f, 0.02f, 30);
}

// Bus
void drawBus(float x, float y) {
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.2f, y);
    glVertex2f(x + 0.2f, y);
    glVertex2f(x + 0.2f, y + 0.08f);
    glVertex2f(x - 0.2f, y + 0.08f);
    glEnd();

    glColor3f(0.2f, 0.6f, 1.0f);
    for (float i = -0.15f; i < 0.16f; i += 0.07f) {
        glBegin(GL_QUADS);
        glVertex2f(x + i, y + 0.03f);
        glVertex2f(x + i + 0.05f, y + 0.03f);
        glVertex2f(x + i + 0.05f, y + 0.07f);
        glVertex2f(x + i, y + 0.07f);
        glEnd();
    }

    // Wheels
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(x - 0.15f, y - 0.01f, 0.02f, 30);
    drawCircle(x + 0.15f, y - 0.01f, 0.02f, 30);
}

// Mountains
void drawMountain(float x, float y) {
    glColor3f(0.5f, 0.35f, 0.05f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.2f, y);
    glVertex2f(x + 0.2f, y);
    glVertex2f(x, y + 0.3f);
    glEnd();
}

// Roadside Lamp Post with bright light at night
void drawLampPost(float x, float y) {
    // Post
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.01f, y);
    glVertex2f(x + 0.01f, y);
    glVertex2f(x + 0.01f, y + 0.15f);
    glVertex2f(x - 0.01f, y + 0.15f);
    glEnd();

    if (isNight) {
        // Glow circle
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1.0f, 1.0f, 0.6f, 0.6f);
        drawCircle(x, y + 0.16f, 0.07f, 50);
        glDisable(GL_BLEND);

        // Bright light center
        glColor3f(1.0f, 1.0f, 0.8f);
        drawCircle(x, y + 0.16f, 0.03f, 30);
    } else {
        // Normal day light
        glColor3f(1.0f, 1.0f, 0.8f);
        drawCircle(x, y + 0.16f, 0.025f, 30);
    }

    // Lamp top
    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.03f, y + 0.18f);
    glVertex2f(x + 0.03f, y + 0.18f);
    glVertex2f(x, y + 0.23f);
    glEnd();
}

// Lighthouse Watchtower with glowing light at night
void drawLighthouse(float x, float y) {
    glColor3f(0.9f, 0.9f, 0.9f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.05f, y);
    glVertex2f(x + 0.05f, y);
    glVertex2f(x + 0.05f, y + 0.5f);
    glVertex2f(x - 0.05f, y + 0.5f);
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    for (float i = y; i < y + 0.5f; i += 0.1f) {
        glBegin(GL_QUADS);
        glVertex2f(x - 0.05f, i);
        glVertex2f(x + 0.05f, i);
        glVertex2f(x + 0.05f, i + 0.03f);
        glVertex2f(x - 0.05f, i + 0.03f);
        glEnd();
    }

    glColor3f(0.8f, 0.8f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.07f, y + 0.5f);
    glVertex2f(x + 0.07f, y + 0.5f);
    glVertex2f(x + 0.07f, y + 0.55f);
    glVertex2f(x - 0.07f, y + 0.55f);
    glEnd();

    glColor3f(0.7f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 0.07f, y + 0.55f);
    glVertex2f(x + 0.07f, y + 0.55f);
    glVertex2f(x, y + 0.62f);
    glEnd();

    if (isNight) {
        // Glow circle around light
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1.0f, 1.0f, 0.7f, 0.5f);
        drawCircle(x, y + 0.62f, 0.08f, 50);
        glDisable(GL_BLEND);

        // Bright center light
        glColor3f(1.0f, 1.0f, 0.7f);
        drawCircle(x, y + 0.62f, 0.04f, 30);
    }
}

// Timer function for movement updates
void timer(int value) {
    // Move small ships
    if (shipMoving) {
        for (int i = 0; i < NUM_SHIPS; ++i) {
            shipsX[i] += shipsSpeed[i];
            if (shipsX[i] > 1.2f) shipsX[i] = -1.2f;
        }
    }
    // Move big marine ship
    if (bigShipMoving) {
        bigShipX += 0.007f;
        if (bigShipX > 1.3f) bigShipX = -1.3f;
    }

    // Clouds
    float cloudSpeed = 0.001f;
    cloudX1 += cloudSpeed;
    cloudX2 += cloudSpeed * 1.2f;
    cloudX3 += cloudSpeed * 0.8f;
    cloudX4 += cloudSpeed * 1.1f;  // New clouds speed
    cloudX5 += cloudSpeed * 0.9f;

    if (cloudX1 > 1.2f) cloudX1 = -1.2f;
    if (cloudX2 > 1.2f) cloudX2 = -1.2f;
    if (cloudX3 > 1.2f) cloudX3 = -1.2f;
    if (cloudX4 > 1.2f) cloudX4 = -1.2f;
    if (cloudX5 > 1.2f) cloudX5 = -1.2f;

    // Birds
    if (birdsMoving) {
        bird1X += 0.005f;
        bird2X += 0.005f;
        bird3X += 0.0045f;
        bird4X += 0.0055f;
        if (bird1X > 1.2f) bird1X = -1.2f;
        if (bird2X > 1.2f) bird2X = -1.2f;
        if (bird3X > 1.2f) bird3X = -1.2f;
        if (bird4X > 1.2f) bird4X = -1.2f;
    }

    // Vehicles
    if (vehiclesMoving) {
        car1X += 0.005f;
        car2X += 0.005f;
        busX += 0.005f;
        if (car1X > 1.2f) car1X = -1.2f;
        if (car2X > 1.2f) car2X = -1.2f;
        if (busX > 1.2f) busX = -1.2f;
    }

    glutPostRedisplay();
    glutTimerFunc(36, timer, 0);
}

// Mouse callback: right click toggles small ships, left click toggles big ship
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        shipMoving = !shipMoving;
    }
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        bigShipMoving = !bigShipMoving;
    }
}

// Keyboard callback
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 's':
        birdsMoving = !birdsMoving;
        break;
    case '1':
        vehiclesMoving = !vehiclesMoving;
        break;
    case 'n':
    case 'N':
        isNight = !isNight;
        break;
    case 'r':
    case 'R':
        isRaining = !isRaining;
        break;
    }
    glutPostRedisplay();
}

// Display function
void display() {
    if (isNight)
        glClearColor(0.02f, 0.02f, 0.2f, 1.0f);
    else
        glClearColor(0.3f, 0.5f, 0.7f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);

    if (isNight)
        drawStars();

    drawSunOrMoon();

    if (isRaining && !isNight)
        drawRain();

    // Draw clouds (including new ones)
    drawCloud(cloudX1, 0.7f);
    drawCloud(cloudX2, 0.6f);
    drawCloud(cloudX3, 0.75f);
    drawCloud(cloudX4, 0.72f);
    drawCloud(cloudX5, 0.65f);

    // Draw birds (including new ones)
    drawBird(bird1X, bird1Y);
    drawBird(bird2X, bird2Y);
    drawBird(bird3X, bird3Y);
    drawBird(bird4X, bird4Y);

    drawMountain(-0.7f, -0.3f);
    drawMountain(0.5f, -0.3f);

    drawSea();
    drawBeach();

    drawRoad();

    for (float xpos = -0.9f; xpos <= 0.9f; xpos += 0.3f)
        drawLampPost(xpos, -0.3f);

    drawBigBuilding(-0.35f);
    drawMediumBuilding(0.0f);
    drawSmallHouse(0.35f);

    drawLighthouse(0.8f, -0.3f);

    // Draw small ships
    for (int i = 0; i < NUM_SHIPS; ++i) {
        drawShip(shipsX[i], shipsY[i]);
    }
    // Draw big marine ship
    drawBigMarineShip(bigShipX, bigShipY);

    drawBoat(0.6f, -0.5f);

    drawCar(car1X, carBusY);
    drawCar(car2X, carBusY);
    drawBus(busX, carBusY);

    glFlush();
}

// Initialization
void init() {
    if (isNight)
        glClearColor(0.02f, 0.02f, 0.2f, 1.0f);
    else
        glClearColor(0.3f, 0.5f, 0.7f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1, 1, -1, 1);

    // Initialize stars once for stable star positions
    initStars();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(1080, 720);
    glutCreateWindow("Maritime Journey with Extra Birds & Clouds");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}
