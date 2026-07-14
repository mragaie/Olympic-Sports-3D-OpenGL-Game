#define GL_SILENCE_DEPRECATION
#include <iostream>
#include <GLUT/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <random>

float humanX = 0.0;
float humanY = 0.4;
float humanZ = -0.5;
bool isCameraMode = true;
bool gameStarted = false;
bool gameEnd = false;
bool gameOver = false;
int startTime = 0;
float wallRed = 1;
float wallGreen = 1;
float wallBlue = 1;
float ringScale = 0.15f;
bool ringScalebol = false;
bool ringAction = false;
int rotateMini = 0;
bool rotateMinibol = false;
float speakerAction = 0;
bool speakerActionbol = false;
bool speakerActionkey = false;
float dummyrotation = -30;
bool dummyrotationbol = false;
bool dummyAction = false;
float clockrotate = 0;
bool clockAction = false;
float benchcolor = 0;
bool benchbol = false;
float trophyY = 0.8;
bool trohpybol = false;
bool disappear = false;
int gametime = 0;
int humanrotation = 0;
bool micbol = false;
float micred = 0.2;
float micgreen = 0.2;
float micblue = 0.2;

//#include <cmath> // For trigonometric functions

#define GLUT_KEY_ESCAPE 27
#define DEG2RAD(a) (a * 0.0174532925)

class Vector3f {
public:
    float x, y, z;

    Vector3f(float _x = 0.0f, float _y = 0.0f, float _z = 0.0f) : x(_x), y(_y), z(_z) {}

    Vector3f operator+(const Vector3f &v) const {
        return Vector3f(x + v.x, y + v.y, z + v.z);
    }

    Vector3f operator-(const Vector3f &v) const {
        return Vector3f(x - v.x, y - v.y, z - v.z);
    }

    Vector3f operator*(float n) const {
        return Vector3f(x * n, y * n, z * n);
    }

    Vector3f operator/(float n) const {
        return Vector3f(x / n, y / n, z / n);
    }

    Vector3f unit() const {
        float magnitude = sqrt(x * x + y * y + z * z);
        return *this / magnitude;
    }

    Vector3f cross(const Vector3f &v) const {
        return Vector3f(
            y * v.z - z * v.y,
            z * v.x - x * v.z,
            x * v.y - y * v.x
        );
    }
};

class Camera {
public:
    Vector3f eye, center, up;

    Camera(float eyeX = 1.0f, float eyeY = 1.0f, float eyeZ = 1.0f, float centerX = 0.0f, float centerY = 0.0f, float centerZ = 0.0f, float upX = 0.0f, float upY = 1.0f, float upZ = 0.0f)
        : eye(eyeX, eyeY, eyeZ), center(centerX, centerY, centerZ), up(upX, upY, upZ) {}

    void moveX(float d) {
        Vector3f right = up.cross(center - eye).unit();
        eye = eye + right * d;
        center = center + right * d;
    }

    void moveY(float d) {
        eye = eye + up.unit() * d;
        center = center + up.unit() * d;
    }

    void moveZ(float d) {
        Vector3f view = (center - eye).unit();
        eye = eye + view * d;
        center = center + view * d;
    }

    void rotateX(float a) {
        Vector3f view = (center - eye).unit();
        Vector3f right = up.cross(view).unit();
        view = view * cos(DEG2RAD(a)) + up * sin(DEG2RAD(a));
        up = view.cross(right).unit();
        center = eye + view;
    }

    void rotateY(float a) {
        Vector3f view = (center - eye).unit();
        Vector3f right = up.cross(view).unit();
        view = view * cos(DEG2RAD(a)) + right * sin(DEG2RAD(a));
        right = view.cross(up).unit();
        center = eye + view;
    }

    void look() const {
        gluLookAt(
            eye.x, eye.y, eye.z,
            center.x, center.y, center.z,
            up.x, up.y, up.z
        );
    }
    
    void setFrontView() {
        eye = Vector3f(0, 2, 2); // Position in front of the player
        center = Vector3f(0, 0, 0);     // Look directly at the player
        up = Vector3f(0.0f, 1.0f, 0.0f);                 // Keep the up direction vertical
    }

    void setTopView() {
        eye = Vector3f(0, 2, 0); // Position above the player
        center = Vector3f(0, 0, 0);     // Look directly at the player
        up = Vector3f(0.0f, 0.0f, 1.0f);                // Set up direction pointing towards -Z
    }

    void setSideView() {
        eye = Vector3f(2, 2, 0); // Position to the side of the player
        center = Vector3f(0, 0, 0);     // Look directly at the player
        up = Vector3f(0.0f, 1.0f, 0.0f);                 // Keep the up direction vertical
    }
    
};

Camera camera;


void drawHead(float x, float y, float z) {
    glPushMatrix();
    glTranslated(x, y + 0.3, z); // Position for head with humanZ
    glutSolidSphere(0.05, 10, 10); // Head (sphere)

    // Nose (cone)
    glPushMatrix();
    glTranslated(0.0, 0.0, 0.05); // Position the nose on the front of the head
    glRotated(-90, 1.0, 0.0, 0.0); // Rotate to point outward
    glutSolidCone(0.01, 0.03, 10, 10); // Small cone for nose
    glPopMatrix();

    // Mouth (oval)
    glPushMatrix();
    glTranslated(0.0, -0.02, 0.045); // Position under the nose
    glScaled(1.0, 0.5, 0.5); // Scale to create oval shape
    glutSolidSphere(0.01, 10, 10); // Mouth (scaled sphere)
    glPopMatrix();

    // Eyes
    glPushMatrix();
    glTranslated(-0.015, 0.01, 0.048); // Left eye
    glutSolidSphere(0.005, 10, 10);
    glTranslated(0.03, 0.0, 0.0); // Right eye
    glutSolidSphere(0.005, 10, 10);
    glPopMatrix();

    // Hair (half cone)
    glPushMatrix();
        glTranslated(0.0, -0.01, 0.0); // Position hair slightly above the head
        glColor3f(0.2f, 0.1f, 0.0f); // Dark brown color for hair
        glScaled(1.3, 1.4, 1.3); // Scale to make hair slightly larger than the head
        glRotated(180, 1.0, 0.0, 0.0); // Rotate 180 degrees to make a half-sphere

        // Now cut the sphere in half to create the half-sphere effect
        // A simple way is to only draw the top half by adjusting the draw parameters
        glEnable(GL_CLIP_PLANE0); // Enable clipping
        GLdouble plane[] = {0.0, -0.03, 0.06, 0.0}; // Clip above the xz plane
        glClipPlane(GL_CLIP_PLANE0, plane);

        glutSolidSphere(0.05, 10, 10); // Draw the sphere (half will be clipped)
        glDisable(GL_CLIP_PLANE0); // Disable clipping

        glPopMatrix();


    glPopMatrix();
}



void drawBody(float x, float y, float z) {
    glPushMatrix();
    glTranslated(x, y + 0.1, z); // Position for body with humanZ
    glScaled(0.1, 0.2, 0.1); // Scale for body
    glutSolidCube(1.0); // Body (cube)
    glPopMatrix();
}

void drawArm(float x, float y, float z, double angle, double translateX) {
    glPushMatrix();
    glTranslated(x + translateX, y + 0.1, z); // Arm position with humanZ
    glRotated(angle, 0.0, 0.0, 1.0); // Rotate arm
    glScaled(0.03, 0.2, 0.03); // Scale for arm
    glutSolidCube(1.0); // Arm (cube)
    glPopMatrix();
}

void drawLeg(double angle, double translateX, float x, float y, float z) {
    glPushMatrix();
    glTranslated(x + translateX, y - 0.1, z); // Leg position with humanZ
    glRotated(angle, 0.0, 0.0, 1.0); // Rotate leg
    glScaled(0.05, 0.2, 0.05); // Scale for leg
    glutSolidCube(1.0); // Leg (cube)

    // Large, downward-facing rounded shoe
    glPushMatrix();
    glTranslated(0.0, -0.82, 0.0); // Position the shoe directly below the leg
    glRotated(90.0, 0.0, 1.0, 0.0);
    glScaled(2.5, 1.5, 2.0);
    glutSolidSphere(0.17, 20, 20); // Large half-sphere as shoe
    glPopMatrix();

    glPopMatrix();
}


void drawTennisRacket(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);

    // Handle of the racket
    glPushMatrix();
                    // Rotate to align vertically
    glTranslatef(0.0f, -0.12f, 0.0f);       // Position handle below the frame
    glRotatef(90, 1, 0, 0);
    GLUquadric *handle = gluNewQuadric();
    gluCylinder(handle, 0.013f, 0.013f, 0.15f, 20, 20);  // Cylinder for the handle
    gluDeleteQuadric(handle);
    glPopMatrix();

    // Frame of the racket (oval-like torus)
    glPushMatrix();
    glTranslatef(0.0f, -0.04f, 0.0f);
    glScalef(1.0f, 1.7f, 1.0f);
    glutSolidTorus(0.007, 0.05, 20, 20);    // Torus as the racket frame
    glPopMatrix();

    // Net of the racket
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, 0.0f);       // Move to the center of the frame

    // Draw vertical lines for the net
    for (float i = -0.04f; i <= 0.04f; i += 0.02f) {
        glBegin(GL_LINES);
        glVertex3f(i, -0.25f, 0.0f);
        glVertex3f(i, -0.12f, 0.0f);
        glEnd();
    }

    // Draw horizontal lines for the net
    for (float j = -0.25f; j <= -0.13f; j += 0.02f) {
        glBegin(GL_LINES);
        glVertex3f(-0.05f, j, 0.0f);
        glVertex3f(0.05f, j, 0.0f);
        glEnd();
    }
    glPopMatrix();

    glPopMatrix();
}


void drawArm2(float x, float y, float z, float armRotationAngle) {
    glPushMatrix();

    // Position and rotate the entire arm at (x, y, z) with a fixed angle
    glTranslatef(x, y, z);
    glRotatef(armRotationAngle, 0, 1, 0); // Rotate the whole arm around the z-axis
    glRotatef(-30, 0, 0, 1);

    // Upper arm
    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 0.0f);       // Move to upper arm starting point
    glRotatef(0, 0, 0, 1);               // Slight angle for the upper arm
    glTranslatef(0.05f, 0.0f, 0.0f);      // Offset to position the cuboid correctly
    glScalef(0.1f, 0.03f, 0.03f);         // Scale to form a rectangular upper arm
    glutSolidCube(1.0);
    glPopMatrix();

    // Forearm
    glPushMatrix();
    glTranslatef(0.1f, 0.1f, 0.0f);       // Move to the elbow (start of forearm)
    glRotatef(30, 0, 0, 1);               // Angle for the forearm
    glTranslatef(0.05f, 0.0f, 0.0f);      // Offset to position the cuboid correctly
    glScalef(0.1f, 0.03f, 0.03f);         // Scale to form a rectangular forearm
    glutSolidCube(1.0);
    glPopMatrix();
    
    drawTennisRacket(0.2f, 0.4f, 0.0f);

    glPopMatrix();
}

void drawHuman() {
    glPushMatrix();
    int rotationAngle = 0;
    if (humanrotation == 1) rotationAngle = 180;
    if (humanrotation == 2) rotationAngle = -90;
    if (humanrotation == 3) rotationAngle = 90;
    // Apply rotation around the Y-axis (or change the axis as desired)
    glTranslatef(humanX, humanY, humanZ); // Move to the human's position
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f); // Rotate around the Y-axis
    glTranslatef(-humanX, -humanY, -humanZ); // Move back to the origin
    
    // Draw the human components
    drawHead(humanX, humanY, humanZ);
    drawBody(humanX, humanY, humanZ);
    drawArm2(humanX, humanY + 0.1, humanZ, -30);
    drawArm(humanX, humanY, humanZ, -20, -0.1f);
    drawLeg(10, 0.04, humanX, humanY, humanZ);  // Right leg
    drawLeg(-10, -0.04, humanX, humanY, humanZ); // Left leg
    
    glPopMatrix();
}


void drawPlayer2() {
    glPushMatrix();
    glRotatef(180, 0, 1, 0);
    drawHead(-0.0f, humanY, -1.2f);
    drawBody(-0.0f, humanY, -1.2f);
    drawArm(-0.0f, humanY, -1.2f, -20, -0.1f);
    drawArm2(-0.0f, humanY + 0.1, -1.2f, dummyrotation);   // Right arm at 30 degrees
    drawLeg(10, 0.04, -0.0f, humanY, -1.2f);  // Right leg at 10 degrees with shoe
    drawLeg(-10, -0.04, -0.0f, humanY, -1.2f); // Left leg at -10 degrees with shoe
    glPopMatrix();
}


void drawButton() {
    // Save the current projection matrix
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 1, 0, 1); // Set up an orthographic projection covering the [0,1] range for both axes

    glDisable(GL_LIGHTING);
    // Switch to modelview matrix and disable depth testing so the button always appears on top
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);

    // Set button color based on mode
    if (isCameraMode) glColor3f(0.7f, 0.7f, 0.7f); // Green for "Camera" mode
    else glColor3f(0.3f, 0.3f, 0.9f); // Red for "Player" mode

    // Draw button as a rectangle on the screen
    glBegin(GL_QUADS);
    glVertex2f(0.7f, 0.9f);
    glVertex2f(0.9f, 0.9f);
    glVertex2f(0.9f, 1.0f);
    glVertex2f(0.7f, 1.0f);
    glEnd();

    // Draw button text
    glColor3f(1.0f, 1.0f, 1.0f); // White text
    glRasterPos2f(0.73f, 0.95f);
    const char* label = isCameraMode ? "Camera" : "Player";
    for (const char* c = label; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    // Restore previous projection and modelview matrices
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void drawGameTimeBox(){
    // Save the current projection matrix
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 1, 0, 1); // Set up an orthographic projection covering the [0,1] range for both axes

    // Switch to modelview matrix and disable depth testing so the box always appears on top
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    
    glDisable(GL_LIGHTING);

    // Set color for the game time box
    glColor3f(0.7f, 0.7f, 0.7f); // Blue box for the game time

    // Draw box as a rectangle on the screen
    glBegin(GL_QUADS);
    glVertex2f(0.05f, 0.9f);
    glVertex2f(0.25f, 0.9f);
    glVertex2f(0.25f, 1.0f);
    glVertex2f(0.05f, 1.0f);
    glEnd();

    // Draw game time text
    glColor3f(1.0f, 1.0f, 1.0f); // White text
    glRasterPos2f(0.08f, 0.95f);
    std::string timeText = "Time: " + std::to_string(60 - gametime);
    for (const char& c : timeText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    glEnable(GL_LIGHTING);
    // Restore previous projection and modelview matrices
    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}


void drawRing(float x, float y, float z, float size, float r, float g, float b) {
    glColor3f(r, g, b); // Set the color for the ring

    glPushMatrix();
    glTranslated(z, y, x); // Position the ring in 3D space
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glutSolidTorus(0.03, size, 30, 30); // Draw the torus with specified radius and size
    glPopMatrix();
}

// Function to draw the cylinder (stand for the board)
void drawCylinder(float x, float y, float z, float height, float radius) {
    glColor3f(0.6f, 0.3f, 0.1f); // Set a wood-like color for the cylinder (pole)

    glPushMatrix();
    glTranslated(x, y, z); // Position the cylinder at the given coordinates
    glRotated(90.0, 1.0, 0.0, 0.0); // Rotate to make it stand upright
    gluCylinder(gluNewQuadric(), radius, radius, height, 30, 30); // Draw the cylinder
    glPopMatrix();
}

// Function to draw the board (poster) with two cylinders
void drawBoard() {
    // Draw the board (poster)
    glColor3f(0.8f, 0.8f, 0.8f); // Set a light color for the board

    glPushMatrix();
    glTranslated(-2.7f, 2.0f, 0.0f); // Position the board slightly behind the rings (swapped X and Z)
    glScaled(0.1f, 1.0f, 1.6f); // Make the board wider and thinner
    glutSolidCube(1.0f); // Draw the cube representing the board
    glPopMatrix();

    // Draw the two cylinders that act as supports for the board
    // Left cylinder (positioned along the Z-axis)
    drawCylinder(-2.7f, 1.6, -0.75f, 1.6f, 0.05f); // Cylinder on the left side
    // Right cylinder (positioned along the Z-axis)
    drawCylinder(-2.7f, 1.6, 0.75f, 1.6f, 0.05f); // Cylinder on the right side
}

// Function to draw the Olympic Rings
void drawOlympicRings() {
    // Define the colors for the rings: blue, yellow, black, green, red
    float colors[5][3] = {
        {0.0f, 0.0f, 1.0f},   // Blue
        {1.0f, 1.0f, 0.0f},   // Yellow
        {0.0f, 0.0f, 0.0f},   // Black
        {0.0f, 1.0f, 0.0f},   // Green
        {1.0f, 0.0f, 0.0f}    // Red
    };

    // Ring size (radius of the torus)
    float ringSize = ringScale;

    // Positioning and drawing the rings (arranged in 2 rows)
    float xOffset = 0.0f;
    float yOffset = 2.0f;
    float zOffset = -2.6f;
    
    // Top row of rings (blue, black, red)
    drawRing(xOffset - 0.2f, yOffset+0.1f, zOffset, ringSize, colors[0][0], colors[0][1], colors[0][2]); // Blue
    drawRing(xOffset, yOffset+0.1f, zOffset, ringSize, colors[2][0], colors[2][1], colors[2][2]); // Black
    drawRing(xOffset + 0.2f, yOffset+0.1f, zOffset, ringSize, colors[4][0], colors[4][1], colors[4][2]); // Red
    
    // Bottom row of rings (yellow, green)
    drawRing(xOffset - 0.1f, yOffset-0.1f, zOffset, ringSize, colors[1][0], colors[1][1], colors[1][2]); // Yellow
    drawRing(xOffset + 0.1f, yOffset-0.1f, zOffset, ringSize, colors[3][0], colors[3][1], colors[3][2]); // Green
}

void draw3DBorder() {
    // Fence height and width
    float fenceHeight = 0.5f;    // Height of the fence
    float fenceThickness = 0.2f; // Thickness of the fence walls (for 3D effect)
    float fenceDepth = 4.0f;     // Depth of the fence (extendable in the Z direction)
    float fenceLength = 4.0f;    // Length of the fence (extendable in the X direction)

    // Left side fence wall (cuboid)
    glColor3f(1.0f, 1.0f, 1.0f); // White color for fence
    glPushMatrix();
    glTranslated(-fenceLength / 2, fenceHeight / 2, 0.0f); // Position left wall
    glScaled(fenceThickness, fenceHeight, fenceDepth); // Set scale for 3D effect
    glutSolidCube(1.0f); // Draw the cuboid for left wall
    glPopMatrix();

    // Right side fence wall (cuboid)
    glPushMatrix();
    glTranslated(fenceLength / 2, fenceHeight / 2, 0.0f); // Position right wall
    glScaled(fenceThickness, fenceHeight, fenceDepth); // Set scale for 3D effect
    glutSolidCube(1.0f); // Draw the cuboid for right wall
    glPopMatrix();

    // Front side fence wall (cuboid)
    glPushMatrix();
    glTranslated(0.0f, fenceHeight / 2, -fenceDepth / 2); // Position front wall
    glScaled(fenceLength, fenceHeight, fenceThickness); // Set scale for 3D effect
    glutSolidCube(1.0f); // Draw the cuboid for front wall
    glPopMatrix();

    // Back side fence wall (cuboid)
    glPushMatrix();
    glTranslated(0.0f, fenceHeight / 2, fenceDepth / 2); // Position back wall
    glScaled(fenceLength, fenceHeight, fenceThickness); // Set scale for 3D effect
    glutSolidCube(1.0f); // Draw the cuboid for back wall
    glPopMatrix();
}

void draw3DBorder2() {
    // Fence dimensions
    float fenceHeight = 2.7f;
    float fenceThickness = 0.2f;
    float fenceDepth = 6.0f;
    float fenceLength = 6.0f;

    // Main fence walls
    // Left wall
    glColor3f(wallRed, wallGreen, wallBlue);
    glPushMatrix();
    glTranslated(-fenceLength / 2, fenceHeight / 2, 0.0f);
    glScaled(fenceThickness, fenceHeight, fenceDepth);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Right wall
    glPushMatrix();
    glTranslated(fenceLength / 2, fenceHeight / 2, 0.0f);
    glScaled(fenceThickness, fenceHeight, fenceDepth);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Front wall
    glPushMatrix();
    glTranslated(0.0f, fenceHeight / 2, -fenceDepth / 2);
    glScaled(fenceLength, fenceHeight, fenceThickness);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Back wall
    glPushMatrix();
    glTranslated(0.0f, fenceHeight / 2, fenceDepth / 2);
    glScaled(fenceLength, fenceHeight, fenceThickness);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Ceiling extensions

    // Left ceiling
    glPushMatrix();
    glTranslated(-fenceLength / 2, fenceHeight, 0.0f);
    glScaled(1, 0.1, 6);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Right ceiling
    glPushMatrix();
    glTranslated(fenceLength / 2, fenceHeight, 0.0f);
    glScaled(1, 0.1, 6);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Front ceiling
    glPushMatrix();
    glTranslated(0.0f, fenceHeight, -fenceDepth / 2);
    glScaled(6, 0.1, 1);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Back ceiling
    glPushMatrix();
    glTranslated(0.0f, fenceHeight, fenceDepth / 2);
    glScaled(6, 0.1, 1);
    glutSolidCube(1.0f);
    glPopMatrix();
}


void drawMiniHuman(float x, float y, float z, float headRadius, float bodyScaleX, float bodyScaleY, float bodyScaleZ, float r, float g, float b) {
    glPushMatrix();
    glTranslatef(x, y, z); // Set base position of the mini-human
    glRotatef(rotateMini, 0, 1, 0); // Rotate the entire mini-human around the Y-axis
    

    // Draw head (sphere)
    glPushMatrix();
    glTranslated(0, bodyScaleY / 2 + headRadius, 0); // Position the head above the body
    glColor3f(0.99, 0.9, 0.9); // Set color for head
    glutSolidSphere(headRadius, 10, 10); // Draw head
    glPopMatrix();

    // Draw body (scaled sphere to look like an oval)
    glPushMatrix();
    glColor3f(r * 0.7f, g * 0.7f, b * 0.7f); // Slightly darker color for body
    glScaled(bodyScaleX * 1.5f, bodyScaleY * 2.0f, bodyScaleZ * 1.5f); // Scale the body
    glutSolidSphere(0.3f, 10, 10); // Draw body
    glPopMatrix();

    // Draw inclined left arm
    glPushMatrix();
    glColor3f(r, g, b); // Set color for arms
    glTranslated(0, bodyScaleY / 2 - 0.05, 0); // Position left arm
    glRotatef(140, 0, 0, 1); // Slight rotation around Z-axis to incline the left arm
    glRotatef(90, 1, 0, 0); // Rotate cylinder to be horizontal
    glScaled(0.15f, 0.15f, 0.15f); // Scale to make it smaller
    GLUquadric* quad = gluNewQuadric();
    gluCylinder(quad, 0.1f, 0.1f, 1.0f, 30, 30); // Draw left arm
    gluDeleteQuadric(quad);
    // Cap the ends of the left arm
    glTranslated(0, 0, 0);
    glutSolidSphere(0.1f, 10, 10); // Cap one end
    glTranslated(0, 0, 1.0);
    glutSolidSphere(0.1f, 10, 10); // Cap the other end
    glPopMatrix();

    // Draw inclined right arm
    glPushMatrix();
    glColor3f(r, g, b); // Set color for arms
    glTranslated(0, bodyScaleY / 2 - 0.05, 0); // Position right arm
    glRotatef(-140, 0, 0, 1); // Slight rotation around Z-axis to incline the right arm
    glRotatef(90, 1, 0, 0); // Rotate cylinder to be horizontal
    glScaled(0.15f, 0.15f, 0.15f); // Scale to make it smaller
    quad = gluNewQuadric();
    gluCylinder(quad, 0.1f, 0.1f, 1.0f, 30, 30); // Draw right arm
    gluDeleteQuadric(quad);
    // Cap the ends of the right arm
    glTranslated(0, 0, 0);
    glutSolidSphere(0.1f, 10, 10); // Cap one end
    glTranslated(0, 0, 1.0);
    glutSolidSphere(0.1f, 10, 10); // Cap the other end
    glPopMatrix();

    glPopMatrix(); // End of mini-human transformations
}





void drawHumansAroundFence() {
    // Human parameters
    float headRadius = 0.04f; // Radius of the head sphere
    float bodyScaleX = 0.1f, bodyScaleY = 0.15f, bodyScaleZ = 0.1f; // Body scaling

    // Human color variations
    float colors[6][3] = {
        {1.0f, 0.0f, 0.0f}, // Red
        {0.0f, 1.0f, 0.0f}, // Green
        {0.0f, 0.0f, 1.0f}, // Blue
        {1.0f, 1.0f, 0.0f}, // Yellow
        {0.0f, 1.0f, 1.0f}, // Cyan
        {1.0f, 0.0f, 1.0f}  // Magenta
    };

    // Fence boundaries (to place humans around)
    float fenceLength = 4.2f;
    float fenceDepth = 4.5f;

    // Two rows of humans around the fence (2 rows)
    int numHumansPerRow = 15; // Number of humans in each row
    float humanSpacing = 0.28f; // Spacing between humans

    // Place humans along the front of the fence (row 1)
    for (int i = 0; i < numHumansPerRow; i++) {
        float x = -fenceLength / 2 + i * humanSpacing; // X position for human
        float z = -fenceDepth / 2; // Z position for human (front row)
        drawMiniHuman(x, 0.5f, z, headRadius, bodyScaleX, bodyScaleY, bodyScaleZ, colors[i % 6][0], colors[i % 6][1], colors[i % 6][2]);
    }

    // Place humans along the back of the fence (row 2)
    for (int i = 0; i < numHumansPerRow; i++) {
        float x = -fenceLength / 2 + i * humanSpacing; // X position for human
        float z = fenceDepth / 2; // Z position for human (back row)
        drawMiniHuman(x, 0.5f, z, headRadius, bodyScaleX, bodyScaleY, bodyScaleZ, colors[(i + 3) % 6][0], colors[(i + 3) % 6][1], colors[(i + 3) % 6][2]);
    }
}
void draw3DFloor() {
    // Floor dimensions
    float floorLength = 6.0f;    // Length in the X direction
    float floorDepth = 6.0f;     // Depth in the Z direction
    float floorThickness = 0.1f; // Thickness in the Y direction for a 3D effect

    // Set color for the floor (light gray)
    glColor3f(0.5f, 0.7f, 0.9f);

    // Draw the main floor as a scaled cube
    glPushMatrix();
    glTranslated(0.0f, floorThickness / 2, 0.0f); // Lift slightly to avoid Z-fighting
    glScaled(floorLength, floorThickness, floorDepth); // Scale for floor dimensions
    glutSolidCube(1.0f); // Draw the floor as a solid cube
    glPopMatrix();

    // Set color for the border lines (white)
    glColor3f(1.0f, 1.0f, 1.0f);

    // Border dimensions
    float borderWidth = 2.33f;    // Horizontal length of the border rectangle
    float borderHeight = 3.2f;   // Vertical length of the border rectangle
    float lineThickness = 0.05f; // Thickness of the border lines
    float lineY = floorThickness + 0.001f; // Slightly above the floor to avoid Z-fighting

    // Draw borders using quads for each line
    glBegin(GL_QUADS);

    // Top horizontal line
    glVertex3f(-borderWidth / 2, lineY, borderHeight / 2 + lineThickness);
    glVertex3f(borderWidth / 2, lineY, borderHeight / 2 + lineThickness);
    glVertex3f(borderWidth / 2, lineY, borderHeight / 2);
    glVertex3f(-borderWidth / 2, lineY, borderHeight / 2);

    // Bottom horizontal line
    glVertex3f(-borderWidth / 2, lineY, -borderHeight / 2 - lineThickness);
    glVertex3f(borderWidth / 2, lineY, -borderHeight / 2 - lineThickness);
    glVertex3f(borderWidth / 2, lineY, -borderHeight / 2);
    glVertex3f(-borderWidth / 2, lineY, -borderHeight / 2);
    
    glVertex3f(-borderWidth / 2, lineY, borderHeight / 2 + lineThickness - 0.7);
    glVertex3f(borderWidth / 2, lineY, borderHeight / 2 + lineThickness -0.7);
    glVertex3f(borderWidth / 2, lineY, borderHeight / 2 -0.7);
    glVertex3f(-borderWidth / 2, lineY, borderHeight / 2 -0.7);
    
    glVertex3f(-borderWidth / 2, lineY, -borderHeight / 2 - lineThickness + 0.7);
    glVertex3f(borderWidth / 2, lineY, -borderHeight / 2 - lineThickness + 0.7);
    glVertex3f(borderWidth / 2, lineY, -borderHeight / 2 + 0.7);
    glVertex3f(-borderWidth / 2, lineY, -borderHeight / 2 + 0.7);

    // Left vertical line
    glVertex3f(-borderWidth / 2 - lineThickness, lineY, -borderHeight / 2);
    glVertex3f(-borderWidth / 2 - lineThickness, lineY, borderHeight / 2);
    glVertex3f(-borderWidth / 2, lineY, borderHeight / 2);
    glVertex3f(-borderWidth / 2, lineY, -borderHeight / 2);

    // Right vertical line
    glVertex3f(borderWidth / 2 + lineThickness, lineY, -borderHeight / 2);
    glVertex3f(borderWidth / 2 + lineThickness, lineY, borderHeight / 2);
    glVertex3f(borderWidth / 2, lineY, borderHeight / 2);
    glVertex3f(borderWidth / 2, lineY, -borderHeight / 2);
    
    glVertex3f(0 - lineThickness, lineY, -borderHeight / 2 + 0.7);
    glVertex3f(0 - lineThickness, lineY, borderHeight / 2 - 0.7);
    glVertex3f(0, lineY, borderHeight / 2 - 0.7);
    glVertex3f(0, lineY, -borderHeight / 2 + 0.7);
    

    glEnd();
}


void drawTennisNet() {
    // Column (pole) dimensions
    float columnHeight = 0.5f; // Height of the column
    float columnRadius = 0.02f; // Radius of the column

    // Set color for the columns (gray)
    glColor3f(0.5f, 0.5f, 1.0f);

    // Left column (pole)
    glPushMatrix();
    glTranslated(-1.0f, columnHeight, 0.0f); // Position the left column
    glRotated(90, 1.0, 0.0, 0.0); // Rotate the column to stand upright
    gluCylinder(gluNewQuadric(), columnRadius, columnRadius, columnHeight, 30, 30); // Draw left column as a cylinder
    glPopMatrix();

    // Right column (pole)
    glPushMatrix();
    glTranslated(1.0f, columnHeight, 0.0f); // Position the right column
    glRotated(90, 1.0, 0.0, 0.0); // Rotate the column to stand upright
    gluCylinder(gluNewQuadric(), columnRadius, columnRadius, columnHeight, 30, 30); // Draw right column as a cylinder
    glPopMatrix();

    // Net (white cube for net, gray cube on top for support)

    // Draw the white part of the net (horizontal net)
    glPushMatrix();
    glColor3f(1.0f, 1.0f, 1.0f); // White color for the net
    glTranslated(0.0f, 0.3f, 0.0f); // Position the net horizontally between the poles
    glScaled(2.0f, 0.4f, 0.01f); // Scale the net (wider in X, much taller in Y, thinner in Z)
    glutSolidCube(1.0f); // Draw the net as a solid white cube
    glPopMatrix();

    // Draw the gray top part of the net (support beam)
    glPushMatrix();
    glColor3f(0.5f, 0.5f, 0.5f); // Gray color for the top support beam
    glTranslated(0.0f, 0.5f, 0.0f); // Position slightly above the white net
    glScaled(2.0f, 0.05f, 0.02f); // Scale to make the support beam thinner and tall
    glutSolidCube(1.0f); // Draw the gray support beam as a solid cube
    glPopMatrix();


}

void drawBench(float x, float y, float z) {
    // Draw the seat of the bench (a long horizontal cuboid)
    float benchLength = 1.0f;
    float benchHeight = 0.3f;
    float benchThickness = 0.1f;
    
    glPushMatrix();
    glColor3f(0.6f, 0.3f, benchcolor + 0.1f); // Brown color for the seat
    glTranslated(x, y + 0.1, z); // Position the seat
    glScaled(0.3, benchThickness, benchLength); // Scale for the bench seat
    glutSolidCube(1.0f); // Draw the cuboid for the seat
    glPopMatrix();

    // Draw the four legs of the bench (small cuboids)
    float legHeight = benchHeight / 2;
    float legWidth = 0.1f;

    // Front-left leg
    glPushMatrix();
    glColor3f(0.2f, 0.1f, benchcolor); // Brown color for the seat
    glTranslated(x + 0.1 , y, z + 0.4);
    glScaled(legWidth, legHeight, legWidth); // Scale for the leg
    glutSolidCube(1.0f); // Draw the cuboid for the front-left leg
    glPopMatrix();

    // Front-right leg
    glPushMatrix();
    //glColor3f(0.2f, 0.1f, 0.0f); // Brown color for the seat
    glTranslated(x + 0.1 , y,z  - 0.4);
    glScaled(legWidth, legHeight, legWidth); // Scale for the leg
    glutSolidCube(1.0f); // Draw the cuboid for the front-right leg
    glPopMatrix();

    // Back-left leg
    glPushMatrix();
    //glColor3f(0.2f, 0.1f, 0.0f); // Brown color for the seat
    glTranslated(x - 0.1 , y, z + 0.4);
    glScaled(legWidth, legHeight, legWidth); // Scale for the leg
    glutSolidCube(1.0f); // Draw the cuboid for the back-left leg
    glPopMatrix();

    // Back-right leg
    glPushMatrix();
    //glColor3f(0.2f, 0.1f, 0.0f); // Brown color for the seat
    glTranslated(x - 0.1, y, z - 0.4);
    glScaled(legWidth, legHeight, legWidth); // Scale for the leg
    glutSolidCube(1.0f); // Draw the cuboid for the back-right leg
    glPopMatrix();
}

void drawTwoBenches() {
    // First bench (at position (-3, 0, 0))
    drawBench(-1.5f, 0.2f, -1.0f);

    // Second bench (at position (3, 0, 0))
    drawBench(-1.5f, 0.2f, 1.0f);
}
void draw3DMicrophone() {
    // Draw the handle (cylinder)
    glPushMatrix();
    glColor3f(micred, micgreen, micblue); // Dark gray color for the handle
    glTranslated(1.35f, 0.8f, 0.0f); // Position below the microphone head
    glRotated(-90, 1.0, 0.0, 0.0); // Rotate to make it stand upright
    gluCylinder(gluNewQuadric(), 0.01, 0.01, 0.1, 30, 30); // Smaller cylinder for handle

    glPopMatrix();

    // Draw the microphone head (half-sphere)
    glPushMatrix();
    glColor3f(micred + 0.3f, micgreen + 0.3f, micblue + 0.3f); // Light gray color for the mic head
    glTranslated(1.35f, 0.9f, 0.0f); // Position below the microphone head
    glutSolidSphere(0.02, 30, 30); // Smaller spherical head
    glPopMatrix();

    // Optional: Add grille details with scaled tori for texture
    glPushMatrix();
    glTranslated(1.35f, 0.9f, 0.0f); // Shift to the right by 0.1 units
    glRotated(90, 1.0, 0.0, 0.0); // Align horizontally
    glutSolidTorus(0.005, 0.02, 10, 30); // Thin ring for grille effect
    glPopMatrix();
}

void drawSpeaker(float x, float y, float z, float bodyRadius, float bodyHeight, float colorR, float colorG, float colorB) {
    glPushMatrix();
    glTranslated(x, y, z); // Set the position of the speaker

    // Draw speaker body (cylinder)
    glColor3f(colorR, colorG, colorB);
    GLUquadric* quad = gluNewQuadric();
    glPushMatrix();
    glRotatef(90, 1, 0, 0); // Rotate around the X-axis by 90 degrees
    gluCylinder(quad, 0.01, 0.01, 0.1, 30, 30); // Smaller radius, longer height
    glPopMatrix();

    // Draw top sphere on the cylinder
    glPushMatrix();
    glTranslated(0, 0.015, 0); // Position sphere on top of the cylinder
    glutSolidSphere(0.02, 20, 20);
    glPopMatrix();

    // Draw cone parallel to X-axis
    glPushMatrix();
    glColor3f(colorR * 0.8, colorG * 0.8, colorB * 0.8); // Slightly darker color for cone
    glRotatef(90, 0, 1, 0); // Rotate cone to align with X-axis
    glTranslated(0, 0.015, -0.07); // Position cone to extend from the body
    gluCylinder(quad, bodyRadius * 0.8, 0, bodyRadius * 1.8, 30, 30); // Draw cone
    glPopMatrix();

    // Draw four lines extending from the cone's base
    glColor3f(0.7, 0.7, 0.7); // Gray color for cuboids
    float lineLength = bodyRadius * 2;
    glPushMatrix();
    glRotatef(-25.0f, 0, 0, 1); // Rotate each cuboid around the cone’s base
    glTranslated(-0.06 + speakerAction, 0.01, 0.0); // Position each cuboid outward from the center
    glScalef(lineLength, 0.007, 0.007); // Scale to form a cuboid
    glutSolidCube(1.0); // Draw the cuboid (centered at origin)
    glPopMatrix();
    
    glPushMatrix();
    glRotatef(20.0f, 0, 0, 1); // Rotate each cuboid around the cone’s base
    glTranslated(-0.06 + speakerAction, 0.01, 0.0); // Position each cuboid outward from the center
    glScalef(lineLength, 0.007, 0.007); // Scale to form a cuboid
    glutSolidCube(1.0); // Draw the cuboid (centered at origin)
    glPopMatrix();
    
    glPushMatrix();
    glRotatef(-20, 0, 1, 0); // Rotate each cuboid around the cone’s base
    glTranslated(-0.06 + speakerAction, 0.01, 0.0); // Position each cuboid outward from the center
    glScalef(lineLength, 0.007, 0.007); // Scale to form a cuboid
    glutSolidCube(1.0); // Draw the cuboid (centered at origin)
    glPopMatrix();
    
    glPushMatrix();
    glRotatef(20, 0, 1, 0); // Rotate each cuboid around the cone’s base
    glTranslated(-0.06 + speakerAction, 0.01, 0.0); // Position each cuboid outward from the center
    glScalef(lineLength, 0.007, 0.007); // Scale to form a cuboid
    glutSolidCube(1.0); // Draw the cuboid (centered at origin)
    glPopMatrix();
    
    glPushMatrix();
    //glRotatef(0, 0, 0, 0); // Rotate each cuboid around the cone’s base
    glTranslated(-0.06 + speakerAction, 0.01, 0.0); // Position each cuboid outward from the center
    glScalef(lineLength, 0.007, 0.007); // Scale to form a cuboid
    glutSolidCube(1.0); // Draw the cuboid (centered at origin)
    glPopMatrix();


    gluDeleteQuadric(quad);
    glPopMatrix();
}


void drawInclinedCuboidWithCube() {
    float cuboidLength = 0.2f;  // Length of the cuboid
    float cuboidHeight = 1.0f;  // Height of the cuboid
    float cuboidWidth = 0.4f;   // Width of the cuboid

    // Draw inclined cuboid
    glPushMatrix();
    glColor3f(0.6f, 0.3f, 0.1f); // Brown color for the inclined cuboid
    glTranslated(1.5f, 0.4f, 0.0f); // Position of the cuboid
    glRotated(-25, 0.0f, 0.0f, 1.0f); // Rotate to create the incline (30 degrees along the X-axis)
    //glRotated(90, 0.0f, 1.0f, 0.0f); // Rotate to create the incline (30 degrees along the X-axis)
    glScaled(cuboidLength, cuboidHeight, cuboidWidth); // Scale to the desired dimensions
    glutSolidCube(1.0f); // Draw the inclined cuboid as a scaled cube
    glPopMatrix();

    drawMiniHuman(1.45, 0.85, 0.0, 0.04, 0.1, 0.15, 0.1, 0.5, 0.2, 0.7);
    draw3DMicrophone();
    // Draw cube on top of the inclined cuboid
    //float cubeSize = 0.2f; // Size of the cube
    glPushMatrix();
    glColor3f(0.0f, 0.5f, 0.8f); // Color for the cube
    // Translate to the top of the inclined cuboid
    glTranslated(1.45f, 0.75f, 0.0f);
    glScaled(0.3, 0.1, 0.3); // Scale to the desired dimensions
    glutSolidCube(1); // Draw the cube
    glPopMatrix();
    
    float benchLength = 0.3f;
    float benchHeight = 0.6f;
    float benchThickness = 0.06f;
    float x = 1.45;
    float y = 0.95;
    float z = 0.0;
    
    glPushMatrix();
    glColor3f(0.6f, 0.3f, 0.1f); // Brown color for the seat
    glTranslated(x, y + 0.15, z); // Position the seat
    glScaled(0.3, benchThickness, benchLength); // Scale for the bench seat
    glutSolidCube(1.0f); // Draw the cuboid for the seat
    glPopMatrix();

    // Draw the four legs of the bench (small cuboids)
    float legHeight = benchHeight / 2;
    float legWidth = 0.02f;

    // Front-left leg
    glPushMatrix();
    glColor3f(0.2f, 0.1f, 0.0f); // Brown color for the seat
    glTranslated(x + 0.1 , y, z + 0.15);
    glScaled(legWidth, legHeight, legWidth); // Scale for the leg
    glutSolidCube(1.0f); // Draw the cuboid for the front-left leg
    glPopMatrix();

    // Front-right leg
    glPushMatrix();
    glColor3f(0.2f, 0.1f, 0.0f); // Brown color for the seat
    glTranslated(x + 0.1 , y,z  - 0.15);
    glScaled(legWidth, legHeight, legWidth); // Scale for the leg
    glutSolidCube(1.0f); // Draw the cuboid for the front-right leg
    glPopMatrix();
    
    drawSpeaker(x - 0.1 , y + 0.25, z + 0.1 , 0.05, 0.1, 0.3, 0.4, 0.7);
    
}
void draw3DText(const char* text, float x, float y, float z, float scale) {
    glPushMatrix();
    glTranslatef(x, y, z);    // Position the text in 3D space
    glScalef(scale, scale, scale);  // Scale the text to desired size

    // Set color for the 3D text
    glColor3f(1.0f, 1.0f, 1.0f);  // White color for visibility

    // Draw each character using GLUT's stroke font for 3D effect
    for (int i = 0; text[i] != '\0'; i++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, text[i]);
    }

    glPopMatrix();
}

void drawClockBlock(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.08f);
    glScalef(1.2f, 1.0f, 0.2f);  // Small size for the cube
    glutSolidCube(1.0);
    glPopMatrix();

    // Draw the clock base (small cylinder) in the center of the cube's front face
    glColor3f(0.5f, 0.2f, 0.5f);

    // Draw the cylinder base
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.18f);  // Move to the center of the front face of the cube
    GLUquadric* quad = gluNewQuadric();
    gluCylinder(quad, 0.25, 0.25, 0.03, 20, 1);  // Cylinder with height 0.1 and radius 0.1
    
    // Top disk
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.03f);   // Top of the cylinder
    gluDisk(quad, 0.0, 0.25, 20, 1);
    glPopMatrix();

    gluDeleteQuadric(quad);
    glPopMatrix();

    // Rotate the clock hands based on the global variable clockrotate
    glPushMatrix();
    glRotatef(clockrotate, 0.0f, 0.0f, 1.0f);  // Rotate around the Z-axis

    // Draw the clock's hour hand using a cuboid
    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(0.0f, 0.05f, 0.22f);  // Position at the center of the disk, extend upward
    glScalef(0.02f, 0.16f, 0.02f);     // Thin, long rectangle for the hour hand
    glutSolidCube(1.0);
    glPopMatrix();

    // Draw the clock's minute hand using a cuboid
    glPushMatrix();
    glTranslatef(0.07f, 0.0f, 0.22f);  // Position at the center, extend to the right
    glScalef(0.24f, 0.02f, 0.02f);      // Thin, long rectangle for the minute hand
    glutSolidCube(1.0);
    glPopMatrix();

    glPopMatrix();  // End of the rotation for the hands

    draw3DText("ROLEX", -0.2f, 0.35f, 0.21f, 0.001f);
    
    glPopMatrix();
}

void drawSemiSphere(float x, float y, float z, float outerRadius, float innerRadius, float thickness, int slices, int stacks) {
    // Apply the rotation to rotate the semi-sphere 90 degrees around the X-axis
    glPushMatrix();
    glTranslatef(x, y, z); // Translate to the specified position
    glRotatef(90, 1.0f, 0.0f, 0.0f);  // Rotate 90 degrees around the X-axis
    for (int i = 0; i < stacks / 2; i++) {  // Only draw half the stack to make it a semi-sphere
        float theta1 = (i / (float)stacks) * (M_PI);  // Range from 0 to PI (half sphere)
        float theta2 = ((i + 1) / (float)stacks) * (M_PI);
        
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= slices; j++) {
            float phi = (j / (float)slices) * (2 * M_PI);  // Full circle (0 to 2π)
            
            // Outer radius
            float x1 = outerRadius * sin(theta1) * cos(phi);
            float y1 = outerRadius * sin(theta1) * sin(phi);
            float z1 = outerRadius * cos(theta1);

            // Normal vector for the outer vertex (normalized)
            float nx1 = sin(theta1) * cos(phi);
            float ny1 = sin(theta1) * sin(phi);
            float nz1 = cos(theta1);

            // Second vertex (higher stack)
            float x2 = outerRadius * sin(theta2) * cos(phi);
            float y2 = outerRadius * sin(theta2) * sin(phi);
            float z2 = outerRadius * cos(theta2);

            // Normal vector for the second vertex
            float nx2 = sin(theta2) * cos(phi);
            float ny2 = sin(theta2) * sin(phi);
            float nz2 = cos(theta2);

            // Specify normals and vertices for lighting
            glNormal3f(nx1, ny1, nz1);
            glVertex3f(x1, y1, z1);

            glNormal3f(nx2, ny2, nz2);
            glVertex3f(x2, y2, z2);
        }
        glEnd();

        
        glEnd();
    }
    
    glPopMatrix();
}


// Method to draw a tennis ball
void drawTennisBall(float radius, int slices, int stacks) {
    glPushMatrix();

    // Translate to the desired position
    glTranslatef(0.2f, 0.42f, 0.5f);

    // Draw the sphere (tennis ball)
    glColor3f(micred+ 0.6f,micgreen + 0.8f, micblue+ 0.1f); // Greenish-yellow color for the ball
    glutSolidSphere(radius, slices, stacks);

    // Draw the seams using two toruses
    glColor3f(micred + 0.8f, micgreen + 0.8f, micblue + 0.8f); // White color for seams

    // First seam
    glPushMatrix();
    glTranslatef(0.03f, 0.0f, 0.0f);
    glRotatef(90, 0.0f, 1.0f, 0.0f); // Rotate around the X-axis
    glutSolidTorus(0.03f * radius, radius-0.006, slices, stacks); // Inner radius is a fraction of ball radius
    glPopMatrix();

    // Second seam
    glPushMatrix();
    glTranslatef(-0.03f, 0.0f, 0.0f);
    glRotatef(90, 0.0f, 1.0f, 0.0f); // Rotate around the Y-axis
    glutSolidTorus(0.03f * radius, radius-0.006, slices, stacks);
    glPopMatrix();

    glPopMatrix();
}




void drawTrophy(float x, float y, float z) {
    // Scale factor for the entire trophy to make it smaller
    if (!disappear){
        float scaleFactor = trophyY;  // Adjust this value to make the trophy smaller
        
        
        // Draw the body of the trophy (Cylinder) - rotated to be parallel to the Y-axis
        glPushMatrix();
        glTranslatef(x, y, z); // Move to the desired position
        glPushMatrix();
        glRotatef(90, 1.0f, 0.0f, 0.0f); // Rotate the cylinder to make it vertical (parallel to the Y-axis)
        GLUquadric* quad = gluNewQuadric();
        glColor3f(0.8f, 0.6f, 0.2f);  // Golden color for the body
        gluCylinder(quad, 0.03f * scaleFactor, 0.03f * scaleFactor, 0.25f * scaleFactor, 20, 1);  // Base radius, top radius, height (scaled down)
        gluDeleteQuadric(quad);
        glPopMatrix();
        glPopMatrix();
        
        drawSemiSphere(x, y + 0.1f * scaleFactor, z, 0.12f*scaleFactor, 0.04f, 0.02f, 40, 40);
        
        // Draw the base of the trophy (Cone)
        glPushMatrix();
        glTranslatef(x, y - 0.3f * scaleFactor, z); // Move to the base of the trophy
        glRotatef(-90, 1, 0, 0);
        quad = gluNewQuadric();
        glColor3f(0.8f, 0.6f, 0.2f);  // Golden color for the base
        gluCylinder(quad, 0.1f * scaleFactor, 0.0f, 0.2f * scaleFactor, 20, 1);  // Cone shape with radius 0.15 and height 0.1 (scaled down)
        gluDeleteQuadric(quad);
        glPopMatrix();
        
        // Draw left handle (half-torus)
        glPushMatrix();
        glTranslatef(x - 0.15f * scaleFactor, y + 0.08f * scaleFactor, z); // Position to the left of the semi-sphere
        glColor3f(0.8f, 0.6f, 0.2f);  // Golden color for the handles
        //glRotatef(90, 1, 0, 0);  // Rotate the torus to make it horizontal
        glutSolidTorus(0.01f * scaleFactor, 0.05f * scaleFactor, 20, 20);  // Smaller handle size and quality
        glPopMatrix();
        
        // Draw right handle (half-torus)
        glPushMatrix();
        glTranslatef(x + 0.15f * scaleFactor, y + 0.08f * scaleFactor, z); // Position to the right of the semi-sphere
        glColor3f(0.8f, 0.6f, 0.2f);  // Golden color for the handles
        //glRotatef(90, 1, 0, 0);  // Rotate the torus to make it horizontal
        glutSolidTorus(0.01f * scaleFactor, 0.05f * scaleFactor, 20, 20);  // Smaller handle size and quality
        glPopMatrix();
    }
}

bool checkCollision() {
    // Check for overlap on all three axes
    float humanHeight = 0.4;
    float humanWidth = 0.1;
    float trophyX = -1.5;
    float trophyY2 = 0.5;
    float trophyZ = 0;
    float humanDepth = 0.1;
    float trophyWidth = 0.12*trophyY;
    float trophyHeight = 0.12*trophyY + 0.2*trophyY + 0.25*trophyY;
    float trophyDepth = 0.12*trophyY;
    bool xOverlap = abs(humanX - trophyX) < (humanWidth / 2 + trophyWidth / 2);
    bool yOverlap = abs(humanY - trophyY2) < (humanHeight / 2 + trophyHeight / 2);
    bool zOverlap = abs(humanZ - trophyZ) < (humanDepth / 2 + trophyDepth / 2);

    // If there is overlap on all axes, the objects are colliding
    return xOverlap && yOverlap && zOverlap;
}



// idk settings?
void setupLights() {
    GLfloat ambient[] = { 0.7f, 0.7f, 0.7, 1.0f };
    GLfloat diffuse[] = { 0.6f, 0.6f, 0.6, 1.0f };
    GLfloat specular[] = { 1.0f, 1.0f, 1.0, 1.0f };
    GLfloat shininess[] = { 50 };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, shininess);

    GLfloat lightIntensity[] = { 0.85f, 0.85f, 1, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightIntensity);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightIntensity);
}
void setupCamera() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 640 / 480, 0.001, 100);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera.look();
}

void Mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // Convert screen coordinates to OpenGL coordinates
        float posX = (float)x / 640.0f;
        float posY = 1.0f - (float)y / 480.0f;

        // Check if the click is within the button's bounds
        if (posX >= 0.7f && posX <= 0.9f && posY >= 0.9f && posY <= 1.0f) {
            isCameraMode = !isCameraMode; // Toggle the mode
            glutPostRedisplay(); // Refresh display to update button text
        }
    }
}



void Keyboard(unsigned char key, int x, int y) {
    float a = 1.5;
    float d = 0.02;

    switch (key) {
    case 13:
        gameStarted = true;  // Start the game
        startTime = glutGet(GLUT_ELAPSED_TIME);  // Record the start time
        break;
    case 'w':
        if (isCameraMode)camera.rotateX(a);
        
        break;
    case 's':
        if (isCameraMode)camera.rotateX(-a);
        break;
    case 'a':
        if (isCameraMode)camera.rotateY(a);
        break;
    case 'd':
        if (isCameraMode)camera.rotateY(-a);
        break;
    case 'q':
        if (isCameraMode)camera.moveZ(d);
        break;
    case 'e':
        if (isCameraMode)camera.moveZ(-d);
        break;
    case 't':
        if (isCameraMode)camera.setTopView();
        break;
    case 'y':
        if (isCameraMode)camera.setFrontView();
        break;
    case 'u':
        if (isCameraMode)camera.setSideView();
        break;
    case 'o':
        ringAction =! ringAction;
        break;
    case 'm':
        rotateMinibol =! rotateMinibol;
        break;
    case 'p':
        speakerActionkey =! speakerActionkey;
        break;
    case 'x':
        dummyAction =! dummyAction;
        break;
    case 'c':
        clockAction =! clockAction;
        break;
    case 'b':
        benchbol =! benchbol;
        break;
    case 'n':
        micbol =! micbol;
        break;
    case GLUT_KEY_ESCAPE:
        exit(EXIT_SUCCESS);
    }

    glutPostRedisplay();
}

void Special(int key, int x, int y) {
    float d = 0.02;

    switch (key) {
    case GLUT_KEY_UP:
        if (isCameraMode) {
            camera.moveY(d);
        } else {
            if(humanZ<=2.8)humanZ += d;
            humanrotation = 0;
        }
        break;
    case GLUT_KEY_DOWN:
        if (isCameraMode) {
            camera.moveY(-d);
        } else {
            if(humanZ>=-2.8)humanZ -= d;
            humanrotation = 1;
        }
        break;
    case GLUT_KEY_LEFT:
        if (isCameraMode) {
            camera.moveX(d);
        } else {
            if(humanX<=2.8)humanX += d;
            humanrotation = 3;
        }
        break;
    case GLUT_KEY_RIGHT:
        if (isCameraMode) {
            camera.moveX(-d);
        } else {
            if(humanX>=-2.8)humanX -= d;
            humanrotation = 2;
        }
        break;
    }

    glutPostRedisplay();
}

void gameTimer(int value) {
    if (gameStarted && !gameEnd && !gameOver){
        int currentTime = glutGet(GLUT_ELAPSED_TIME);
        gametime = (currentTime - startTime) / 1000;
        if (gametime >= 100 && !disappear){
            gameOver = true;
        }
        if (gametime >= 60 && disappear){
            gameEnd = true;
        }
        if (checkCollision()){
            disappear = true;
        }
        if (ringAction){
            if (ringScalebol){
                ringScale+=0.002;
                if (ringScale >= 0.18){
                    ringScalebol = false;
                }
            }
            else{
                ringScale-=0.002;
                if (ringScale <= 0.15){
                    ringScalebol = true;
                }
            }
        }
        if (dummyAction){
            if (dummyrotationbol){
                dummyrotation+=1;
                if (dummyrotation >= 0){
                    dummyrotationbol = false;
                }
            }
            else{
                dummyrotation-=1;
                if (dummyrotation <= -30){
                    dummyrotationbol = true;
                }
            }
        }
        if (clockAction){
            clockrotate-=2;
            if (clockrotate <= -360){
                clockrotate = 0;
            }
        }
        if (speakerActionkey){
            if (speakerActionbol){
                speakerAction+=0.002;
                if (speakerAction >= 0.02){
                    speakerActionbol = false;
                }
            }
            else{
                speakerAction-=0.002;
                if (speakerAction <= 0){
                    speakerActionbol = true;
                }
            }
        }
        if (rotateMinibol){
            rotateMini += 5;
            if (rotateMini>=360){
                rotateMini = 0;
            }
        }
        if (benchbol){
            std::random_device rd;  // Obtain a random number from hardware
            std::mt19937 eng(rd()); // Seed the generator
            std::uniform_real_distribution<float> distr(0.0, 1.0);
            benchcolor = distr(eng);
        }
        if (micbol){
            std::random_device rd;  // Obtain a random number from hardware
            std::mt19937 eng(rd()); // Seed the generator
            std::uniform_real_distribution<float> distr(0.0, 1.0);
            micred = distr(eng);
            micgreen = distr(eng);
            micblue = distr(eng);
        }
        else{
            micred = 0.2;
            micgreen = 0.2;
            micblue = 0.2;
        }
        if (trohpybol){
            trophyY+=0.01;
            if (trophyY >= 0.9){
                trohpybol = false;
            }
        }
        else{
            trophyY-=0.01;
            if (trophyY <= 0.75){
                trohpybol = true;
            }
        }
    }
    glutPostRedisplay();
    glutTimerFunc(60 , gameTimer, 0);
}
void wallTimer(int value) {
    std::random_device rd;  // Obtain a random number from hardware
    std::mt19937 eng(rd()); // Seed the generator
    std::uniform_real_distribution<float> distr(0.0, 1.0); // Define the range
    
    // Generate and display a random float
    wallRed = distr(eng);
    wallBlue = distr(eng);
    wallGreen = distr(eng);
    glutPostRedisplay();
    glutTimerFunc(5000 , wallTimer, 2);
}
void displayText(float x, float y, float z, const char* text) {
    // Set up an orthographic projection to make text fixed on the screen
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 800); // Adjust based on your window size (e.g., 800x800)

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Use the input x, y coordinates for on-screen position
    glRasterPos3f(x, y, z); // Fixed screen position for text

    // Render each character
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }

    // Restore matrices
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}


void Display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (!gameStarted) {
        // Set background color to blue
        glClearColor(0.0f, 0.0f, 1.0f, 1.0f);  // Blue background
        glClear(GL_COLOR_BUFFER_BIT);          // Clear with the background color
        glColor3f(1.0f, 1.0f, 1.0f);  // Set text color to white
        displayText(280, 400, 0, "Press Enter to start the game");

    }
    else if (gameEnd){
        glClearColor(0.0f, 1.0f, 0.0f, 1.0f);  // Blue background
        glClear(GL_COLOR_BUFFER_BIT);          // Clear with the background color

        // Render the text for the start screen
        glColor3f(1.0f, 1.0f, 1.0f);  // Set text color to white
        displayText(380, 400, 0, "GAME WIN");
        displayText(380, 300, 0, "YAY YOU WON :)");
    }
    else if (gameOver){
        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);  // Blue background
        glClear(GL_COLOR_BUFFER_BIT);          // Clear with the background color

        // Render the text for the start screen
        glColor3f(1.0f, 1.0f, 1.0f);  // Set text color to white
        displayText(380, 400, 0 , "‘GAME LOSE");
        displayText(380, 300, 0, "LOSER :(");
    }
    else{
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        setupCamera();
        setupLights();
        
        draw3DBorder();
        draw3DBorder2();
        draw3DFloor();
        drawBoard();
        drawOlympicRings();
        drawHumansAroundFence();
        drawTennisNet();
        drawTwoBenches();
        drawInclinedCuboidWithCube();
        drawHuman();
        drawPlayer2();
        drawClockBlock(1.5,0.4,1.2);
        drawTrophy(-1.5,0.5,0);
        drawTennisBall(0.06f, 20, 20);
        drawButton();
        drawGameTimeBox();
    }
    glFlush();
}
int main(int argc, char** argv) {
    glutInit(&argc, argv);

    glutInitWindowSize(740, 580);
    glutInitWindowPosition(50, 50);

    glutCreateWindow("Lab 5");
    glutDisplayFunc(Display);
    glutKeyboardFunc(Keyboard);
    glutSpecialFunc(Special);
    glutMouseFunc(Mouse);
    glutTimerFunc(1, gameTimer, 0);
    glutTimerFunc(1, wallTimer, 2);


    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);

    glShadeModel(GL_SMOOTH);

    glutMainLoop();
    return 0;
}
