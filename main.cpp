#include <GL/glut.h>
#include <cmath>

// Globals
float trainX = 0;
bool trainMoving = true;
float minuteAngle = 0.0f;
float hourAngle = 0.0f;
bool isDay = false;
bool sunRising = false;
float sunY = 300.0f;
float carX = 0;
float carY = 145;
float Car2X = -400;

float cloudX1 = -150.0f;  // Starting offscreen left
float cloudX2 = -400.0f;
float cloudX3 = -700.0f;

float windmill_angle = 0.0f;

// Utility Functions
void drawCircle(float cx, float cy, float r) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 100; ++i) {
        float theta = 2.0f * 3.1416f * i / 100;
        float x = r * cos(theta);
        float y = r * sin(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}


void drawMountains_A() {
    glBegin(GL_TRIANGLES);

    // Mountain 1
    glColor3f(0.3f, 0.2f, 0.1f);
    glVertex2f(-100, 300);
    glVertex2f(50, 430);
    glVertex2f(200, 300);

    // Mountain 2 (tallest)
    glColor3f(0.4f, 0.26f, 0.13f);
    glVertex2f(100, 300);
    glVertex2f(250, 450);
    glVertex2f(400, 300);

    // Mountain 3
    glColor3f(0.35f, 0.25f, 0.15f);
    glVertex2f(350, 300);
    glVertex2f(500, 420);
    glVertex2f(650, 300);

    // Mountain 4
    glColor3f(0.38f, 0.28f, 0.14f);
    glVertex2f(600, 300);
    glVertex2f(750, 460);
    glVertex2f(900, 300);

    // Mountain 5
    glColor3f(0.42f, 0.30f, 0.16f);
    glVertex2f(850, 300);
    glVertex2f(1000, 430);
    glVertex2f(1150, 300);

    glEnd();
}


void drawplatform_A() {
    glColor3f(1.0f, 1.0f, 0.0f); // grass green
    glBegin(GL_POLYGON);
    glVertex2f(0, 240);    // left bottom (railway track base)
    glVertex2f(1000, 240); // right bottom
    glVertex2f(1000, 300); // right top (bottom of mountains)
    glVertex2f(0, 300);    // left top
    glEnd();
}



// Railway Track
void drawRailwayTrack_A() {
    //Track base
    glColor3f(0.5, 0.5, 0.5);
    glBegin(GL_POLYGON);
    glVertex2f(0, 270);
    glVertex2f(1000, 270);
    glVertex2f(1000, 250);
    glVertex2f(0, 250);
    glEnd();

    //sleepers
    glColor3f(0.3, 0.2, 0.1);
    for (int i = 0; i < 1000; i += 20) {
        glBegin(GL_LINES);
        glVertex2f(i, 250);
        glVertex2f(i, 270);
        glEnd();
    }

    //rails
    glColor3f(0.8, 0.8, 0.8);
    glBegin(GL_LINES);
    glVertex2f(0, 268); glVertex2f(1000, 268);
    glVertex2f(0, 252); glVertex2f(1000, 252);
    glEnd();
}


// Train
void drawTrain_A() {
    float baseY = 270;
    for (int i = 0; i < 5; ++i) {
        float cx = trainX + i * 80;

        // Coach body
        glColor3f(0.2, 0.2, 0.8);
        glBegin(GL_POLYGON);
        glVertex2f(cx, baseY);
        glVertex2f(cx + 70, baseY);
        glVertex2f(cx + 70, baseY + 40);
        glVertex2f(cx, baseY + 40);
        glEnd();

        // Roof
        glColor3f(0.1, 0.1, 0.5);
        glBegin(GL_POLYGON);
        glVertex2f(cx, baseY + 40);
        glVertex2f(cx + 70, baseY + 40);
        glVertex2f(cx + 70, baseY + 45);
        glVertex2f(cx, baseY + 45);
        glEnd();

        // Windows
        glColor3f(0.9, 0.9, 1.0);
        for (int j = 0; j < 3; ++j) {
            float wx = cx + 10 + j * 20;
            glBegin(GL_POLYGON);
            glVertex2f(wx, baseY + 20);
            glVertex2f(wx + 10, baseY + 20);
            glVertex2f(wx + 10, baseY + 35);
            glVertex2f(wx, baseY + 35);
            glEnd();
        }

        // Wheels
        glColor3f(0, 0, 0);
        drawCircle(cx + 15, baseY, 5);
        drawCircle(cx + 55, baseY, 5);
    }

    // Engine
    float x = trainX + 5 * 80;

    glColor3f(0.7, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2f(x, baseY);
    glVertex2f(x + 70, baseY);
    glVertex2f(x + 70, baseY + 50);
    glVertex2f(x, baseY + 50);
    glEnd();

    // chimney
    glColor3f(0.2, 0.2, 0.2);
    glBegin(GL_POLYGON);
    glVertex2f(x + 50, baseY + 50);
    glVertex2f(x + 60, baseY + 50);
    glVertex2f(x + 60, baseY + 70);
    glVertex2f(x + 50, baseY + 70);
    glEnd();

    // Slanted nose at the front (right side)
    glColor3f(0.5, 0, 0);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 70, baseY);
    glVertex2f(x + 90, baseY);
    glVertex2f(x + 70, baseY + 30);
    glEnd();

    // Engine windows
    glColor3f(0.9, 0.9, 1.0);
    glBegin(GL_POLYGON);
    glVertex2f(x + 5, baseY + 30);
    glVertex2f(x + 25, baseY + 30);
    glVertex2f(x + 25, baseY + 45);
    glVertex2f(x + 5, baseY + 45);
    glEnd();

    // Engine wheels
    glColor3f(0, 0, 0);
    drawCircle(x + 15, baseY, 6);
    drawCircle(x + 55, baseY, 6);
}





// Station
void drawStation_A() {
    // Platform base
    glColor3f(0.5f, 0.5f, 0.5f); // Concrete grey
    glBegin(GL_POLYGON);
    glVertex2f(220, 275);
    glVertex2f(580, 275);
    glVertex2f(580, 285);
    glVertex2f(220, 285);
    glEnd();

    // Main building block
    glColor3f(0.15f, 0.15f, 0.15f); // Modern dark grey
    glBegin(GL_POLYGON);
    glVertex2f(240, 285);
    glVertex2f(560, 285);
    glVertex2f(560, 385);
    glVertex2f(240, 385);
    glEnd();

    // Bigger window 1 (lower position)
    glColor3f(0.86f, 0.86f, 0.8f);
    glBegin(GL_POLYGON);
    glVertex2f(260, 355);  // Left
    glVertex2f(320, 355);  // Right
    glVertex2f(320, 315);  // Bottom right
    glVertex2f(260, 315);  // Bottom left
    glEnd();

    // Bigger window 2 (lower position)
    glBegin(GL_POLYGON);
    glVertex2f(480, 355);
    glVertex2f(540, 355);
    glVertex2f(540, 315);
    glVertex2f(480, 315);
    glEnd();

    // Entrance door
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_POLYGON);
    glVertex2f(360, 285);
    glVertex2f(440, 285);
    glVertex2f(440, 365);
    glVertex2f(360, 365);
    glEnd();

    // Door mid-line
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_LINES);
    glVertex2f(400, 285);
    glVertex2f(400, 365);
    glEnd();

    // Roof top slab
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_POLYGON);
    glVertex2f(235, 385);
    glVertex2f(565, 385);
    glVertex2f(565, 395);
    glVertex2f(235, 395);
    glEnd();

    // Station name boar
    glColor3f(0.0f, 0.2f, 0.4f);
    glBegin(GL_POLYGON);
    glVertex2f(300, 405);
    glVertex2f(500, 405);
    glVertex2f(500, 425);
    glVertex2f(300, 425);
    glEnd();

    // Station name text
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(315, 407);
    const char* stationName = "HILLSIDE STATION";
    for (int i = 0; stationName[i] != '\0'; ++i)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, stationName[i]);
}


void drawHouse_A(float x, float y) {
    // Base
    glColor3f(0.1f, 0.1f, 0.4f); // Blue base
    glBegin(GL_POLYGON);
    glVertex2f(x - 5, y - 10);
    glVertex2f(x + 105, y - 10);
    glVertex2f(x + 100, y);
    glVertex2f(x, y);
    glEnd();

    // Main Body
    glColor3f(0.7f, 0.7f, 0.75f); // Light gray
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 100, y);
    glVertex2f(x + 100, y + 60);
    glVertex2f(x, y + 60);
    glEnd();

    // Roof
    glColor3f(0.95f, 0.85f, 0.4f); // Darker gray
    glBegin(GL_POLYGON);
    glVertex2f(x - 10, y + 60);
    glVertex2f(x + 110, y + 60);
    glVertex2f(x + 100, y + 80);
    glVertex2f(x, y + 80);
    glEnd();

    // Door
    glColor3f(0.5f, 0.3f, 0.1f); // Brown door
    glBegin(GL_POLYGON);
    glVertex2f(x + 40, y);
    glVertex2f(x + 60, y);
    glVertex2f(x + 60, y + 35);
    glVertex2f(x + 40, y + 35);
    glEnd();

    // Windows
    glColor3f(0.6f, 0.85f, 1.0f); // Blue-tinted windows
    glBegin(GL_POLYGON);
    glVertex2f(x + 10, y + 35);
    glVertex2f(x + 30, y + 35);
    glVertex2f(x + 30, y + 55);
    glVertex2f(x + 10, y + 55);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(x + 70, y + 35);
    glVertex2f(x + 90, y + 35);
    glVertex2f(x + 90, y + 55);
    glVertex2f(x + 70, y + 55);
    glEnd();
}


void drawFence_A(float startX, float endX, float baseY) {
    float postWidth = 5.0f;
    float postHeight = 30.0f;
    float spacing = 15.0f;

    glColor3f(0.6f, 0.4f, 0.2f); // Wooden brown

    // Draw vertical posts
    for (float x = startX; x <= endX; x += spacing) {
        glBegin(GL_POLYGON);
        glVertex2f(x, baseY);
        glVertex2f(x + postWidth, baseY);
        glVertex2f(x + postWidth, baseY + postHeight);
        glVertex2f(x, baseY + postHeight);
        glEnd();
    }

    // Draw two horizontal rails
    glBegin(GL_QUADS);
    glVertex2f(startX, baseY + 10);
    glVertex2f(endX, baseY + 10);
    glVertex2f(endX, baseY + 13);
    glVertex2f(startX, baseY + 13);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(startX, baseY + 22);
    glVertex2f(endX, baseY + 22);
    glVertex2f(endX, baseY + 25);
    glVertex2f(startX, baseY + 25);
    glEnd();
}


void drawGrass_A() {
    if (isDay)
        glColor3f(0.15f, 0.5f, 0.15f);  // Daytime bright green
    else
        glColor3f(0.05f, 0.2f, 0.05f);  // Nighttime dark green

    glBegin(GL_POLYGON);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 300);
    glVertex2f(0, 300);
    glEnd();
}


void drawBench_A(float x, float y, float scale = 1.0f) {
    // Bench seat (main plank)
    glColor3f(0.55f, 0.27f, 0.07f); // Brown wood color
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 40 * scale, y);
    glVertex2f(x + 40 * scale, y + 5 * scale);
    glVertex2f(x, y + 5 * scale);
    glEnd();

    // Bench back
    glBegin(GL_POLYGON);
    glVertex2f(x, y + 5 * scale);
    glVertex2f(x + 40 * scale, y + 5 * scale);
    glVertex2f(x + 40 * scale, y + 15 * scale);
    glVertex2f(x, y + 15 * scale);
    glEnd();

    // Bench legs (left)
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 5 * scale, y);
    glVertex2f(x + 5 * scale, y - 10 * scale);
    glVertex2f(x, y - 10 * scale);
    glEnd();

    // Bench legs (right)
    glBegin(GL_POLYGON);
    glVertex2f(x + 35 * scale, y);
    glVertex2f(x + 40 * scale, y);
    glVertex2f(x + 40 * scale, y - 10 * scale);
    glVertex2f(x + 35 * scale, y - 10 * scale);
    glEnd();
}


void drawTree_A() {
    // Tree base (brown rectangle)
    glColor3f(0.55f, 0.27f, 0.07f); // Brown
    glBegin(GL_QUADS);
    glVertex2f(855.5f, 228.5f);    // C
    glVertex2f(868.5f, 228.5f);    // D
    glVertex2f(868.5f, 263.5f);    // E
    glVertex2f(855.5f, 263.5f);    // F
    glEnd();

    // Lower triangle leaves (dark green)
    glColor3f(0.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(827.0f, 263.5f);    // G
    glVertex2f(894.0f, 263.5f);    // H
    glVertex2f(862.0f, 311.5f);    // I
    glEnd();

    // Middle triangle leaves (green)
    glBegin(GL_TRIANGLES);
    glVertex2f(834.0f, 287.5f);    // J
    glVertex2f(890.0f, 287.5f);    // K
    glVertex2f(862.0f, 335.5f);    // L
    glEnd();

    // Top triangle leaves (light green)
    glColor3f(0.0f, 0.6f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(841.0f, 311.5f);    // M
    glVertex2f(883.0f, 311.5f);    // N
    glVertex2f(862.0f, 359.5f);    // O
    glEnd();
}


void drawRoad_A() {
    // Road base
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 80);
    glVertex2f(1000, 80);
    glVertex2f(1000, 170);
    glVertex2f(0, 170);
    glEnd();

    // Lane markings (white dashed lines)
    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(3);
    for (int i = 0; i < 1000; i += 80) {
        glBegin(GL_LINES);
        glVertex2f(i, 125);      // start of dash (middle of road)
        glVertex2f(i + 40, 125); // end of dash
        glEnd();
    }
}

void drawStars_A() {
    if (isDay) return;

    glColor3f(1.0f, 1.0f, 1.0f);  // White stars
    glPointSize(2.0f);
    glBegin(GL_POINTS);

    int starPositions[][2] = {
        {100, 550}, {150, 530}, {200, 580}, {250, 520}, {300, 560},
        {350, 545}, {400, 575}, {450, 510}, {500, 590}, {550, 525},
        {600, 570}, {650, 535}, {700, 580}, {750, 520}, {800, 550},
        {850, 530}, {900, 580}, {950, 540}, {990, 560}
    };

    for (auto& star : starPositions) {
        glVertex2i(star[0], star[1]);
    }

    glEnd();
}

void drawMoon_A() {
    if (isDay) return;

    glColor3f(0.95f, 0.95f, 0.85f);
    drawCircle(300, 500, 25);  // Position and radius
}

//  street lights along the road
void drawStreetLights_A() {
    for (int i = 100; i < 900; i += 150) {
        // Pole
        glColor3f(0.3f, 0.3f, 0.3f); // Dark gray
        glBegin(GL_POLYGON);
        glVertex2f(i, 170);
        glVertex2f(i + 5, 170);
        glVertex2f(i + 5, 220);
        glVertex2f(i, 220);
        glEnd();

        // Lamp head
        glColor3f(0.7f, 0.7f, 0.7f); // Light gray
        glBegin(GL_POLYGON);
        glVertex2f(i - 5, 220);
        glVertex2f(i + 10, 220);
        glVertex2f(i + 10, 230);
        glVertex2f(i - 5, 230);
        glEnd();

        // Light (only visible at night)
        if (!isDay) {
            glColor3f(1.0f, 1.0f, 0.8f); // Yellowish white
            glBegin(GL_TRIANGLES);
            glVertex2f(i - 5, 220);
            glVertex2f(i + 10, 220);
            glVertex2f(i + 2.5, 190);
            glEnd();
        }
    }
}


// Clock & Building
void drawClock_A(float cx, float cy, float radius) {
    glColor3f(1.0, 1.0, 1.0);
    drawCircle(cx, cy, radius);

    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= 100; ++i) {
        float theta = 2.0f * 3.1416f * i / 100;
        float x = radius * cos(theta);
        float y = radius * sin(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();

    // Hour hand
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(cx, cy);
    glVertex2f(cx + 0.5 * radius * cos(hourAngle), cy + 0.5 * radius * sin(hourAngle));
    glEnd();

    // Minute hand
    glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(cx, cy);
    glVertex2f(cx + 0.75 * radius * cos(minuteAngle), cy + 0.75 * radius * sin(minuteAngle));
    glEnd();

    glLineWidth(1);
}

void drawClockTower_A() {
    // Tower base
    glColor3f(0.25f, 0.28f, 0.32f);
    glBegin(GL_POLYGON);
    glVertex2f(580, 275);
    glVertex2f(610, 275);
    glVertex2f(610, 405);
    glVertex2f(580, 405);
    glEnd();

    // Clock housing
    glColor3f(0.6f, 0.65f, 0.7f);
    glBegin(GL_POLYGON);
    glVertex2f(570, 405);
    glVertex2f(620, 405);
    glVertex2f(620, 445);
    glVertex2f(570, 445);
    glEnd();

    // Roof
    glColor3f(0.1f, 0.1f, 0.3f);
    glBegin(GL_TRIANGLES);
    glVertex2f(560, 445);
    glVertex2f(630, 445);
    glVertex2f(595, 475);
    glEnd();

    // Clock face
    drawClock_A(595, 425, 15);
}



void drawCar_A() {
     float x = carX;
    float y = carY;
    // Car body
    glColor3f(0.8f, 0.1f, 0.1f);  // Red
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 80, y);
    glVertex2f(x + 80, y + 30);
    glVertex2f(x, y + 30);
    glEnd();

    // Roof
    glColor3f(0.8f, 0.1f, 0.1f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 15, y + 30);
    glVertex2f(x + 65, y + 30);
    glVertex2f(x + 55, y + 50);
    glVertex2f(x + 25, y + 50);
    glEnd();

    // Windows
    glColor3f(0.6f, 0.8f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 20, y + 35);
    glVertex2f(x + 40, y + 35);
    glVertex2f(x + 40, y + 45);
    glVertex2f(x + 20, y + 45);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(x + 45, y + 35);
    glVertex2f(x + 60, y + 35);
    glVertex2f(x + 60, y + 45);
    glVertex2f(x + 45, y + 45);
    glEnd();

    // Wheels
    glColor3f(0, 0, 0);
    drawCircle(x + 20, y, 10);
    drawCircle(x + 60, y, 10);
}

void drawCar2_A() {
    float x = Car2X;
    float y = carY;

    // Car body - blue
    glColor3f(0.1f, 0.1f, 0.8f);  // Blue
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 80, y);
    glVertex2f(x + 80, y + 30);
    glVertex2f(x, y + 30);
    glEnd();

    // Roof - blue
    glColor3f(0.1f, 0.1f, 0.7f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 15, y + 30);
    glVertex2f(x + 65, y + 30);
    glVertex2f(x + 55, y + 50);
    glVertex2f(x + 25, y + 50);
    glEnd();

    // Windows - light blue
    glColor3f(0.6f, 0.8f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 20, y + 35);
    glVertex2f(x + 40, y + 35);
    glVertex2f(x + 40, y + 45);
    glVertex2f(x + 20, y + 45);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(x + 45, y + 35);
    glVertex2f(x + 60, y + 35);
    glVertex2f(x + 60, y + 45);
    glVertex2f(x + 45, y + 45);
    glEnd();

    // Wheels
    glColor3f(0, 0, 0);
    drawCircle(x + 20, y, 10);
    drawCircle(x + 60, y, 10);
}

void drawWindmill_A() {
    float x = 175.0f;  // Position
    float y = 300.0f;  // Base of windmill at ground level

    // Tower (simple rectangle)
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 10, y);
    glVertex2f(x + 10, y);
    glVertex2f(x + 10, y + 100);
    glVertex2f(x - 10, y + 100);
    glEnd();

    // Hub (center of blades)
    glColor3f(0.4f, 0.4f, 0.4f);
    drawCircle(x, y + 100, 5);

    // Rotating Blades (4 blades)
    glPushMatrix();
    glTranslatef(x, y + 100, 0);
    glRotatef(windmill_angle, 0, 0, 1);

    glColor3f(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 4; i++) {
        glBegin(GL_POLYGON);
        glVertex2f(0, 0);
        glVertex2f(40, 5);
        glVertex2f(60, 0);
        glVertex2f(40, -5);
        glEnd();
        glRotatef(90, 0, 0, 1); // Rotate 90 degrees for next blade
    }
    glPopMatrix();
}

void drawCloud_A(float cx, float cy) {
    glColor3f(1.0f, 1.0f, 1.0f);  // White cloud

    //multiple overlapping circles to form a cloud shape
    drawCircle(cx, cy, 20);
    drawCircle(cx + 25, cy + 10, 20);
    drawCircle(cx + 50, cy, 20);
    drawCircle(cx + 25, cy - 10, 20);
}


void drawSun_A() {
    if (!isDay) return;
    glColor3f(1.0f, 0.9f, 0.0f);
    drawCircle(800, sunY, 30);
}

// Main Display
void display() {
    if (isDay)
        glClearColor(0.53f, 0.81f, 0.98f, 1.0f);
    else
        glClearColor(0.0f, 0.0f, 0.1f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT);

    if (isDay)
    {
    drawCloud_A(cloudX1, 520);
    drawCloud_A(cloudX2, 560);
    drawCloud_A(cloudX3, 530);
    }

    drawSun_A();
    drawMountains_A();

    drawGrass_A();
    drawplatform_A();
    drawRoad_A();



    // Grass below station/train
    drawRailwayTrack_A();

    drawBench_A(50, 285, 0.8f);
    drawBench_A(100, 285, 0.8f);
    drawBench_A(150, 285, 0.8f);

    // benches above the road
    drawBench_A(160, 180, 0.7f);
    drawBench_A(310, 180, 0.7f);
    drawBench_A(460, 180, 0.7f);
    drawBench_A(610, 180, 0.7f);
    drawBench_A(760, 180, 0.7f);
    drawStars_A();
    drawMoon_A();
    drawStation_A();
    drawStreetLights_A();      // street lights along road
    drawClockTower_A();
    drawWindmill_A();
    glPushMatrix();
    glTranslatef(-120.0f, 0.0f, 0.0f);  // Adjust position as needed
    drawWindmill_A();
    glPopMatrix();
    drawTrain_A();
    drawTree_A();
    drawStreetLights_A();

    // Draw second tree using translation
    glPushMatrix();
    glTranslatef(50.0f, 0.0f, 0.0f);

    drawTree_A();
    glPopMatrix();

    // Draw third tree using translation
    glPushMatrix();
    glTranslatef(100.0f, 0.0f, 0.0f);
    drawTree_A();
    glPopMatrix();
    drawCar_A();
    drawCar2_A();
    drawFence_A(0, 1000, 50);
    drawHouse_A(50, 20); // 1st house
    drawHouse_A(200, 20); // 2nd house

    glutSwapBuffers();
}

// Animation Update A
void update(int value) {
     if (trainMoving) {
        trainX += 1;
        if (trainX > 1000) trainX = -550;
    }

    cloudX1 += 0.5f;
    cloudX2 += 0.7f;
    cloudX3 += 0.6f;

    // Reset when  width 1000)
    if (cloudX1 > 1100) cloudX1 = -150;

    if (cloudX2 > 1100) cloudX2 = -150;
    if (cloudX3 > 1100) cloudX3 = -150;


    carX += 2;  // Move car faster than train
    if (carX > 1000) carX = -100;  // Reset once off screen

    Car2X += 2;
    if (Car2X > 1400) Car2X = -700;



    //clockhand
    minuteAngle -= 0.01f;
    hourAngle -= 0.0015f;

    //sun rise
    if (sunRising && sunY < 500.0f) {
        sunY += 0.5f;
        if (sunY >= 500.0f) sunRising = false;
    }

    windmill_angle += 2.0f;
    if (windmill_angle >= 360.0f)
    windmill_angle -= 360.0f;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// Reshape
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1000, 0, 600);
    glMatrixMode(GL_MODELVIEW);
}

void handleKeypress(unsigned char key, int x, int y) {
    if (key == 'D' || key == 'd') {
        if (!isDay) {
            isDay = true;
            sunRising = true;
        }
    }
    if (key == 'N' || key == 'n') {
        isDay = false;
        sunRising = false;
        sunY = 300.0f;
    }
}


void handleMouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if (button == GLUT_LEFT_BUTTON) {
            trainMoving = false; // Stop train
        }
        if (button == GLUT_RIGHT_BUTTON) {
            trainMoving = true; // Start train
        }
    }
}

// Main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 500);
    glutCreateWindow("Train Overlapping Station Scene");

    glClearColor(0.53, 0.81, 0.98, 1.0); // Sky blue

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);

    glutTimerFunc(25, update, 0);

    glutMainLoop();
    return 0;
}

