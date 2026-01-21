#include <GL/gl.h>
#include <GL/glut.h>
#include <iostream>
#include<math.h>
using namespace std;


// Helper Functions and Variables
const float KLCC_PI = 3.1415926535f;
bool isDayM2 = true;
float sunX = 150.0f;
float sunY = 600.0f;
float sunSpeedM2 = 0.5f;

// Moon variables
float moonX = 850.0f;
float moonY = 600.0f;
float moonSpeedM2 = 0.5f;  // Moon movement speed

// --- CLOUD VARIABLES ---
float c1_off = 0.0f;
float s1 = 0.8f;
float c2_off = 0.0f;
float s2 = 1.0f;
float c3_off = 0.0f;
float s3 = 0.6f;
float c4_off = 0.0f;
float s4 = 0.8f;
float c5_off = 0.0f;
float s5 = 0.5f;

//Train Variables
float trainKLCCX = 1000.0f;
float trainKLCCSpeed = 2.0f;

// --- Cybertruck Variables ---
float carKLCCX = -150.0f;
float carKLCCSpeed = 3.0f;
float carWheelAngle = 0.0f;

// --- Red Car Variables for KLCC ---
float redCarKLCC_X = 30.0f;
float redCarKLCC_Speed = 3.2f;

// ====================
// BUS VARIABLES
// ====================
float busXM2 = 1150.0f;
bool busFaceRightM2 = true;
float busWheelAngleM2 = 0.0f;
float busSpeedM2 = 4.5f;

//Fountains
int fountainStageM2 = 0;

// Toggle variables
bool lampsOnM2 = true;  // Lampposts on/off
bool fountainsOnM2 = true;  // Fountains on/off
bool isTrainPausedM2 = false; // False = Train is running by default
bool isSunMoonPausedM2 = false;

// Circle
void drawCircle(float cx, float cy, float radius, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 360; i++)
    {
        float rad = i * KLCC_PI / 180.0f;
        glVertex2f(cx + radius * cos(rad), cy + radius * sin(rad));
    }
    glEnd();
}

void circle(float centerX, float centerY, float radius)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++)
    {
        float pi = 3.1416;
        float A  = (i*2*pi)/180 ;
        float r  = radius;
        float x = r * cos(A);
        float y = r * sin(A);
        glVertex2f(x + centerX, y + centerY );
    }
    glEnd();
}

void halfCircle(float centerX, float centerY, float radius)
{
    glBegin(GL_POLYGON);
    for(int i = 0; i <= 180; i++)
    {
        float pi = 3.1416;
        float A  = (i*pi)/180 ;
        float r  = radius;
        float x = r * cos(A);
        float y = r * sin(A);
        glVertex2f(x + centerX, y + centerY );
    }
    glEnd();
}

// Cloud
void drawCloud(float x, float y, float scale)
{
    // Bottom puffs
    drawCircle(x - 40 * scale, y, 20 * scale, 1.0f, 1.0f, 1.0f);
    drawCircle(x, y - 5 * scale, 25 * scale, 1.0f, 1.0f, 1.0f);
    drawCircle(x + 40 * scale, y, 20 * scale, 1.0f, 1.0f, 1.0f);
    // Top puffs
    drawCircle(x - 20 * scale, y + 15 * scale, 18 * scale, 1.0f, 1.0f, 1.0f);
    drawCircle(x + 20 * scale, y + 15 * scale, 18 * scale, 1.0f, 1.0f, 1.0f);
    drawCircle(x, y + 25 * scale, 20 * scale, 1.0f, 1.0f, 1.0f);
}

void drawCybertruckKLCC(float x, float y, float s, bool faceRight)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(s, s, 1.0f);

    if (faceRight)
    {
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(-16.0f, 0.0f, 0.0f);
    }

    glDisable(GL_LIGHTING);

    // --- BODY ---
    glColor3f(0.75f, 0.75f, 0.75f); // Silver
    glBegin(GL_POLYGON);
    glVertex2f(0.5f, 3.0f);
    glVertex2f(0.5f, 4.5f);
    glVertex2f(8.0f, 7.5f);
    glVertex2f(15.5f, 5.0f);
    glVertex2f(15.5f, 3.0f);
    glEnd();

    // --- SKIRT ---
    glColor3f(0.3f, 0.3f, 0.3f); // Dark Grey
    glBegin(GL_QUADS);
    glVertex2f(0.5f, 2.0f);
    glVertex2f(15.5f, 2.0f);
    glVertex2f(15.5f, 3.0f);
    glVertex2f(0.5f, 3.0f);
    glEnd();

    // --- FENDERS ---
    glColor3f(0.2f, 0.2f, 0.2f); // Black
    glBegin(GL_POLYGON);
    glVertex2f(1.5f, 2.0f);
    glVertex2f(2.2f, 4.5f);
    glVertex2f(5.3f, 4.5f);
    glVertex2f(6.0f, 2.0f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(10.0f, 2.0f);
    glVertex2f(10.7f, 4.5f);
    glVertex2f(13.8f, 4.5f);
    glVertex2f(14.5f, 2.0f);
    glEnd();

    // --- WINDOWS ---
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(2.5f, 4.5f);
    glVertex2f(7.8f, 7.3f);
    glVertex2f(11.5f, 6.0f);
    glVertex2f(11.0f, 4.5f);
    glEnd();

    // --- HEADLIGHT ---
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(0.2f, 4.2f);
    glVertex2f(0.8f, 4.2f);
    glVertex2f(0.8f, 4.7f);
    glVertex2f(0.2f, 4.7f);
    glEnd();

    // --- TAILLIGHT ---
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(15.2f, 4.8f);
    glVertex2f(15.6f, 4.8f);
    glVertex2f(15.6f, 5.1f);
    glVertex2f(15.2f, 5.1f);
    glEnd();

    // --- VISUAL BEAM ---
    if (!isDayM2)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1.0f, 1.0f, 0.8f, 0.4f);

        glBegin(GL_TRIANGLES);
        glVertex2f(0.2f, 4.45f);
        glVertex2f(-15.0f, 0.0f);
        glVertex2f(-15.0f, 12.0f);
        glEnd();
        glDisable(GL_BLEND);
    }

    // --- WHEELS ---
    auto drawSpokes = [](float r)
    {
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        for(int i=0; i<360; i+=45)
        {
            float rad = i*3.1416f/180.0f;
            if((i/45)%2==0) glColor3f(1,1,1);
            else glColor3f(1,1,0);
            glVertex2f(0,0);
            glVertex2f(cos(rad)*r, sin(rad)*r);
        }
        glEnd();
    };

    // Front Wheel
    glPushMatrix();
    glTranslatef(3.75f, 2.0f, 0);
    drawCircle(0, 0, 1.8f, 0.1f, 0.1f, 0.1f); // Tire (Black)
    drawCircle(0, 0, 1.0f, 0.3f, 0.3f, 0.3f); // Rim (Dark Grey)
    glRotatef(carWheelAngle, 0,0,1);
    drawSpokes(1.0f);
    glPopMatrix();

    // Rear Wheel
    glPushMatrix();
    glTranslatef(12.25f, 2.0f, 0);
    drawCircle(0, 0, 1.8f, 0.1f, 0.1f, 0.1f); // Tire (Black)
    drawCircle(0, 0, 1.0f, 0.3f, 0.3f, 0.3f); // Rim (Dark Grey)
    glRotatef(carWheelAngle, 0,0,1);
    drawSpokes(1.0f);
    glPopMatrix();

    glEnable(GL_LIGHTING);

    glPopMatrix();
}


void drawBusKLCC(float x, float y, float s, bool faceRight)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(s, s, 1.0f);

    // --- DIRECTION LOGIC ---
    if (!faceRight)
    {
        // Rotate 180 degrees to face left
        glTranslatef(80.0f, 0.0f, 0.0f);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(-80.0f, 0.0f, 0.0f);

        glNormal3f(0.0f, 0.0f, -1.0f);
    }
    else
    {
        glNormal3f(0.0f, 0.0f, 1.0f);
    }

    // ====================
    // 1. MAIN BODY
    // ====================

    // Lower Body (Darker Red)
    glColor3f(0.8f, 0.1f, 0.1f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 10);
    glVertex2f(160, 10);
    glVertex2f(160, 45);
    glVertex2f(0, 45);
    glEnd();

    // Upper Body (Lighter Red)
    glColor3f(0.9f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 45);
    glVertex2f(160, 45);
    glVertex2f(155, 80);
    glVertex2f(5, 80);
    glEnd();

    // Roof Top (Grey)
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_QUADS);
    glVertex2f(5, 80);
    glVertex2f(155, 80);
    glVertex2f(153, 85);
    glVertex2f(7, 85);
    glEnd();

    // ===========================
    // 2. WINDOWS & GLASS
    // ===========================
    glColor3f(0.2f, 0.7f, 0.9f); // Glass Blue

    // Front Windshield
    glBegin(GL_POLYGON);
    glVertex2f(150, 45);
    glVertex2f(160, 45);
    glVertex2f(155, 78);
    glVertex2f(135, 78);
    glEnd();

    // Side Windows
    glBegin(GL_QUADS);
    glVertex2f(10, 50);
    glVertex2f(130, 50);
    glVertex2f(130, 75);
    glVertex2f(10, 75);
    glEnd();

    // Window Pillars
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(40, 50);
    glVertex2f(40, 75);
    glVertex2f(70, 50);
    glVertex2f(70, 75);
    glVertex2f(100, 50);
    glVertex2f(100, 75);
    glEnd();

    // ======================
    // DETAILS
    // ======================

    // Bumpers
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    // Front Bumper
    glVertex2f(158, 5);
    glVertex2f(162, 5);
    glVertex2f(162, 20);
    glVertex2f(158, 20);
    // Rear Bumper
    glVertex2f(-2, 5);
    glVertex2f(2, 5);
    glVertex2f(2, 20);
    glVertex2f(-2, 20);
    glEnd();

    // Wheel Fenders
    glColor3f(0.15f, 0.15f, 0.2f);
    // Rear Arch
    glBegin(GL_POLYGON);
    glVertex2f(20, 10);
    glVertex2f(50, 10);
    glVertex2f(50, 25);
    glVertex2f(20, 25);
    glEnd();
    // Front Arch
    glBegin(GL_POLYGON);
    glVertex2f(115, 10);
    glVertex2f(145, 10);
    glVertex2f(145, 25);
    glVertex2f(115, 25);
    glEnd();

    // Headlight
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(158, 15);
    glVertex2f(161, 15);
    glVertex2f(161, 25);
    glVertex2f(158, 25);
    glEnd();

    // Taillight
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-1, 15);
    glVertex2f(1, 15);
    glVertex2f(1, 35);
    glVertex2f(-1, 35);
    glEnd();

    // ==========================================
    // 4. WHEELS
    // ==========================================
    auto drawSpokes = [](float r)
    {
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        for(int i=0; i<360; i+=45)
        {
            float rad = i * 3.1416f / 180.0f;
            if((i/45)%2 == 0) glColor3f(1.0f, 1.0f, 1.0f);
            else glColor3f(0.0f, 0.5f, 1.0f);
            glVertex2f(0, 0);
            glVertex2f(cos(rad)*r, sin(rad)*r);
        }
        glEnd();
    };

    // Rear Wheel
    glPushMatrix();
    glTranslatef(35.0f, 10.0f, 0.0f);
    drawCircle(0, 0, 11, 0.1f, 0.1f, 0.1f);
    drawCircle(0, 0, 7, 0.2f, 0.2f, 0.2f);
    glRotatef(busWheelAngleM2, 0, 0, 1);
    drawSpokes(7.0f);
    glPopMatrix();

    // Front Wheel
    glPushMatrix();
    glTranslatef(130.0f, 10.0f, 0.0f);
    drawCircle(0, 0, 11, 0.1f, 0.1f, 0.1f);
    drawCircle(0, 0, 7, 0.2f, 0.2f, 0.2f);
    glRotatef(busWheelAngleM2, 0, 0, 1);
    drawSpokes(7.0f);
    glPopMatrix();

    // =======================
    // 5. VISUAL BEAM
    // =======================
    if (!isDayM2)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1.0f, 1.0f, 0.8f, 0.3f);

        glBegin(GL_TRIANGLES);
        glVertex2f(161, 20);
        glVertex2f(350, 0);
        glVertex2f(350, 40);
        glEnd();
        glDisable(GL_BLEND);
    }



    glPopMatrix();
    glNormal3f(0.0f, 0.0f, 1.0f);
}


void drawRedCarKLCC()
{
    glPushMatrix();
    glTranslatef(redCarKLCC_X, -90.0f, 0.0f);


    // --- CAR BODY ---
    glBegin(GL_POLYGON);
    if (isDayM2)
        glColor3f(1.0f, 0.0f, 0.0f); // Bright Red (Day)
    else
        glColor3f(0.5f, 0.0f, 0.0f); // Dark Red (Night)

    // Y values increased by 10
    glVertex2i(130, 165);
    glVertex2i(130, 180);
    glVertex2i(135, 190);
    glVertex2i(223, 190);
    glVertex2i(235, 185);
    glVertex2i(235, 165);
    glEnd();

    // --- LIGHTS ---
    glBegin(GL_QUADS);

    if (isDayM2) glColor3f(1, 1, 1);
    else glColor3f(1, 1, 0.7f);
    glVertex2i(230, 168);
    glVertex2i(235, 168);
    glVertex2i(235, 175);
    glVertex2i(230, 175);


    if (isDayM2) glColor3f(1, 1, 1);
    else glColor3f(1, 0, 0);
    glVertex2i(130, 168);
    glVertex2i(135, 168);
    glVertex2i(135, 175);
    glVertex2i(130, 175);

    // --- NIGHT HEADLIGHT BEAM (FIXED) ---
    if (!isDayM2)
    {
        glColor4f(1.0f, 1.0f, 0.7f, 0.3f); // Transparent yellow beam


        glVertex2i(235, 168);
        glVertex2i(290, 155);
        glVertex2i(290, 190);
        glVertex2i(235, 175);
    }
    glEnd();

    // --- ROOF ---
    glBegin(GL_POLYGON);
    if (isDayM2) glColor3f(1.0f, 0.0f, 0.0f);
    else glColor3f(0.5f, 0.0f, 0.0f);

    glVertex2i(140, 185);
    glVertex2i(151, 208);
    glVertex2i(200, 208);
    glVertex2i(220, 185);
    glEnd();

    // --- WINDOWS ---
    glBegin(GL_QUADS);
    if (isDayM2) glColor3f(0.27f, 0.28f, 0.29f);
    else glColor3f(0.15f, 0.07f, 0.03f);
    glVertex2i(153, 190);
    glVertex2i(153, 202);
    glVertex2i(175, 202);
    glVertex2i(175, 190);
    glEnd();

    glBegin(GL_QUADS);
    if (isDayM2) glColor3f(0.27f, 0.28f, 0.29f);
    else glColor3f(0.15f, 0.07f, 0.03f);
    glVertex2i(182, 191);
    glVertex2i(182, 202);
    glVertex2i(198, 202);
    glVertex2i(207, 191);
    glEnd();

    // --- WHEELS ---

    // Rear Wheel
    if (isDayM2) glColor3f(0.34f, 0.34f, 0.34f);
    else glColor3f(0.15f, 0.15f, 0.15f);
    halfCircle(155, 165, 10); // Fender

    if (isDayM2) glColor3f(0.0f, 0.0f, 0.0f);
    else glColor3f(0.0f, 0.0f, 0.0f);
    circle(155, 165, 9); // Tire

    if (isDayM2) glColor3f(1.0f, 1.0f, 1.0f);
    else glColor3f(0.5f, 0.5f, 0.5f);
    circle(155, 165, 3); // Rim

    // Front Wheel
    if (isDayM2) glColor3f(0.34f, 0.34f, 0.34f);
    else glColor3f(0.15f, 0.15f, 0.15f);
    circle(205, 165, 10); // Fender

    if (isDayM2) glColor3f(0.0f, 0.0f, 0.0f);
    else glColor3f(0.0f, 0.0f, 0.0f);
    circle(205, 165, 9); // Tire

    if (isDayM2) glColor3f(1.0f, 1.0f, 1.0f);
    else glColor3f(0.5f, 0.5f, 0.5f);
    circle(205, 165, 3); // Rim

    glPopMatrix();
}


// Sun update function
void updateSunM2(int value)
{
    if(isDayM2 && !isSunMoonPausedM2)
    {
        sunX += sunSpeedM2;
        if (sunX > 1050)
        {
            sunX = -80;
        }
        glutPostRedisplay();
    }
    glutTimerFunc(16, updateSunM2, 0);
}

// Moon update function
void updateMoonM2(int value)
{
    if(!isDayM2 && !isSunMoonPausedM2)
    {
        moonX -= moonSpeedM2;
        if (moonX < -100)
        {
            moonX = 1050;
        }
        glutPostRedisplay();
    }
    glutTimerFunc(16, updateMoonM2, 0);
}

// Cloud update function

void updateCloudsKLCC(int value)
{

    // --- CLOUD 1  ---
    c1_off -= s1;
    if (150 + c1_off < -150)
        c1_off = 900;

    // --- CLOUD 2  ---
    c2_off -= s2;
    if (350 + c2_off < -150)
        c2_off = 700;

    // --- CLOUD 3  ---
    c3_off -= s3;
    if (550 + c3_off < -150)
        c3_off = 500;

    // --- CLOUD 4  ---
    c4_off -= s4;
    if (800 + c4_off < -150)
        c4_off = 250;

    // --- CLOUD 5 ---
    c5_off -= s5;
    if (920 + c5_off < -150)
        c5_off = 130;


    glutPostRedisplay();
    glutTimerFunc(30, updateCloudsKLCC, 0);
}

void updateFountainAnimM2(int value)
{
    if (fountainsOnM2)
    {
        fountainStageM2++;
        if (fountainStageM2 > 4)
        {
            fountainStageM2 = 0;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(400, updateFountainAnimM2, 0);
}

void updateCarKLCC(int value)
{
    carKLCCX += carKLCCSpeed;


    carWheelAngle += carKLCCSpeed * 5.0f;

    if (carWheelAngle > 360.0f) carWheelAngle -= 360.0f;

    if (carKLCCX > 1100)
    {
        carKLCCX = -200;
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateCarKLCC, 0);
}

void setHeadlightKLCC(float x, float y, bool faceRight)
{
    if (isDayM2)
    {
        glDisable(GL_LIGHT3);
        return;
    }

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT7);

    GLfloat lightColor[] = { 0.8f, 0.8f, 0.6f, 1.0f };

    float lightX = faceRight ? (x + 15.0f) : (x + 0.5f);
    GLfloat lightPos[] = { lightX, y + 4.5f, 100.0f, 1.0f };

    GLfloat spotDir[] = { faceRight ? 1.0f : -1.0f, -0.1f, -0.5f };

    glLightfv(GL_LIGHT7, GL_DIFFUSE, lightColor);
    glLightfv(GL_LIGHT7, GL_SPECULAR, lightColor);
    glLightfv(GL_LIGHT7, GL_POSITION, lightPos);

    glLightfv(GL_LIGHT7, GL_SPOT_DIRECTION, spotDir);
    glLightf(GL_LIGHT7, GL_SPOT_CUTOFF, 60.0f);
    glLightf(GL_LIGHT7, GL_SPOT_EXPONENT, 2.0f);


    glLightf(GL_LIGHT7, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT7, GL_LINEAR_ATTENUATION, 0.005f);
    glLightf(GL_LIGHT7, GL_QUADRATIC_ATTENUATION, 0.0f);
}

void updateRedCarKLCC(int value)
{

    redCarKLCC_X += redCarKLCC_Speed;
    if (redCarKLCC_X > 1100)
    {
        redCarKLCC_X = -250;
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateRedCarKLCC, 0);
}


void setBusHeadlight(float x, float y, bool faceRight)
{
    if (isDayM2)
    {
        glDisable(GL_LIGHT5);
        return;
    }

    // Enable Light 5
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT6);

    GLfloat lightColor[] = { 1.0f, 1.0f, 0.9f, 1.0f };


    float lightX = faceRight ? (x + 130.0f) : x;
    float lightY = y + 25.0f; // Headlight height

    // Position
    GLfloat lightPos[] = { lightX, lightY, 50.0f, 1.0f };

    // Direction Calculations:
    GLfloat spotDir[] = { faceRight ? 1.0f : -1.0f, -0.3f, 0.0f };

    // Apply
    glLightfv(GL_LIGHT6, GL_DIFFUSE, lightColor);
    glLightfv(GL_LIGHT6, GL_SPECULAR, lightColor);
    glLightfv(GL_LIGHT6, GL_POSITION, lightPos);

    // Spotlight Effect
    glLightfv(GL_LIGHT6, GL_SPOT_DIRECTION, spotDir);
    glLightf(GL_LIGHT6, GL_SPOT_CUTOFF, 60.0f);   // Cone Width
    glLightf(GL_LIGHT6, GL_SPOT_EXPONENT, 2.0f);

    // Attenuation
    glLightf(GL_LIGHT6, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT6, GL_LINEAR_ATTENUATION, 0.005f);
    glLightf(GL_LIGHT6, GL_QUADRATIC_ATTENUATION, 0.0f);
}

void updateTrainKLCC(int value)
{
    if (!isTrainPausedM2)
    {
        trainKLCCX -= trainKLCCSpeed;

        if (trainKLCCX < -420)
        {
            trainKLCCX = 1050;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateTrainKLCC, 0);
}

void updateBusKLCC(int value)
{

    busFaceRightM2 = false;

    //  Move Left
    busXM2 -= busSpeedM2;

    // Teleport Loop
    if (busXM2 < -250.0f)
    {
        busXM2 = 1100.0f;
    }


    busWheelAngleM2 -= busSpeedM2 * 3.0f;

    if (busWheelAngleM2 < 0.0f) busWheelAngleM2 += 360.0f;


    glutPostRedisplay();
    glutTimerFunc(20, updateBusKLCC, 0);
}


void Mohaiminul()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glDisable(GL_LIGHTING);

    // SKY BACKGROUND
    glBegin(GL_QUADS);
    if(isDayM2)
        glColor3f(0.0f, 0.6f, 0.9f); // Deep Sky Blue color (Day)
    else
        glColor3f(0.10f, 0.13f, 0.22f); // Dark blue/night sky color
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 700);
    glVertex2f(0, 700);
    glEnd();




    // ==========================================
    // THE SUN/MOON & DYNAMIC LIGHT SOURCE
    // ==========================================

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    if(isDayM2)
    {
        // DAY MODE: SUN

        GLfloat lightPos[] = { sunX, sunY, 500.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

        // Set sun light color properties for day mode
        GLfloat sunColor[] = { 0.7f, 0.65f, 0.5f, 1.0f }; // Softer sunlight
        glLightfv(GL_LIGHT0, GL_DIFFUSE, sunColor);
        glLightfv(GL_LIGHT0, GL_SPECULAR, sunColor);

        GLfloat ambientColor[] = { 0.3f, 0.3f, 0.3f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambientColor);

        // Enable GL_LIGHT0 for day mode
        glEnable(GL_LIGHT0);

        // DRAW THE VISUAL SUN (Unlit)

        glDisable(GL_LIGHTING);

        // Sun Body
        drawCircle(sunX, sunY, 35, 1.0f, 0.85f, 0.0f);

        // Sun Rays
        glColor3f(1.0f, 0.85f, 0.0f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        for(int i=0; i<360; i+=30)
        {
            float rad = i * 3.1416 / 180.0;
            float rStart = 40.0f;
            float rEnd = 65.0f;
            glVertex2f(sunX + rStart*cos(rad), sunY + rStart*sin(rad));
            glVertex2f(sunX + rEnd*cos(rad), sunY + rEnd*sin(rad));
        }
        glEnd();

        // RE-ENABLE LIGHTING
        glEnable(GL_LIGHTING);
    }
    else
    {
        // NIGHT MODE: MOON

        GLfloat lightPos[] = { moonX, moonY, 200.0f, 1.0f };

        GLfloat moonLightColor[] = { 0.1f, 0.1f, 0.2f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, moonLightColor);
        glLightfv(GL_LIGHT0, GL_SPECULAR, moonLightColor);

        GLfloat moonAmbient[] = { 0.05f, 0.05f, 0.1f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, moonAmbient);

        // DRAW THE VISUAL MOON (Unlit)
        glDisable(GL_LIGHTING);

        // Moon Body
        drawCircle(moonX, moonY, 40, 1.0f, 1.0f, 1.0f);

        drawCircle(moonX - 8, moonY - 5, 12, 0.85f, 0.85f, 0.85f);
        drawCircle(moonX + 10, moonY + 8, 8, 0.9f, 0.9f, 0.9f);
        drawCircle(moonX - 5, moonY + 12, 6, 0.88f, 0.88f, 0.88f);

        // RE-ENABLE LIGHTING
        glEnable(GL_LIGHTING);

        // Restore sun light color for next day cycle
        GLfloat sunColor[] = { 1.0f, 0.95f, 0.8f, 1.0f };
        glLightfv(GL_LIGHT0, GL_DIFFUSE, sunColor);
        glLightfv(GL_LIGHT0, GL_SPECULAR, sunColor);

        // stars for night mode
        glDisable(GL_LIGHTING);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        glColor3f(1.0f, 1.0f, 1.0f);

        // Random star positions
        glVertex2f(100, 650);
        glVertex2f(200, 620);
        glVertex2f(300, 660);
        glVertex2f(400, 640);
        glVertex2f(500, 680);
        glVertex2f(600, 630);
        glVertex2f(700, 650);
        glVertex2f(800, 620);
        glVertex2f(900, 640);
        glVertex2f(150, 580);
        glVertex2f(250, 600);
        glVertex2f(350, 580);
        glVertex2f(450, 600);
        glVertex2f(550, 580);
        glVertex2f(650, 600);
        glVertex2f(750, 580);
        glVertex2f(850, 600);
        glVertex2f(950, 580);
        glEnd();
        glEnable(GL_LIGHTING);
    }

    // ===================
    // CLOUDS LAYER
    // ===================

    // Common Lighting & Color Setup
    glEnable(GL_LIGHTING);
    glNormal3f(0.0f, 0.0f, 1.0f);

    float cloudR, cloudG, cloudB;
    if(isDayM2)
    {
        cloudR = 1.0f;
        cloudG = 1.0f;
        cloudB = 1.0f;
    }
    else
    {
        cloudR = 0.75f;
        cloudG = 0.75f;
        cloudB = 0.75f;
    }

    // --- CLOUD 1: Left Side ---
    glPushMatrix();
    glTranslatef(c1_off, 0.0f, 0.0f);
    // Bottom
    drawCircle(118, 520, 16, cloudR, cloudG, cloudB);
    drawCircle(150, 516, 20, cloudR, cloudG, cloudB);
    drawCircle(182, 520, 16, cloudR, cloudG, cloudB);
    // Top
    drawCircle(134, 532, 14, cloudR, cloudG, cloudB);
    drawCircle(166, 532, 14, cloudR, cloudG, cloudB);
    drawCircle(150, 540, 16, cloudR, cloudG, cloudB);
    glPopMatrix();

    // --- CLOUD 2: Center-Left ---
    glPushMatrix();
    glTranslatef(c2_off, 0.0f, 0.0f); //
    // Bottom
    drawCircle(326, 580, 12, cloudR, cloudG, cloudB);
    drawCircle(350, 577, 15, cloudR, cloudG, cloudB);
    drawCircle(374, 580, 12, cloudR, cloudG, cloudB);
    // Top
    drawCircle(338, 589, 11, cloudR, cloudG, cloudB);
    drawCircle(362, 589, 11, cloudR, cloudG, cloudB);
    drawCircle(350, 595, 12, cloudR, cloudG, cloudB);
    glPopMatrix();

    // --- CLOUD 3: Top Center ---
    glPushMatrix();
    glTranslatef(c3_off, 0.0f, 0.0f);
    // Bottom
    drawCircle(522, 650, 14, cloudR, cloudG, cloudB);
    drawCircle(550, 646, 17, cloudR, cloudG, cloudB);
    drawCircle(578, 650, 14, cloudR, cloudG, cloudB);
    // Top
    drawCircle(536, 660, 12, cloudR, cloudG, cloudB);
    drawCircle(564, 660, 12, cloudR, cloudG, cloudB);
    drawCircle(550, 667, 14, cloudR, cloudG, cloudB);
    glPopMatrix();

    // --- CLOUD 4: Right Side ---
    glPushMatrix();
    glTranslatef(c4_off, 0.0f, 0.0f);
    // Bottom
    drawCircle(760, 580, 18, cloudR, cloudG, cloudB);
    drawCircle(800, 575, 25, cloudR, cloudG, cloudB);
    drawCircle(840, 580, 20, cloudR, cloudG, cloudB);
    // Top
    drawCircle(780, 595, 18, cloudR, cloudG, cloudB);
    drawCircle(820, 595, 18, cloudR, cloudG, cloudB);
    drawCircle(800, 605, 20, cloudR, cloudG, cloudB);
    glPopMatrix();

    // --- CLOUD 5: Far Right ---
    glPushMatrix();
    glTranslatef(c5_off, 0.0f, 0.0f);
    // Bottom
    drawCircle(876, 620, 22, cloudR, cloudG, cloudB);
    drawCircle(920, 614, 27, cloudR, cloudG, cloudB);
    drawCircle(964, 620, 22, cloudR, cloudG, cloudB);
    // Top
    drawCircle(898, 636, 20, cloudR, cloudG, cloudB);
    drawCircle(942, 636, 20, cloudR, cloudG, cloudB);
    drawCircle(920, 647, 22, cloudR, cloudG, cloudB);
    glPopMatrix();



    // ==========================================
    // BACKGROUND SILHOUETTES
    // ==========================================

    glColor3f(0.15f, 0.15f, 0.45f); // Indigo Color

    glBegin(GL_QUADS);
    // Far Left
    glVertex2f(0, 302);
    glVertex2f(80, 302);
    glVertex2f(80, 360);
    glVertex2f(0, 360);

    // Left Peak
    glVertex2f(60, 302);
    glVertex2f(150, 302);
    glVertex2f(150, 420);
    glVertex2f(60, 420);

    // Small Connector
    glVertex2f(140, 302);
    glVertex2f(210, 302);
    glVertex2f(210, 380);
    glVertex2f(140, 380);

    // Tall Spire Area
    glVertex2f(200, 302);
    glVertex2f(290, 302);
    glVertex2f(290, 450);
    glVertex2f(200, 450);

    // Wide Block
    glVertex2f(280, 302);
    glVertex2f(380, 302);
    glVertex2f(380, 350);
    glVertex2f(280, 350);

    // Mid-Left Block (Mid-High)
    glVertex2f(370, 302);
    glVertex2f(460, 302);
    glVertex2f(460, 410);
    glVertex2f(370, 410);

    // Center Peak (High)
    glVertex2f(450, 302);
    glVertex2f(540, 302);
    glVertex2f(540, 430);
    glVertex2f(450, 430);

    // Mid-Right (Mid)
    glVertex2f(530, 302);
    glVertex2f(620, 302);
    glVertex2f(620, 390);
    glVertex2f(530, 390);

    // Tall Right Block (High)
    glVertex2f(610, 302);
    glVertex2f(700, 302);
    glVertex2f(700, 440);
    glVertex2f(610, 440);

    // Low Wide connector (Low)
    glVertex2f(690, 302);
    glVertex2f(800, 302);
    glVertex2f(800, 360);
    glVertex2f(690, 360);

    // Far Right Peak (High)
    glVertex2f(790, 302);
    glVertex2f(900, 302);
    glVertex2f(900, 415);
    glVertex2f(790, 415);

    // Edge Block (Mid)
    glVertex2f(890, 302);
    glVertex2f(1000, 302);
    glVertex2f(1000, 380);
    glVertex2f(890, 380);
    glEnd();


    // ==========================================
    // LAYER: GREEN GRASS FIELD
    // ==========================================

    if(isDayM2)
    {
        glColor3f(0.4f, 0.7f, 0.3f); // Bright green for day
    }
    else
    {
        glColor3f(0.25f, 0.5f, 0.2f); // Darker green for night
    }
    glBegin(GL_QUADS);
    glVertex2f(0, 120);
    glVertex2f(1000, 120);
    glVertex2f(1000, 302);
    glVertex2f(0, 302);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0, 120);
    glVertex2f(1000, 120);
    glVertex2f(1000, 302);
    glVertex2f(0, 302);
    glEnd();

    // ==========================================
    // FOOTPATH
    // ==========================================

    // --- Side Face ---

    // Fill
    glColor3f(0.5f, 0.5f, 0.55f);
    glBegin(GL_QUADS);
    glVertex2f(0, 90);
    glVertex2f(1000, 90);
    glVertex2f(1000, 100);
    glVertex2f(0, 100);
    glEnd();

    // 2. Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0, 90);
    glVertex2f(1000, 90);
    glVertex2f(1000, 100);
    glVertex2f(0, 100);
    glEnd();

    // --- Top Face ---

    // Fill
    glColor3f(0.7f, 0.7f, 0.75f);
    glBegin(GL_QUADS);
    glVertex2f(0, 100);
    glVertex2f(1000, 100);
    glVertex2f(1000, 120);
    glVertex2f(0, 120);
    glEnd();

    // 2. Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0, 100);
    glVertex2f(1000, 100);
    glVertex2f(1000, 120);
    glVertex2f(0, 120);
    glEnd();


    // ==========================================
    // ROAD
    // ==========================================

    // --- Main Road Block ---

    glNormal3f(0.0f, 0.0f, 1.0f);

    glColor3f(0.3f, 0.3f, 0.35f);


    for(int i = 0; i < 1000; i += 20)
    {
        glBegin(GL_QUADS);
        glVertex2f(i, 0);
        glVertex2f(i + 20, 0);
        glVertex2f(i + 20, 90);
        glVertex2f(i, 90);
        glEnd();
    }

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 90);
    glVertex2f(0, 90);
    glEnd();

    // ==========================================
    // ROAD STRIPES
    // ==========================================

    glColor3f(1.0f, 1.0f, 1.0f); // White
    glBegin(GL_QUADS);

    for(int i = 20; i < 1000; i += 120)
    {
        glVertex2f(i, 40);
        glVertex2f(i + 60, 40);
        glVertex2f(i + 60, 50);
        glVertex2f(i, 50);
    }

    glEnd();


    // ==========================================
    // THE LAKE COMPLEX
    // ==========================================

    // --- LAYER 1: OUTER PAVEMENT ---

    // Fill
    glColor3f(0.87f, 0.74f, 0.62f); // Beige
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(500, 150);

    glVertex2f(250, 120);
    glVertex2f(130, 205);
    glVertex2f(310, 250);
    glVertex2f(240, 280);
    glVertex2f(310, 290);
    glVertex2f(710, 290);
    glVertex2f(780, 280);
    glVertex2f(720, 250);
    glVertex2f(880, 205);
    glVertex2f(760, 120);
    glVertex2f(250, 120);
    glEnd();

    if(isDayM2)
    {
        glColor3f(0.4f, 0.7f, 0.3f); // Bright green for day (same as grass)
    }
    else
    {
        glColor3f(0.25f, 0.5f, 0.2f); // Darker green for night (same as grass)
    }
    glBegin(GL_TRIANGLES);
    // Left Patch
    glVertex2f(130, 205);
    glVertex2f(310, 250);
    glVertex2f(240, 280);

    // Right Patch
    glVertex2f(880, 205);
    glVertex2f(720, 250);
    glVertex2f(780, 280);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(250, 120);
    glVertex2f(130, 205);
    glVertex2f(310, 250);
    glVertex2f(240, 280);
    glVertex2f(310, 290);
    glVertex2f(710, 290);
    glVertex2f(780, 280);
    glVertex2f(720, 250);
    glVertex2f(880, 205);
    glVertex2f(760, 120);
    glEnd();

    // --- LAYER 2: WATER ---

    // Fill
    glColor3f(0.0f, 0.6f, 0.9f); // Blue
    glBegin(GL_POLYGON);
    glVertex2f(200, 195);
    glVertex2f(500, 240);
    glVertex2f(800, 195);
    glVertex2f(690, 120);
    glVertex2f(310, 120);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    glBegin(GL_LINE_LOOP);
    glVertex2f(200, 195);
    glVertex2f(500, 240);
    glVertex2f(800, 195);
    glVertex2f(690, 120);
    glVertex2f(310, 120);
    glEnd();

    // ==========================================
    // 3 FOUNTAINS (Fixed Loop - Sprays Included)
    // ==========================================

    for (int i = 0; i < 3; i++)
    {
        float x = 400.0f + (i * 100.0f);
        float baseY = 160.0f;

        // --- PEDESTAL ---
        // Lower Base
        glColor3f(0.7f, 0.7f, 0.75f);
        glBegin(GL_QUADS);
        glVertex2f(x - 14, baseY);
        glVertex2f(x + 14, baseY);
        glVertex2f(x + 12, baseY + 10);
        glVertex2f(x - 12, baseY + 10);
        glEnd();

        // Upper Base
        glColor3f(0.55f, 0.55f, 0.6f);
        glBegin(GL_QUADS);
        glVertex2f(x - 10, baseY + 10);
        glVertex2f(x + 10, baseY + 10);
        glVertex2f(x + 8, baseY + 18);
        glVertex2f(x - 8, baseY + 18);
        glEnd();

        // Check if Master Switch is ON
        if(fountainsOnM2)
        {
            glColor3f(0.8f, 0.95f, 1.0f); // Light Blue
            glLineWidth(2.0f);

            // --- STAGE 1: STRAIGHT JETS (Core Water) ---
            if (fountainStageM2 >= 1)
            {
                glBegin(GL_LINES);
                // Center High Jet
                glVertex2f(x, baseY + 18);
                glVertex2f(x, baseY + 95);
                // Inner Fan
                glVertex2f(x, baseY + 18);
                glVertex2f(x - 12, baseY + 85);
                glVertex2f(x, baseY + 18);
                glVertex2f(x + 12, baseY + 85);
                // Outer Fan
                glVertex2f(x, baseY + 18);
                glVertex2f(x - 22, baseY + 65);
                glVertex2f(x, baseY + 18);
                glVertex2f(x + 22, baseY + 65);
                glEnd();
            }

            // ---  SPRAY ARCS  ---

            // STAGE 4: Top High Spray
            if (fountainStageM2 >= 4)
            {
                glBegin(GL_LINE_STRIP);
                for(int j=0; j<=180; j+=10)
                {
                    float rad = j * 3.1416f / 180.0f;
                    glVertex2f(x + 25 * cos(rad), baseY + 70 + 25 * sin(rad));
                }
                glEnd();
            }

            // STAGE 3: Middle Spray
            if (fountainStageM2 >= 3)
            {
                glBegin(GL_LINE_STRIP);
                for(int j=0; j<=180; j+=10)
                {
                    float rad = j * 3.1416f / 180.0f;
                    glVertex2f(x + 35 * cos(rad), baseY + 50 + 20 * sin(rad));
                }
                glEnd();
            }

            // STAGE 2: Low Wide Splash
            if (fountainStageM2 >= 2)
            {
                glBegin(GL_LINE_STRIP);
                for(int j=0; j<=180; j+=10)
                {
                    float rad = j * 3.1416f / 180.0f;
                    glVertex2f(x + 45 * cos(rad), baseY + 30 + 15 * sin(rad));
                }
                glEnd();
            }
        }
    }

    // ==========================================
    // BUILDING 1 (Tall Left Tower + Windows)
    // ==========================================

    // --- SIDE FACE---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.37f, 0.56f, 0.62f);
    glBegin(GL_QUADS);
    glVertex2f(420, 590);
    glVertex2f(430, 580);
    glVertex2f(430, 285);
    glVertex2f(420, 280);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(420, 590);
    glVertex2f(430, 580);
    glVertex2f(430, 285);
    glVertex2f(420, 280);
    glEnd();

    // --- FRONT FACE (Main) ---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.94f, 0.94f, 0.93f);
    glBegin(GL_QUADS);
    glVertex2f(360, 590);
    glVertex2f(420, 590);
    glVertex2f(420, 280);
    glVertex2f(360, 280);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(360, 590);
    glVertex2f(420, 590);
    glVertex2f(420, 280);
    glVertex2f(360, 280);
    glEnd();

    // ==========================================
    // WINDOWS (Controlled by GL_LIGHT2)
    // ==========================================


    if(!isDayM2 && lampsOnM2)
    {
        // VISUAL: Make the window polygons yellow
        glColor3f(1.0f, 0.85f, 0.5f);

        // LIGHT SOURCE: Enable Light 2
        glEnable(GL_LIGHT2);

        // Position
        GLfloat windowPos[] = { 500.0f, 400.0f, 250.0f, 1.0f };
        glLightfv(GL_LIGHT2, GL_POSITION, windowPos);


        GLfloat windowDiffuse[]  = { 0.2f, 0.18f, 0.1f, 1.0f };
        GLfloat windowSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat windowAmbient[]  = { 0.0f, 0.0f, 0.0f, 1.0f };

        glLightfv(GL_LIGHT2, GL_DIFFUSE, windowDiffuse);
        glLightfv(GL_LIGHT2, GL_SPECULAR, windowSpecular);
        glLightfv(GL_LIGHT2, GL_AMBIENT, windowAmbient);

        glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.01f);
        glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.001f);
    }
    else
    {
        // Day mode or lamps off
        glColor3f(0.3f, 0.6f, 0.9f);
        glDisable(GL_LIGHT2);
    }

    glBegin(GL_QUADS);
    for(int row = 0; row < 29; row++)
    {
        float yTop = 575 - (row * 10);
        float yBot = 570 - (row * 10);

        for(int col = 0; col < 3; col++)
        {
            float xLeft = 368 + (col * 16);
            float xRight = 378 + (col * 16);

            glVertex2f(xLeft, yTop);
            glVertex2f(xRight, yTop);
            glVertex2f(xRight, yBot);
            glVertex2f(xLeft, yBot);
        }
    }
    glEnd();

    // Windows Outline (Black)
    glColor3f(0.0f, 0.0f, 0.0f);
    for(int row = 0; row < 29; row++)
    {
        float yTop = 575 - (row * 10);
        float yBot = 570 - (row * 10);

        for(int col = 0; col < 3; col++)
        {
            float xLeft = 368 + (col * 16);
            float xRight = 378 + (col * 16);

            glBegin(GL_LINE_LOOP);
            glVertex2f(xLeft, yTop);
            glVertex2f(xRight, yTop);
            glVertex2f(xRight, yBot);
            glVertex2f(xLeft, yBot);
            glEnd();
        }
    }

    // ==========================================
    // BUILDING 2 (Blue Tower with Windows)
    // ==========================================

    float b2r = 0.07f, b2g = 0.47f, b2b = 0.7f;

    // --- PART 1: MAIN BODY ---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(b2r, b2g, b2b);
    glBegin(GL_QUADS);
    glVertex2f(220, 450);
    glVertex2f(265, 450);
    glVertex2f(265, 295);
    glVertex2f(220, 295);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(220, 450);
    glVertex2f(265, 450);
    glVertex2f(265, 295);
    glVertex2f(220, 295);
    glEnd();

    // --- PART 2: ROOF/TOP DETAIL ---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(b2r, b2g, b2b);
    glBegin(GL_QUADS);
    glVertex2f(227, 460);
    glVertex2f(257, 460);
    glVertex2f(257, 450);
    glVertex2f(227, 450);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(227, 460);
    glVertex2f(257, 460);
    glVertex2f(257, 450);
    glVertex2f(227, 450);
    glEnd();

    // --- WINDOWS ---

    if(!isDayM2 && lampsOnM2)
    {
        // Night mode with lamps on: Warm yellow/orange glow
        glColor3f(1.0f, 0.85f, 0.5f); // Warm yellow/orange
    }
    else
    {
        // Day mode or lamps off: Light Cyan
        glColor3f(0.8f, 0.9f, 1.0f);
    }
    glBegin(GL_QUADS);
    for(int row = 0; row < 12; row++)
    {
        float yTop = 443 - (row * 11);
        float yBot = 432 - (row * 11);

        for(int col = 0; col < 3; col++)
        {
            float xLeft = 225 + (col * 14);
            float xRight = 233 + (col * 14);

            glVertex2f(xLeft, yTop);
            glVertex2f(xRight, yTop);
            glVertex2f(xRight, yBot);
            glVertex2f(xLeft, yBot);
        }
    }
    glEnd();

    // Window Outline (Black)
    glColor3f(0.0f, 0.0f, 0.0f);
    for(int row = 0; row < 12; row++)
    {
        float yTop = 443 - (row * 11);
        float yBot = 432 - (row * 11);

        for(int col = 0; col < 3; col++)
        {
            float xLeft = 225 + (col * 14);
            float xRight = 233 + (col * 14);

            glBegin(GL_LINE_LOOP);
            glVertex2f(xLeft, yTop);
            glVertex2f(xRight, yTop);
            glVertex2f(xRight, yBot);
            glVertex2f(xLeft, yBot);
            glEnd();
        }
    }

    // ==========================================
    // BUILDING 6 (Blue Tapered Building)
    // ==========================================

    // Body

    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.04f, 0.42f, 0.62f);
    glBegin(GL_QUADS);
    glVertex2f(640, 430);
    glVertex2f(680, 430);
    glVertex2f(670, 290);
    glVertex2f(640, 290);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(640, 430);
    glVertex2f(680, 430);
    glVertex2f(670, 290);
    glVertex2f(640, 290);
    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f); // White
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for(int i = 0; i < 15; i++)
    {
        float y = 422.0f - (i * 8.0f);

        glVertex2f(647, y);
        glVertex2f(674, y);
    }
    glEnd();


    // ==========================================
    // BUILDING 3 (Yellow Tower with Double Windows)
    // ==========================================

    // --- SIDE FACE ---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.91f, 0.54f, 0.18f);
    glBegin(GL_QUADS);
    glVertex2f(660, 520);
    glVertex2f(670, 530);
    glVertex2f(670, 280);
    glVertex2f(660, 290);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(660, 520);
    glVertex2f(670, 530);
    glVertex2f(670, 280);
    glVertex2f(660, 290);
    glEnd();

    // --- FRONT FACE (Yellow Main) ---


    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.99f, 0.86f, 0.36f);
    glBegin(GL_QUADS);
    glVertex2f(670, 530);
    glVertex2f(710, 530);
    glVertex2f(710, 280);
    glVertex2f(670, 280);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(670, 530);
    glVertex2f(710, 530);
    glVertex2f(710, 280);
    glVertex2f(670, 280);
    glEnd();

    // ==========================================
    // WINDOW SERIES 1 (Upper)
    // ==========================================

    if(!isDayM2 && lampsOnM2)
    {
        glColor3f(1.0f, 0.75f, 0.3f); // Brighter orange/yellow glow
    }
    else
    {
        glColor3f(0.91f, 0.54f, 0.18f); // Orange Fill (day/default)
    }
    glBegin(GL_QUADS);
    for(int row = 0; row < 8; row++)
    {
        float yTop = 520 - (row * 13);
        float yBot = 515 - (row * 13);

        for(int col = 0; col < 2; col++)
        {
            float xLeft = 675 + (col * 18);
            float xRight = 687 + (col * 18);
            glVertex2f(xLeft, yTop);
            glVertex2f(xRight, yTop);
            glVertex2f(xRight, yBot);
            glVertex2f(xLeft, yBot);
        }
    }
    glEnd();

    // Outline Series 1
    glColor3f(0.0f, 0.0f, 0.0f);
    for(int row = 0; row < 8; row++)
    {
        float yTop = 520 - (row * 13);
        float yBot = 515 - (row * 13);
        for(int col = 0; col < 2; col++)
        {
            float xLeft = 675 + (col * 18);
            float xRight = 687 + (col * 18);
            glBegin(GL_LINE_LOOP);
            glVertex2f(xLeft, yTop);
            glVertex2f(xRight, yTop);
            glVertex2f(xRight, yBot);
            glVertex2f(xLeft, yBot);
            glEnd();
        }
    }

    // ==========================================
    // WINDOW SERIES 2 (Lower)
    // ==========================================

    if(!isDayM2 && lampsOnM2)
    {
        glColor3f(1.0f, 0.75f, 0.3f); // Brighter orange/yellow glow
    }
    else
    {
        glColor3f(0.91f, 0.54f, 0.18f); // Orange Fill (day/default)
    }
    glBegin(GL_QUADS);
    for(int row = 0; row < 8; row++)
    {
        float yTop = 395 - (row * 13);
        float yBot = 390 - (row * 13);

        for(int col = 0; col < 2; col++)
        {
            float xLeft = 675 + (col * 18);
            float xRight = 687 + (col * 18);
            glVertex2f(xLeft, yTop);
            glVertex2f(xRight, yTop);
            glVertex2f(xRight, yBot);
            glVertex2f(xLeft, yBot);
        }
    }
    glEnd();

    // Outline Series 2
    glColor3f(0.0f, 0.0f, 0.0f);
    for(int row = 0; row < 8; row++)
    {
        float yTop = 395 - (row * 13);
        float yBot = 390 - (row * 13);
        for(int col = 0; col < 2; col++)
        {
            float xLeft = 675 + (col * 18);
            float xRight = 687 + (col * 18);
            glBegin(GL_LINE_LOOP);
            glVertex2f(xLeft, yTop);
            glVertex2f(xRight, yTop);
            glVertex2f(xRight, yBot);
            glVertex2f(xLeft, yBot);
            glEnd();
        }
    }

    // ==========================================
    // BUILDING 4 ( Teal Tower)
    // ==========================================

    // Colors
    float t4r = 0.51f, t4g = 0.74f, t4b = 0.78f;
    float t4dr = 0.09f, t4dg = 0.50f, t4db = 0.57f;
    float skyR = 0.0f, skyG = 0.6f, skyB = 0.9f; // Sky Color

    // --- MAIN FRONT BODY ---


    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(t4r, t4g, t4b);
    glBegin(GL_QUADS);
    glVertex2f(275, 605); // 95
    glVertex2f(325, 565); // 135
    glVertex2f(325, 275); // 425
    glVertex2f(275, 275); // 425
    glEnd();
    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(275, 605);
    glVertex2f(325, 565);
    glVertex2f(325, 275);
    glVertex2f(275, 275);
    glEnd();

    // --- SIDE STRIP (Dark) ---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(t4dr, t4dg, t4db);
    glBegin(GL_QUADS);
    glVertex2f(325, 565);
    glVertex2f(340, 550);
    glVertex2f(340, 285);
    glVertex2f(325, 275);
    glEnd();
    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(325, 565);
    glVertex2f(340, 550);
    glVertex2f(340, 285);
    glVertex2f(325, 275);
    glEnd();

    // --- DARK QUAD PATCH ---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(t4dr, t4dg, t4db);
    glBegin(GL_QUADS);
    glVertex2f(280, 590);
    glVertex2f(320, 560);
    glVertex2f(320, 515);
    glVertex2f(280, 545);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(280, 590);
    glVertex2f(320, 560);
    glVertex2f(320, 515);
    glVertex2f(280, 545);
    glEnd();

    // --- LIGHT QUAD PATCH ---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(t4r, t4g, t4b);
    glBegin(GL_QUADS);
    glVertex2f(327, 550);
    glVertex2f(337, 540);
    glVertex2f(337, 500);
    glVertex2f(327, 510);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(327, 550);
    glVertex2f(337, 540);
    glVertex2f(337, 500);
    glVertex2f(327, 510);
    glEnd();



    // --- SKY CUTOUT 1 (Top Left) ---

    if(isDayM2)
    {
        glColor3f(0.0f, 0.6f, 0.9f); // Day sky color
    }
    else
    {
        glColor3f(0.10f, 0.13f, 0.22f); // Night sky color
    }
    glBegin(GL_QUADS);
    glVertex2f(282, 580);
    glVertex2f(290, 572);
    glVertex2f(290, 545);
    glVertex2f(280, 545);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(280, 580);
    glVertex2f(290, 572);
    glVertex2f(290, 545);
    glVertex2f(280, 545);
    glEnd();

    // --- 7. SKY CUTOUT 2 (Top Right) ---

    if(isDayM2)
    {
        glColor3f(0.0f, 0.6f, 0.9f); // Day sky color
    }
    else
    {
        glColor3f(0.10f, 0.13f, 0.22f); // Night sky color
    }
    glBegin(GL_QUADS);
    glVertex2f(295, 570);
    glVertex2f(320, 553);
    glVertex2f(320, 545);
    glVertex2f(295, 545);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(295, 570);
    glVertex2f(320, 553);
    glVertex2f(320, 545);
    glVertex2f(295, 545);
    glEnd();



    // --- HORIZONTAL LINES ---

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    for(int i = 0; i < 20; i++)
    {
        float y = 505 - (i * 10);
        glVertex2f(280, y);
        glVertex2f(320, y);
    }
    glEnd();


    // ==========================================
    // BUILDING 5 (Your Exact Code + Right Extension)
    // ==========================================


    // --- PART 1: MAIN CENTER BODY ---
    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.94f, 0.82f, 0.58f);
    glBegin(GL_QUADS);
    glVertex2f(105, 450);
    glVertex2f(145, 450);
    glVertex2f(145, 270);
    glVertex2f(105, 270);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(105, 450);
    glVertex2f(145, 450);
    glVertex2f(145, 270);
    glVertex2f(105, 270);
    glEnd();

    //Side Strip for main Square
    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.76f, 0.65f, 0.45f); // Dark Beige
    glBegin(GL_QUADS);
    glVertex2f(145, 450);
    glVertex2f(155, 445);
    glVertex2f(155, 275);
    glVertex2f(145, 270);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(145, 450);
    glVertex2f(155, 445);
    glVertex2f(155, 275);
    glVertex2f(145, 270);
    glEnd();

    // --- PART 2: BLACK HORIZONTAL LINES ---
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    for(int i = 0; i < 26; i++)
    {
        float y = 435 - (i * 6);
        glVertex2f(110, y);
        glVertex2f(135, y);
    }
    glEnd();

    // --- PART 3: RIGHT WING ---
    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.94f, 0.82f, 0.58f);
    glBegin(GL_QUADS);
    glVertex2f(128, 445);
    glVertex2f(145, 445);
    glVertex2f(145, 270);
    glVertex2f(128, 270);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(128, 445);
    glVertex2f(145, 445);
    glVertex2f(145, 270);
    glVertex2f(128, 270);
    glEnd();

    // --- PART 4: LEFT WING ---
    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.94f, 0.82f, 0.58f);
    glBegin(GL_QUADS);
    glVertex2f(97, 445);
    glVertex2f(110, 445);
    glVertex2f(110, 270);
    glVertex2f(97, 270);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(97, 445);
    glVertex2f(110, 445);
    glVertex2f(110, 270);
    glVertex2f(97, 270);
    glEnd();

    // --- PART 5: SHADOW STRIP ---
    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.76f, 0.65f, 0.45f); // Dark Beige
    glBegin(GL_QUADS);
    glVertex2f(110, 445);
    glVertex2f(116, 440);
    glVertex2f(116, 270);
    glVertex2f(110, 270);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(110, 445);
    glVertex2f(116, 440);
    glVertex2f(116, 270);
    glVertex2f(110, 270);
    glEnd();

    // --- PART 6: WINDOW SERIES 1 (Left) ---
    glColor3f(0.76f, 0.65f, 0.45f); // Dark Beige
    glBegin(GL_QUADS);
    for(int i = 0; i < 15; i++)
    {
        float yTop = 440 - (i * 11);
        float yBot = 435 - (i * 11);
        glVertex2f(101, yTop);
        glVertex2f(106, yTop);
        glVertex2f(106, yBot);
        glVertex2f(101, yBot);
    }
    glEnd();

    // Outlines
    glColor3f(0.0f, 0.0f, 0.0f);
    for(int i = 0; i < 15; i++)
    {
        float yTop = 440 - (i * 11);
        float yBot = 435 - (i * 11);
        glBegin(GL_LINE_LOOP);
        glVertex2f(101, yTop);
        glVertex2f(106, yTop);
        glVertex2f(106, yBot);
        glVertex2f(101, yBot);
        glEnd();
    }

    // --- PART 7: WINDOW SERIES 2 (Right) ---
    glColor3f(0.76f, 0.65f, 0.45f); //Dark Beige
    glBegin(GL_QUADS);
    for(int i = 0; i < 15; i++)
    {
        float yTop = 440 - (i * 11);
        float yBot = 435 - (i * 11);
        glVertex2f(133, yTop);
        glVertex2f(138, yTop);
        glVertex2f(138, yBot);
        glVertex2f(133, yBot);
    }
    glEnd();

    // Outlines
    glColor3f(0.0f, 0.0f, 0.0f);
    for(int i = 0; i < 15; i++)
    {
        float yTop = 440 - (i * 11);
        float yBot = 435 - (i * 11);
        glBegin(GL_LINE_LOOP);
        glVertex2f(133, yTop);
        glVertex2f(138, yTop);
        glVertex2f(138, yBot);
        glVertex2f(133, yBot);
        glEnd();
    }

    // --- PART 8: RIGHT WING EXTENSION (NEW) ---

    // Fill
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.76f, 0.64f, 0.42f);
    glBegin(GL_QUADS);
    glVertex2f(145, 445);
    glVertex2f(158, 438);
    glVertex2f(158, 275);
    glVertex2f(145, 270);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(145, 445);
    glVertex2f(158, 438);
    glVertex2f(158, 275);
    glVertex2f(145, 270);
    glEnd();

    // ==========================================
    // BUILDING 7 (The "Silver Lance" - KL Style)
    // ==========================================

    // --- MAIN BODY (Metallic Silver) ---


    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.75f, 0.75f, 0.75f); // Silver Grey
    glBegin(GL_QUADS);
    glVertex2f(755, 500);
    glVertex2f(775, 500);
    glVertex2f(790, 290);
    glVertex2f(740, 290);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(755, 500);
    glVertex2f(775, 500);
    glVertex2f(790, 290);
    glVertex2f(740, 290);
    glEnd();

    // --- VERTICAL SPINE (Darker Grey) ---

    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.50f, 0.55f, 0.60f); // Darker Steel
    glBegin(GL_QUADS);
    glVertex2f(760, 500);
    glVertex2f(770, 500);
    glVertex2f(770, 290);
    glVertex2f(760, 290);
    glEnd();

    // Outline Spine
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(760, 500);
    glVertex2f(770, 500);
    glVertex2f(770, 290);
    glVertex2f(760, 290);
    glEnd();

    // --- HORIZONTAL RINGS ---

    glColor3f(0.85f, 0.75f, 0.40f);
    for(int i = 0; i < 5; i++)
    {
        float y = 330.0f + (i * 40.0f);

        float taperFactor = (y - 290) / 210.0f;
        float currentLeft = 740 + (15 * taperFactor);
        float currentRight = 790 - (15 * taperFactor);

        glBegin(GL_QUADS);
        glVertex2f(currentLeft - 2, y + 4);
        glVertex2f(currentRight + 2, y + 4);
        glVertex2f(currentRight + 2, y - 4);
        glVertex2f(currentLeft - 2, y - 4);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(currentLeft - 2, y + 4);
        glVertex2f(currentRight + 2, y + 4);
        glVertex2f(currentRight + 2, y - 4);
        glVertex2f(currentLeft - 2, y - 4);
        glEnd();
    }

    // --- SPIRE) ---
    glColor3f(0.40f, 0.45f, 0.50f); // Dark Steel
    glBegin(GL_TRIANGLES);
    glVertex2f(762, 500);
    glVertex2f(765, 560); // Tall tip
    glVertex2f(768, 500);
    glEnd();

    // Spire Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(762, 500);
    glVertex2f(765, 560);
    glVertex2f(768, 500);
    glEnd();

    // Antenna Line on top
    glBegin(GL_LINES);
    glVertex2f(765, 560);
    glVertex2f(765, 580);
    glEnd();



    // ==========================================
    // KL TOWER
    // ==========================================

    // MAIN TOWER

    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.73f, 0.53f, 0.34f);
    glBegin(GL_QUADS);
    glVertex2f(810, 510);
    glVertex2f(820, 510);
    glVertex2f(826, 278);
    glVertex2f(806, 278);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(810, 510);
    glVertex2f(820, 510);
    glVertex2f(826, 278);
    glVertex2f(806, 278);
    glEnd();

    // LOWER 3RD LAYER

    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.44f, 0.31f, 0.17f);
    glBegin(GL_QUADS);
    glVertex2f(789, 548);
    glVertex2f(842, 548);
    glVertex2f(834, 522);
    glVertex2f(796, 522);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(789, 548);
    glVertex2f(842, 548);
    glVertex2f(834, 522);
    glVertex2f(796, 522);
    glEnd();

    // LOWER 2ND LAYER

    glColor3f(0.66f, 0.40f, 0.26f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(815, 518);

    glVertex2f(796, 522);
    glVertex2f(800, 525);
    glVertex2f(805, 526);
    glVertex2f(810, 526);
    glVertex2f(815, 526);
    glVertex2f(820, 526);
    glVertex2f(825, 526);
    glVertex2f(830, 524);
    glVertex2f(834, 522);
    glVertex2f(830, 520);
    glVertex2f(825, 517);
    glVertex2f(824, 514);
    glVertex2f(823, 513);
    glVertex2f(822, 511);
    glVertex2f(821, 510);
    glVertex2f(810, 510);
    glVertex2f(809, 512);
    glVertex2f(808, 514);
    glVertex2f(806, 516);
    glVertex2f(805, 518);
    glVertex2f(802, 520);
    glVertex2f(800, 522);
    glVertex2f(796, 522);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(796, 522);
    glVertex2f(800, 525);
    glVertex2f(805, 526);
    glVertex2f(810, 526);
    glVertex2f(815, 526);
    glVertex2f(820, 526);
    glVertex2f(825, 526);
    glVertex2f(830, 524);
    glVertex2f(834, 522);
    glVertex2f(830, 520);
    glVertex2f(825, 517);
    glVertex2f(824, 514);
    glVertex2f(823, 513);
    glVertex2f(822, 511);
    glVertex2f(821, 510);
    glVertex2f(810, 510);
    glVertex2f(809, 512);
    glVertex2f(808, 514);
    glVertex2f(806, 516);
    glVertex2f(805, 518);
    glVertex2f(802, 520);
    glVertex2f(800, 522);
    glVertex2f(796, 522);
    glEnd();

    // 6TH LOWER LAYER

    glColor3f(0.57f, 0.39f, 0.27f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(807, 574);
    glVertex2f(809, 575);
    glVertex2f(820, 575);
    glVertex2f(822, 574);
    glVertex2f(824, 574);
    glVertex2f(824, 558);
    glVertex2f(808, 558);
    glVertex2f(807, 574);

    glEnd();
    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(807, 574);
    glVertex2f(809, 575);
    glVertex2f(820, 575);
    glVertex2f(822, 574);
    glVertex2f(824, 574);
    glVertex2f(824, 558);
    glVertex2f(808, 558);
    glVertex2f(807, 574);
    glEnd();

    // 5TH LOWER LAYER

    glColor3f(0.73f, 0.53f, 0.34f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(794, 554);
    glVertex2f(796, 556);
    glVertex2f(798, 557);
    glVertex2f(800, 558);
    glVertex2f(802, 559);
    glVertex2f(804, 560);
    glVertex2f(827, 560);
    glVertex2f(829, 559);
    glVertex2f(831, 558);
    glVertex2f(833, 557);
    glVertex2f(835, 556);
    glVertex2f(837, 555);
    glVertex2f(837, 547);
    glVertex2f(794, 547);
    glVertex2f(794, 554);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(794, 554);
    glVertex2f(796, 556);
    glVertex2f(798, 557);
    glVertex2f(800, 558);
    glVertex2f(802, 559);
    glVertex2f(804, 560);
    glVertex2f(827, 560);
    glVertex2f(829, 559);
    glVertex2f(831, 558);
    glVertex2f(833, 557);
    glVertex2f(835, 556);
    glVertex2f(837, 555);
    glVertex2f(837, 547);
    glVertex2f(794, 547);
    glVertex2f(794, 554);
    glEnd();

    // LOWER 4TH LAYER
    glColor3f(0.73f, 0.53f, 0.34f);

    // --- LEFT HALF ---
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(800, 548);

    glVertex2f(815, 554);
    glVertex2f(808, 553);
    glVertex2f(805, 553);
    glVertex2f(801, 552);
    glVertex2f(798, 551);
    glVertex2f(796, 550);
    glVertex2f(793, 549);
    glVertex2f(792, 548);
    glVertex2f(791, 548);
    glVertex2f(790, 547);
    glVertex2f(789, 546);
    glVertex2f(788, 546);
    glVertex2f(787, 546);

    glVertex2f(790, 542);
    glVertex2f(792, 542);
    glVertex2f(793, 543);
    glVertex2f(796, 544);
    glVertex2f(799, 545);
    glVertex2f(802, 546);
    glVertex2f(805, 547);
    glVertex2f(815, 547);
    glEnd();

    // --- RIGHT HALF ---
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(830, 548);

    glVertex2f(815, 554);
    glVertex2f(823, 553);
    glVertex2f(827, 553);
    glVertex2f(830, 552);
    glVertex2f(832, 551);
    glVertex2f(835, 550);
    glVertex2f(838, 549);
    glVertex2f(841, 547);
    glVertex2f(844, 546);

    glVertex2f(842, 542);
    glVertex2f(839, 543);
    glVertex2f(835, 544);
    glVertex2f(831, 546);
    glVertex2f(827, 547);
    glVertex2f(815, 547);
    glEnd();

    // --- OUTLINE ---
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    // Top Edge Left to Right
    glVertex2f(787, 546);
    glVertex2f(788, 546);
    glVertex2f(789, 546);
    glVertex2f(790, 547);
    glVertex2f(791, 548);
    glVertex2f(792, 548);
    glVertex2f(793, 549);
    glVertex2f(796, 550);
    glVertex2f(798, 551);
    glVertex2f(801, 552);
    glVertex2f(805, 553);
    glVertex2f(808, 553);
    glVertex2f(815, 554);
    glVertex2f(823, 553);
    glVertex2f(827, 553);
    glVertex2f(830, 552);
    glVertex2f(832, 551);
    glVertex2f(835, 550);
    glVertex2f(838, 549);
    glVertex2f(841, 547);
    glVertex2f(844, 546);

    // Bottom Edge Right to Left
    glVertex2f(842, 542);
    glVertex2f(839, 543);
    glVertex2f(835, 544);
    glVertex2f(831, 546);
    glVertex2f(827, 547);
    glVertex2f(815, 547);
    glVertex2f(805, 547);
    glVertex2f(802, 546);
    glVertex2f(799, 545);
    glVertex2f(796, 544);
    glVertex2f(793, 543);
    glVertex2f(792, 542);
    glVertex2f(790, 542);
    glEnd();

    // LOWER 7TH LAYER

    glColor3f(0.57f, 0.39f, 0.27f);
    glBegin(GL_QUADS);
    glVertex2f(814, 624);
    glVertex2f(817, 624);
    glVertex2f(818, 574);
    glVertex2f(813, 574);
    glEnd();
    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(814, 624);
    glVertex2f(817, 624);
    glVertex2f(818, 574);
    glVertex2f(813, 574);
    glEnd();

    // ANTENNA
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(815, 642);
    glVertex2f(816, 642);
    glVertex2f(816, 624);
    glVertex2f(815, 624);
    glEnd();

    // ==========================================
    // MASJID JAMEK
    // ==========================================

    // --- MAIN BUILDING BODY ---

    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.94f, 0.94f, 0.91f);
    glBegin(GL_QUADS);
    glVertex2f(845, 320);
    glVertex2f(990, 320);
    glVertex2f(990, 260);
    glVertex2f(845, 260);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(845, 320);
    glVertex2f(990, 320);
    glVertex2f(990, 260);
    glVertex2f(845, 260);
    glEnd();

    // --- MAIN BUILDING 2ND LAYER ---

    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.94f, 0.94f, 0.91f);
    glBegin(GL_QUADS);
    glVertex2f(867, 343);
    glVertex2f(954, 343);
    glVertex2f(954, 320);
    glVertex2f(867, 320);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(867, 343);
    glVertex2f(954, 343);
    glVertex2f(954, 320);
    glVertex2f(867, 320);
    glEnd();

    // --- MINAR (The Tower) ---

    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.94f, 0.94f, 0.91f);
    glBegin(GL_QUADS);
    glVertex2f(969, 353);
    glVertex2f(984, 353);
    glVertex2f(984, 320);
    glVertex2f(969, 320);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(969, 353);
    glVertex2f(984, 353);
    glVertex2f(984, 320);
    glVertex2f(969, 320);
    glEnd();

    // Layer 2

    glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
    glColor3f(0.45f, 0.55f, 0.56f);
    glBegin(GL_QUADS);
    glVertex2f(965, 362);
    glVertex2f(987, 362);
    glVertex2f(984, 353);
    glVertex2f(969, 353);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(965, 362);
    glVertex2f(987, 362);
    glVertex2f(984, 353);
    glVertex2f(969, 353);
    glEnd();

    // Layer 3
    glColor3f(0.94f, 0.94f, 0.91f);
    glBegin(GL_QUADS);
    glVertex2f(970, 383);
    glVertex2f(982, 383);
    glVertex2f(982, 362);
    glVertex2f(970, 362);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(970, 383);
    glVertex2f(982, 383);
    glVertex2f(982, 362);
    glVertex2f(970, 362);
    glEnd();

    // Layer 4
    glColor3f(0.45f, 0.55f, 0.56f);
    glBegin(GL_QUADS);
    glVertex2f(966, 391);
    glVertex2f(986, 391);
    glVertex2f(982, 383);
    glVertex2f(970, 383);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(966, 391);
    glVertex2f(986, 391);
    glVertex2f(982, 383);
    glVertex2f(970, 383);
    glEnd();

    // Layer 5
    glColor3f(0.94f, 0.94f, 0.91f);
    glBegin(GL_QUADS);
    glVertex2f(971, 413);
    glVertex2f(981, 413);
    glVertex2f(981, 391);
    glVertex2f(971, 391);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(971, 413);
    glVertex2f(981, 413);
    glVertex2f(981, 391);
    glVertex2f(971, 391);
    glEnd();

    // Layer 6 (Top Spire)
    glColor3f(0.94f, 0.94f, 0.91f);

    // Top Needle (Rectangle)
    glBegin(GL_QUADS);
    glVertex2f(975, 422);
    glVertex2f(976, 422);
    glVertex2f(976, 432);
    glVertex2f(975, 432);
    glEnd();

    // Bottom Base (Trapezoid)
    glBegin(GL_QUADS);
    glVertex2f(971, 413);
    glVertex2f(981, 413);
    glVertex2f(976, 422);
    glVertex2f(975, 422);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(971, 413);
    glVertex2f(975, 422);
    glVertex2f(975, 432);
    glVertex2f(976, 432);
    glVertex2f(976, 422);
    glVertex2f(981, 413);
    glEnd();

    // --- GOMBUJ (Dome) ---


    glColor3f(0.94f, 0.94f, 0.91f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(911, 364);

    // --- LEFT SIDE (Going Up) ---
    glVertex2f(873, 343);
    glVertex2f(873, 364);

    glVertex2f(874, 372);
    glVertex2f(876, 376);
    glVertex2f(878, 379);
    glVertex2f(880, 381);
    glVertex2f(883, 384);
    glVertex2f(886, 386);
    glVertex2f(889, 388);
    glVertex2f(893, 390);
    glVertex2f(897, 391);
    glVertex2f(901, 392);
    glVertex2f(906, 393);

    // --- TOP (Flat Peak) ---
    glVertex2f(911, 393);
    glVertex2f(916, 393);

    // --- RIGHT SIDE (Going Down) ---
    glVertex2f(921, 392);
    glVertex2f(925, 391);
    glVertex2f(929, 390);
    glVertex2f(933, 388);
    glVertex2f(936, 386);
    glVertex2f(939, 384);
    glVertex2f(942, 381);
    glVertex2f(944, 379);
    glVertex2f(946, 376);
    glVertex2f(948, 372);

    glVertex2f(949, 364);
    glVertex2f(949, 343);

    glVertex2f(873, 343);
    glEnd();

    // --- OUTLINE ---
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(873, 343);
    glVertex2f(873, 364);
    glVertex2f(874, 372);
    glVertex2f(876, 376);
    glVertex2f(878, 379);
    glVertex2f(880, 381);
    glVertex2f(883, 384);
    glVertex2f(886, 386);
    glVertex2f(889, 388);
    glVertex2f(893, 390);
    glVertex2f(897, 391);
    glVertex2f(901, 392);
    glVertex2f(906, 393);
    glVertex2f(911, 393);
    glVertex2f(916, 393);
    glVertex2f(921, 392);
    glVertex2f(925, 391);
    glVertex2f(929, 390);
    glVertex2f(933, 388);
    glVertex2f(936, 386);
    glVertex2f(939, 384);
    glVertex2f(942, 381);
    glVertex2f(944, 379);
    glVertex2f(946, 376);
    glVertex2f(948, 372);
    glVertex2f(949, 364);
    glVertex2f(949, 343);
    glVertex2f(873, 343);
    glEnd();

    // Gombuj Needle
    glColor3f(0.94f, 0.94f, 0.91f);
    glBegin(GL_TRIANGLES);
    glVertex2f(908, 393);
    glVertex2f(911, 423);
    glVertex2f(913, 393);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(908, 393);
    glVertex2f(911, 423);
    glVertex2f(913, 393);
    glEnd();


    // --- EXTERIOR DOORS ---


    // 2 sets of 3 doors
    for(int s = 0; s < 2; s++)
    {
        for(int i = 0; i < 3; i++)
        {


            float dX = 855.0f + (i * 18.0f);

            if (s == 1)
            {
                dX = 855.0f + 74.0f + (i * 18.0f);
            }

            glColor3f(0.45f, 0.55f, 0.56f);
            glBegin(GL_POLYGON);
            glVertex2f(dX, 260);
            glVertex2f(dX, 301);
            glVertex2f(dX + 6, 306);
            glVertex2f(dX + 11, 301);
            glVertex2f(dX + 11, 260);
            glEnd();

            // Door Outline
            glColor3f(0.0f, 0.0f, 0.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(dX, 260);
            glVertex2f(dX, 301);
            glVertex2f(dX + 6, 306);
            glVertex2f(dX + 11, 301);
            glVertex2f(dX + 11, 260);
            glEnd();
        }
    }

    // ==========================================
    // PETRONAS TWIN TOWERS (Fixed Seams)
    // ==========================================

    for(int t = 0; t < 2; t++)
    {
        float offX = (t == 0) ? 0.0f : 108.0f;

        // --- LAYER 1 ---
        // Q1 (Teal)
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(460 + offX, 510);
        glVertex2f(473 + offX, 512);
        glVertex2f(473 + offX, 275);
        glVertex2f(460 + offX, 275);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(460 + offX, 510);
        glVertex2f(473 + offX, 512);
        glVertex2f(473 + offX, 275);
        glVertex2f(460 + offX, 275);
        glEnd();

        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(473 + offX, 512);
        glVertex2f(489 + offX, 514);
        glVertex2f(489 + offX, 275);
        glVertex2f(473 + offX, 275);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(473 + offX, 512);
        glVertex2f(489 + offX, 514);
        glVertex2f(489 + offX, 275);
        glVertex2f(473 + offX, 275);
        glEnd();

        // Q3 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(489 + offX, 514);
        glVertex2f(505 + offX, 512);
        glVertex2f(505 + offX, 275);
        glVertex2f(489 + offX, 275);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(489 + offX, 514);
        glVertex2f(505 + offX, 512);
        glVertex2f(505 + offX, 275);
        glVertex2f(489 + offX, 275);
        glEnd();

        // Q4 (Teal)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(505 + offX, 512);
        glVertex2f(520 + offX, 510);
        glVertex2f(520 + offX, 275);
        glVertex2f(505 + offX, 275);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(505 + offX, 512);
        glVertex2f(520 + offX, 510);
        glVertex2f(520 + offX, 275);
        glVertex2f(505 + offX, 275);
        glEnd();

        // --- LAYER 2 ---
        // Q1 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(464 + offX, 555);
        glVertex2f(475 + offX, 557);
        glVertex2f(475 + offX, 512);
        glVertex2f(464 + offX, 510);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(464 + offX, 555);
        glVertex2f(475 + offX, 557);
        glVertex2f(475 + offX, 512);
        glVertex2f(464 + offX, 510);
        glEnd();

        // Q2 (Teal)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(475 + offX, 557);
        glVertex2f(489 + offX, 559);
        glVertex2f(489 + offX, 515);
        glVertex2f(475 + offX, 512);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(475 + offX, 557);
        glVertex2f(489 + offX, 559);
        glVertex2f(489 + offX, 515);
        glVertex2f(475 + offX, 512);
        glEnd();

        // Q3 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(489 + offX, 559);
        glVertex2f(502 + offX, 557);
        glVertex2f(502 + offX, 512);
        glVertex2f(489 + offX, 515);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(489 + offX, 559);
        glVertex2f(502 + offX, 557);
        glVertex2f(502 + offX, 512);
        glVertex2f(489 + offX, 515);
        glEnd();

        // Q4 (Teal)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(502 + offX, 557);
        glVertex2f(515 + offX, 555);
        glVertex2f(515 + offX, 510);
        glVertex2f(502 + offX, 512);
        glEnd();
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(502 + offX, 557);
        glVertex2f(515 + offX, 555);
        glVertex2f(515 + offX, 510);
        glVertex2f(502 + offX, 512);
        glEnd();

        // Q1 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(468 + offX, 587);
        glVertex2f(478 + offX, 589);
        glVertex2f(478 + offX, 558);
        glVertex2f(468 + offX, 556);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(468 + offX, 587);
        glVertex2f(478 + offX, 589);
        glVertex2f(478 + offX, 558);
        glVertex2f(468 + offX, 556);
        glEnd();

        // Q2 (Teal)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(478 + offX, 589);
        glVertex2f(489 + offX, 591);
        glVertex2f(489 + offX, 559);
        glVertex2f(478 + offX, 558); // Fixed
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(478 + offX, 589);
        glVertex2f(489 + offX, 591);
        glVertex2f(489 + offX, 559);
        glVertex2f(478 + offX, 558);
        glEnd();

        // Q3 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(489 + offX, 591);
        glVertex2f(501 + offX, 589);
        glVertex2f(501 + offX, 558);
        glVertex2f(489 + offX, 559);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(489 + offX, 591);
        glVertex2f(501 + offX, 589);
        glVertex2f(501 + offX, 558);
        glVertex2f(489 + offX, 559);
        glEnd();

        // Q4 (Teal)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(501 + offX, 589);
        glVertex2f(511 + offX, 587);
        glVertex2f(511 + offX, 556);
        glVertex2f(501 + offX, 558);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(501 + offX, 589);
        glVertex2f(511 + offX, 587);
        glVertex2f(511 + offX, 556);
        glVertex2f(501 + offX, 558);
        glEnd();

        // --- LAYER 4 ---
        // Q1 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(473 + offX, 606);
        glVertex2f(481 + offX, 608);
        glVertex2f(481 + offX, 590);
        glVertex2f(473 + offX, 588);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(473 + offX, 606);
        glVertex2f(481 + offX, 608);
        glVertex2f(481 + offX, 590);
        glVertex2f(473 + offX, 588);
        glEnd();

        // Q2 (Teal)
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(481 + offX, 608);
        glVertex2f(489 + offX, 609);
        glVertex2f(489 + offX, 591);
        glVertex2f(481 + offX, 590);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(481 + offX, 608);
        glVertex2f(489 + offX, 609);
        glVertex2f(489 + offX, 591);
        glVertex2f(481 + offX, 590);
        glEnd();

        // Q3 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(489 + offX, 609);
        glVertex2f(498 + offX, 608);
        glVertex2f(498 + offX, 590);
        glVertex2f(489 + offX, 591);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(489 + offX, 609);
        glVertex2f(498 + offX, 608);
        glVertex2f(498 + offX, 590);
        glVertex2f(489 + offX, 591);
        glEnd();

        // Q4 (Teal)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(498 + offX, 608);
        glVertex2f(507 + offX, 606);
        glVertex2f(507 + offX, 589);
        glVertex2f(498 + offX, 590);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(498 + offX, 608);
        glVertex2f(507 + offX, 606);
        glVertex2f(507 + offX, 589);
        glVertex2f(498 + offX, 590);
        glEnd();

        // --- LAYER 5 ---
        // Q1 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(476 + offX, 620);
        glVertex2f(483 + offX, 620);
        glVertex2f(483 + offX, 609);
        glVertex2f(476 + offX, 608);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(476 + offX, 620);
        glVertex2f(483 + offX, 620);
        glVertex2f(483 + offX, 609);
        glVertex2f(476 + offX, 608);
        glEnd();

        // Q2 (Teal)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(483 + offX, 620);
        glVertex2f(489 + offX, 622);
        glVertex2f(489 + offX, 609);
        glVertex2f(483 + offX, 609);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(483 + offX, 620);
        glVertex2f(489 + offX, 622);
        glVertex2f(489 + offX, 609);
        glVertex2f(483 + offX, 609);
        glEnd();

        // Q3 (Grey)
        glNormal3f(0.0f, 0.0f, 1.0f); // Normal for lighting
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_QUADS);
        glVertex2f(489 + offX, 622);
        glVertex2f(497 + offX, 619);
        glVertex2f(497 + offX, 608);
        glVertex2f(489 + offX, 609);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(489 + offX, 622);
        glVertex2f(497 + offX, 619);
        glVertex2f(497 + offX, 608);
        glVertex2f(489 + offX, 609);
        glEnd();

        // Q4 (Teal)
        glColor3f(0.40f, 0.56f, 0.58f);
        glBegin(GL_QUADS);
        glVertex2f(497 + offX, 619);
        glVertex2f(503 + offX, 620);
        glVertex2f(503 + offX, 607);
        glVertex2f(497 + offX, 608);
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(497 + offX, 619);
        glVertex2f(503 + offX, 620);
        glVertex2f(503 + offX, 607);
        glVertex2f(497 + offX, 608);
        glEnd();



        // --- TRIANGLE FAN (Below Top) ---
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(489 + offX, 625); // Hub

        glVertex2f(480 + offX, 620); // 80
        glVertex2f(480 + offX, 627); // 73
        glVertex2f(482 + offX, 628); // 72
        glVertex2f(484 + offX, 629); // 71
        glVertex2f(495 + offX, 629); // 71
        glVertex2f(497 + offX, 628); // 72
        glVertex2f(499 + offX, 627); // 73
        glVertex2f(499 + offX, 620); // 80
        glVertex2f(480 + offX, 620); // Close
        glEnd();

        // Fan Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(480 + offX, 620);
        glVertex2f(480 + offX, 627);
        glVertex2f(482 + offX, 628);
        glVertex2f(484 + offX, 629);
        glVertex2f(495 + offX, 629);
        glVertex2f(497 + offX, 628);
        glVertex2f(499 + offX, 627);
        glVertex2f(499 + offX, 620);
        glEnd();

        // --- TRIANGLE TOP ---
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_TRIANGLES);
        glVertex2f(484 + offX, 629); // 71
        glVertex2f(489 + offX, 644); // 56
        glVertex2f(497 + offX, 628); // 72
        glEnd();

        // Top Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(484 + offX, 629);
        glVertex2f(489 + offX, 644);
        glVertex2f(497 + offX, 628);
        glEnd();

        // --- CIRCLE ABOVE TOP ---
        glColor3f(0.69f, 0.76f, 0.79f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(489 + offX, 650); // Center
        for(int i = 0; i <= 360; i+=10)
        {
            float theta = i * 3.14159f / 180.0f;
            glVertex2f((489 + offX) + 6 * cos(theta), 650 + 6 * sin(theta));
        }
        glEnd();

        // Circle Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        for(int i = 0; i <= 360; i+=10)
        {
            float theta = i * 3.14159f / 180.0f;
            glVertex2f((489 + offX) + 6 * cos(theta), 650 + 6 * sin(theta));
        }
        glEnd();

        // --- ANTENNA ---

        glColor3f(0.0f, 0.0f, 0.0f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex2f(489 + offX, 650);
        glVertex2f(489 + offX, 680);
        glEnd();
        glLineWidth(1.0f); // Reset width

        // --- LIFT / CENTRAL BODY ---


        // Lift Surface
        glColor3f(0.69f, 0.76f, 0.79f); // Grey Base
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(489 + offX, 394); // Hub

        glVertex2f(473 + offX, 444);
        glVertex2f(475 + offX, 445);
        glVertex2f(477 + offX, 447);
        glVertex2f(480 + offX, 448);
        glVertex2f(499 + offX, 448);
        glVertex2f(501 + offX, 447);
        glVertex2f(503 + offX, 446);
        glVertex2f(505 + offX, 445);

        glVertex2f(505 + offX, 275);
        glVertex2f(473 + offX, 275);
        glVertex2f(473 + offX, 444);
        glEnd();

        // Lift Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(473 + offX, 444);
        glVertex2f(475 + offX, 445);
        glVertex2f(477 + offX, 447);
        glVertex2f(480 + offX, 448);
        glVertex2f(499 + offX, 448);
        glVertex2f(501 + offX, 447);
        glVertex2f(503 + offX, 446);
        glVertex2f(505 + offX, 445);
        glVertex2f(505 + offX, 275);
        glVertex2f(473 + offX, 275);
        glEnd();

        // 20 Horizontal Lines

        glColor3f(0.0f, 0.0f, 0.0f); // Dark Teal Lines
        for(int k = 0; k < 18; k++)
        {
            float yShift = k * 9.0f;

            glBegin(GL_LINE_STRIP);
            glVertex2f(473 + offX, 441 - yShift);
            glVertex2f(475 + offX, 442 - yShift);
            glVertex2f(478 + offX, 443 - yShift);
            glVertex2f(481 + offX, 444 - yShift);
            glVertex2f(497 + offX, 444 - yShift);
            glVertex2f(499 + offX, 443 - yShift);
            glVertex2f(502 + offX, 442 - yShift);
            glVertex2f(505 + offX, 441 - yShift);
            glEnd();
        }
    }

    // ==========================================
    // SKYBRIDGE (Connects the two towers)
    // ==========================================

    // Part 1: Top Bar
    glColor3f(0.69f, 0.76f, 0.79f);
    glBegin(GL_QUADS);
    glVertex2f(514, 455);
    glVertex2f(574, 455);
    glVertex2f(574, 451);
    glVertex2f(514, 451);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP); // Outline
    glVertex2f(514, 455);
    glVertex2f(574, 455);
    glVertex2f(574, 451);
    glVertex2f(514, 451);
    glEnd();

    // Part 2: Glass/Gap
    glColor3f(0.0f, 0.6f, 0.9f);
    glBegin(GL_QUADS);
    glVertex2f(514, 451);
    glVertex2f(574, 451);
    glVertex2f(574, 444);
    glVertex2f(514, 444);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP); // Box Outline
    glVertex2f(514, 451);
    glVertex2f(574, 451);
    glVertex2f(574, 444);
    glVertex2f(514, 444);
    glEnd();

    // Part 3: Bottom Bar
    glColor3f(0.69f, 0.76f, 0.79f);
    glBegin(GL_QUADS);
    glVertex2f(514, 444);
    glVertex2f(574, 444);
    glVertex2f(574, 440);
    glVertex2f(514, 440);

    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP); // Outline
    glVertex2f(514, 444);
    glVertex2f(574, 444);
    glVertex2f(574, 440);
    glVertex2f(514, 440);
    glEnd();

    // Part 4: Center Support/Detail
    glColor3f(0.69f, 0.76f, 0.79f);
    glBegin(GL_QUADS);
    glVertex2f(541, 451);
    glVertex2f(547, 451);
    glVertex2f(547, 444);
    glVertex2f(541, 444);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP); // Outline
    glVertex2f(541, 451);
    glVertex2f(547, 451);
    glVertex2f(547, 444);
    glVertex2f(541, 444);
    glEnd();

    // ===========================
    // SKYBRIDGE SUPPORTS
    // ===========================

    // --- SUPPORT 1 (Left Leg) ---

    glColor3f(0.69f, 0.76f, 0.79f); // Grey
    glBegin(GL_POLYGON);
    glVertex2f(540, 440);
    glVertex2f(543, 440);
    glVertex2f(543, 437);
    glVertex2f(520, 401);
    glVertex2f(520, 406);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(540, 440);
    glVertex2f(543, 440);
    glVertex2f(543, 437);
    glVertex2f(520, 401);
    glVertex2f(520, 406);
    glEnd();

    // --- SUPPORT 2 (Right Leg) ---

    glColor3f(0.69f, 0.76f, 0.79f); // Grey
    glBegin(GL_POLYGON);
    glVertex2f(543, 440);
    glVertex2f(546, 440);
    glVertex2f(568.5f, 406);
    glVertex2f(568.5f, 401);
    glVertex2f(543, 437);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(543, 440);
    glVertex2f(546, 440);
    glVertex2f(568.5f, 406);
    glVertex2f(568.5f, 401);
    glVertex2f(543, 437);
    glEnd();

    // ==========================================
    // SURIA KLCC (Base & Entrance) - Fixed Gap
    // ==========================================


    // --- 1. LEFT WING FRONT ---

    // Shape 1 (Far Left)

    glColor3f(0.976f, 0.839f, 0.510f);
    glBegin(GL_POLYGON);
    glVertex2f(341, 305);
    glVertex2f(405, 297);
    glVertex2f(405, 250);
    glVertex2f(341, 264);
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(341, 305);
    glVertex2f(405, 297);
    glVertex2f(405, 250);
    glVertex2f(341, 264);
    glEnd();


    // Shape 2 (Inner Left)


    glColor3f(0.976f, 0.839f, 0.510f);
    glBegin(GL_POLYGON);
    glVertex2f(405, 297);
    glVertex2f(510, 303);
    glVertex2f(510, 259);
    glVertex2f(405, 250);
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(405, 297);
    glVertex2f(510, 303);
    glVertex2f(510, 259);
    glVertex2f(405, 250);
    glEnd();


    // --- 2. CENTER ENTRANCE STRUCTURE ---


    glColor3f(0.976f, 0.839f, 0.510f); // Main Building Color
    glBegin(GL_QUADS);
    glVertex2f(510, 318); // Top Left
    glVertex2f(576, 318); // Top Right
    glVertex2f(576, 259); // Bottom Right
    glVertex2f(510, 259); // Bottom Left
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(510, 318);
    glVertex2f(576, 318);
    glVertex2f(576, 259);
    glVertex2f(510, 259);
    glEnd();

    // Center Line

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex2f(510, 312);
    glVertex2f(576, 312);
    glEnd();

    // Center Cyan Block


    glColor3f(0.467f, 0.765f, 0.859f); // Cyan
    glBegin(GL_QUADS);
    glVertex2f(510, 305);
    glVertex2f(576, 305);
    glVertex2f(576, 282);
    glVertex2f(510, 282);
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(510, 305);
    glVertex2f(576, 305);
    glVertex2f(576, 282);
    glVertex2f(510, 282);
    glEnd();



    // Vertical Lines in Cyan Block

    glBegin(GL_LINES);
    glVertex2f(532, 305);
    glVertex2f(532, 282);
    glVertex2f(554, 305);
    glVertex2f(555, 282);

    glEnd();



    // Dark Grey Bottom Strip

    glColor3f(0.420f, 0.459f, 0.427f); // Dark Grey
    glBegin(GL_QUADS);
    glVertex2f(510, 276);
    glVertex2f(576, 276);
    glVertex2f(576, 260);
    glVertex2f(510, 260);
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(510, 276);
    glVertex2f(576, 276);
    glVertex2f(576, 260);
    glVertex2f(510, 260);
    glEnd();



    // Pillars inside Dark Grey Strip

    // Left Pillar

    glColor3f(0.976f, 0.839f, 0.510f); // Main Color
    glBegin(GL_QUADS);
    glVertex2f(530, 276);
    glVertex2f(534, 276);
    glVertex2f(534, 260);
    glVertex2f(530, 260);
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(530, 276);
    glVertex2f(534, 276);
    glVertex2f(534, 260);
    glVertex2f(530, 260);
    glEnd();



    // Right Pillar

    glColor3f(0.976f, 0.839f, 0.510f); // Main Color
    glBegin(GL_QUADS);
    glVertex2f(552, 276);
    glVertex2f(556, 276);
    glVertex2f(556, 260);
    glVertex2f(552, 260);
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(552, 276);
    glVertex2f(556, 276);
    glVertex2f(556, 260);
    glVertex2f(552, 260);
    glEnd();

    // --- RIGHT WING FRONT  ---


    glColor3f(0.976f, 0.839f, 0.510f);// Cyan
    glBegin(GL_POLYGON);
    glVertex2f(577, 302);
    glVertex2f(680, 295);
    glVertex2f(680, 247);
    glVertex2f(577, 259);
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(577, 302);
    glVertex2f(680, 295);
    glVertex2f(680, 247);
    glVertex2f(577, 259);
    glEnd();



    // Shape 9 (Far Right)



    glColor3f(0.976f, 0.839f, 0.510f); // Cyan
    glBegin(GL_POLYGON);
    glVertex2f(680, 295);
    glVertex2f(744, 304);
    glVertex2f(744, 263);
    glVertex2f(680, 247);
    glEnd();

    // Outline

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(680, 295);
    glVertex2f(744, 304);
    glVertex2f(744, 263);
    glVertex2f(680, 247);
    glEnd();



    // --- 4. ROOF CONNECTORS ---

    // Connector 1

    glColor3f(0.976f, 0.839f, 0.510f); // Main Color
    glBegin(GL_POLYGON);
    glVertex2f(341, 320);
    glVertex2f(413, 313);
    glVertex2f(413, 296);
    glVertex2f(341, 305);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); // Outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(341, 320); // Changed from 351
    glVertex2f(413, 313);
    glVertex2f(413, 296);
    glVertex2f(341, 305); // Changed from 351
    glEnd();



    // Connector 2

    glColor3f(0.976f, 0.839f, 0.510f); // Main Color
    glBegin(GL_POLYGON);
    glVertex2f(413, 313);
    glVertex2f(510, 318);
    glVertex2f(510, 303);
    glVertex2f(413, 298);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); // Outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(413, 313);
    glVertex2f(510, 318);
    glVertex2f(510, 303);
    glVertex2f(413, 298);
    glEnd();


    // Connector 3

    glColor3f(0.976f, 0.839f, 0.510f); // Main Color
    glBegin(GL_POLYGON);
    glVertex2f(576, 318);
    glVertex2f(673, 311);
    glVertex2f(673, 295);
    glVertex2f(576, 303);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); // Outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(576, 318);
    glVertex2f(673, 311);
    glVertex2f(673, 295);
    glVertex2f(576, 303);
    glEnd();

    // Connector 4

    glColor3f(0.976f, 0.839f, 0.510f); // Main Color
    glBegin(GL_POLYGON);
    glVertex2f(673, 311);
    glVertex2f(733, 317);
    glVertex2f(734, 302);
    glVertex2f(673, 295);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); // Outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(673, 311);
    glVertex2f(733, 317);
    glVertex2f(734, 302);
    glVertex2f(673, 295);
    glEnd();

    // ==========================================
    // ROOF
    // ==========================================

    glColor3f(0.976f, 0.839f, 0.510f); // Beige
    glBegin(GL_TRIANGLE_FAN);

    // Hub
    glVertex2f(540, 321);

    // Vertices
    glVertex2f(341, 320);
    glVertex2f(468, 323);
    glVertex2f(624, 323);
    glVertex2f(733, 317);
    glVertex2f(673, 311);
    glVertex2f(576, 318);
    glVertex2f(510, 318);
    glVertex2f(510, 318); // Duplicate point from list
    glVertex2f(413, 313);
    glVertex2f(341, 320); // Closing loop

    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(341, 320);
    glVertex2f(468, 323);
    glVertex2f(624, 323);
    glVertex2f(733, 317);
    glVertex2f(673, 311);
    glVertex2f(576, 318);
    glVertex2f(510, 318);
    glVertex2f(510, 318);
    glVertex2f(413, 313);
    glVertex2f(341, 320);
    glEnd();

    // --- 5. DOORS ---


    // LEFT DOOR

    // Side 1

    glColor3f(0.584f, 0.655f, 0.671f);
    glBegin(GL_POLYGON);
    glVertex2f(360, 272);
    glVertex2f(368, 273);
    glVertex2f(368, 258);
    glVertex2f(360, 260);

    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(360, 272);
    glVertex2f(368, 273);
    glVertex2f(368, 258);
    glVertex2f(360, 260);
    glEnd();

    // Side 2
    glColor3f(0.584f, 0.655f, 0.671f);
    glBegin(GL_POLYGON);
    glVertex2f(377, 271);
    glVertex2f(387, 273);
    glVertex2f(387, 254);
    glVertex2f(377, 256);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(377, 271);
    glVertex2f(387, 273);
    glVertex2f(387, 254);
    glVertex2f(377, 256);

    glEnd();



    //Door Front
    glColor3f(0.757f, 0.761f, 0.780f);
    glBegin(GL_POLYGON);
    glVertex2f(368, 273);
    glVertex2f(377, 271);
    glVertex2f(377, 256);
    glVertex2f(368, 258);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(368, 273);
    glVertex2f(377, 271);
    glVertex2f(377, 256);
    glVertex2f(368, 258);
    glEnd();

    // Top

    glColor3f(0.757f, 0.761f, 0.780f);
    glBegin(GL_POLYGON);
    glVertex2f(365, 278);
    glVertex2f(387, 273);
    glVertex2f(377, 268);
    glVertex2f(359, 273);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(365, 278);
    glVertex2f(387, 273);
    glVertex2f(377, 268);
    glVertex2f(359, 273);
    glEnd();



    // RIGHT DOOR

    // Side 1

    glColor3f(0.584f, 0.655f, 0.671f);
    glBegin(GL_POLYGON);
    glVertex2f(698, 271);
    glVertex2f(707, 267);
    glVertex2f(707, 253);
    glVertex2f(698, 252);
    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(698, 271);
    glVertex2f(707, 267);
    glVertex2f(707, 253);
    glVertex2f(698, 252);
    glEnd();

    // Side 2

    glColor3f(0.584f, 0.655f, 0.671f);
    glBegin(GL_POLYGON);
    glVertex2f(717, 271);
    glVertex2f(725, 272);
    glVertex2f(725, 258);
    glVertex2f(717, 256);
    glEnd();


    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(717, 271);
    glVertex2f(725, 272);
    glVertex2f(725, 258);
    glVertex2f(717, 256);
    glEnd();

    // Top

    glColor3f(0.757f, 0.761f, 0.780f);
    glBegin(GL_POLYGON);
    glVertex2f(698, 271);
    glVertex2f(721, 275);
    glVertex2f(727, 271);
    glVertex2f(707, 267);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(698, 271);
    glVertex2f(721, 275);
    glVertex2f(727, 271);
    glVertex2f(707, 267);
    glEnd();

    // ==========================================
    // 6. WINDOWS
    // ==========================================

    // --- WINDOW GROUP 1 (Far Left / Far Right) ---

    // Left Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(417, 292);
    glVertex2f(433, 293);
    glVertex2f(433, 286);
    glVertex2f(417, 285);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(417, 292);
    glVertex2f(433, 293);
    glVertex2f(433, 286);
    glVertex2f(417, 285);
    glEnd();

    // Left Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(417, 274);
    glVertex2f(433, 275);
    glVertex2f(433, 268);
    glVertex2f(417, 267);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(417, 274);
    glVertex2f(433, 275);
    glVertex2f(433, 268);
    glVertex2f(417, 267);
    glEnd();

    // Right Top (Mirrored)
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(668, 292);
    glVertex2f(652, 293);
    glVertex2f(652, 286);
    glVertex2f(668, 285);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(668, 292);
    glVertex2f(652, 293);
    glVertex2f(652, 286);
    glVertex2f(668, 285);
    glEnd();

    // Right Bottom (Mirrored)
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(668, 274);
    glVertex2f(652, 275);
    glVertex2f(652, 268);
    glVertex2f(668, 267);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(668, 274);
    glVertex2f(652, 275);
    glVertex2f(652, 268);
    glVertex2f(668, 267);
    glEnd();

    // WINDOW GROUP 2

    // Left Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(433, 293);
    glVertex2f(450, 294);
    glVertex2f(450, 287);
    glVertex2f(433, 286);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(433, 293);
    glVertex2f(450, 294);
    glVertex2f(450, 287);
    glVertex2f(433, 286);
    glEnd();

    // Left Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(433, 275);
    glVertex2f(450, 276);
    glVertex2f(450, 269);
    glVertex2f(433, 268);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(433, 275);
    glVertex2f(450, 276);
    glVertex2f(450, 269);
    glVertex2f(433, 268);
    glEnd();

    // Right Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(652, 293);
    glVertex2f(635, 294);
    glVertex2f(635, 287);
    glVertex2f(652, 286);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(652, 293);
    glVertex2f(635, 294);
    glVertex2f(635, 287);
    glVertex2f(652, 286);
    glEnd();

    // Right Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(652, 275);
    glVertex2f(635, 276);
    glVertex2f(635, 269);
    glVertex2f(652, 268);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(652, 275);
    glVertex2f(635, 276);
    glVertex2f(635, 269);
    glVertex2f(652, 268);
    glEnd();


    // --- WINDOW GROUP 3 ---

    // Left Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(450, 294);
    glVertex2f(468, 295);
    glVertex2f(468, 288);
    glVertex2f(450, 287);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(450, 294);
    glVertex2f(468, 295);
    glVertex2f(468, 288);
    glVertex2f(450, 287);
    glEnd();

    // Left Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(450, 276);
    glVertex2f(468, 277);
    glVertex2f(468, 270);
    glVertex2f(450, 269);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(450, 276);
    glVertex2f(468, 277);
    glVertex2f(468, 270);
    glVertex2f(450, 269);
    glEnd();

    // Right Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(635, 294);
    glVertex2f(617, 295);
    glVertex2f(617, 288);
    glVertex2f(635, 287);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(635, 294);
    glVertex2f(617, 295);
    glVertex2f(617, 288);
    glVertex2f(635, 287);
    glEnd();

    // Right Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(635, 276);
    glVertex2f(617, 277);
    glVertex2f(617, 270);
    glVertex2f(635, 269);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(635, 276);
    glVertex2f(617, 277);
    glVertex2f(617, 270);
    glVertex2f(635, 269);
    glEnd();

    // Window Group 4 Left Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(468, 295);
    glVertex2f(484, 296);
    glVertex2f(484, 289);
    glVertex2f(468, 288);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(468, 295);
    glVertex2f(484, 296);
    glVertex2f(484, 289);
    glVertex2f(468, 288);
    glEnd();

    // Window Group 4 Left Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(468, 277);
    glVertex2f(484, 278);
    glVertex2f(484, 271);
    glVertex2f(468, 270);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(468, 277);
    glVertex2f(484, 278);
    glVertex2f(484, 271);
    glVertex2f(468, 270);
    glEnd();

    // Window Group 4 Right Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(617, 295);
    glVertex2f(601, 296);
    glVertex2f(601, 289);
    glVertex2f(617, 288);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(617, 295);
    glVertex2f(601, 296);
    glVertex2f(601, 289);
    glVertex2f(617, 288);
    glEnd();

    // Window Group 4 Right Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(617, 277);
    glVertex2f(601, 278);
    glVertex2f(601, 271);
    glVertex2f(617, 270);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(617, 277);
    glVertex2f(601, 278);
    glVertex2f(601, 271);
    glVertex2f(617, 270);
    glEnd();

    // Window Group 5 Left Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(484, 296);
    glVertex2f(499, 297);
    glVertex2f(499, 290);
    glVertex2f(484, 289);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(484, 296);
    glVertex2f(499, 297);
    glVertex2f(499, 290);
    glVertex2f(484, 289);
    glEnd();

    // Window Group 5 Left Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(484, 278);
    glVertex2f(499, 279);
    glVertex2f(499, 272);
    glVertex2f(484, 271);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(484, 278);
    glVertex2f(499, 279);
    glVertex2f(499, 272);
    glVertex2f(484, 271);
    glEnd();

    // Window Group 5 Right Top
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(601, 296);
    glVertex2f(586, 297);
    glVertex2f(586, 290);
    glVertex2f(601, 289);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(601, 296);
    glVertex2f(586, 297);
    glVertex2f(586, 290);
    glVertex2f(601, 289);
    glEnd();

    // Window Group 5 Right Bottom
    glColor3f(0.467f, 0.765f, 0.859f);
    glBegin(GL_POLYGON);
    glVertex2f(601, 278);
    glVertex2f(586, 279);
    glVertex2f(586, 272);
    glVertex2f(601, 271);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(601, 278);
    glVertex2f(586, 279);
    glVertex2f(586, 272);
    glVertex2f(601, 271);
    glEnd();

    // ==========================================
    // METRO TRACK & PILLARS (Hardcoded Colors)
    // ==========================================

    // --- 1. MAIN TRACK (Horizontal Strip) ---
    glColor3f(0.67f, 0.675f, 0.65f);
    glBegin(GL_QUADS);
    glVertex2f(0, 336);
    glVertex2f(1000, 336);
    glVertex2f(1000, 325);
    glVertex2f(0, 325);
    glEnd();

    // Track Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0, 336);
    glVertex2f(1000, 336);
    glVertex2f(1000, 325);
    glVertex2f(0, 325);
    glEnd();

    // --- 2. PILLARS & SUPPORTS (Repeated 4 times) ---

    for(int i = 0; i <= 4; i++)
    {
        float xShift = i * 210.0f;

        // --- SUPPORT BASE (Trapezoid) ---

        glColor3f(0.67f, 0.675f, 0.65f);
        glBegin(GL_POLYGON);
        glVertex2f(65 + xShift, 325);
        glVertex2f(95 + xShift, 325);
        glVertex2f(90 + xShift, 313);
        glVertex2f(70 + xShift, 313);
        glEnd();

        // Support Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(65 + xShift, 325);
        glVertex2f(95 + xShift, 325);
        glVertex2f(90 + xShift, 313);
        glVertex2f(70 + xShift, 313);
        glEnd();

        // --- VERTICAL PILLAR ---

        glColor3f(0.67f, 0.675f, 0.65f);
        glBegin(GL_QUADS);
        glVertex2f(74 + xShift, 313);
        glVertex2f(86 + xShift, 313);
        glVertex2f(86 + xShift, 247);
        glVertex2f(74 + xShift, 247);
        glEnd();

        // Pillar Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(74 + xShift, 313);
        glVertex2f(86 + xShift, 313);
        glVertex2f(86 + xShift, 247);
        glVertex2f(74 + xShift, 247);
        glEnd();
    }

    // ============================
    // 3 TREES ON THE LEFT SIDE
    // ============================

    for(int i = 0; i < 3; i++)
    {
        float treeShift = i * 86.0f;

        // --- TRUNK ---
        glColor3f(0.56f, 0.33f, 0.15f);
        glBegin(GL_POLYGON);
        glVertex2f(31 + treeShift, 180);
        glVertex2f(43 + treeShift, 180);
        glVertex2f(44 + treeShift, 135);
        glVertex2f(30 + treeShift, 135);
        glEnd();

        // Trunk Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(31 + treeShift, 180);
        glVertex2f(43 + treeShift, 180);
        glVertex2f(44 + treeShift, 135);
        glVertex2f(30 + treeShift, 135);
        glEnd();

        // --- LOWER FOLIAGE (Big Circle) ---
        drawCircle(37 + treeShift, 204, 33, 0.07f, 0.33f, 0.17f);

        // Lower Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        for(int j=0; j<=360; j++)
        {
            float rad = j * 3.1416 / 180.0;
            glVertex2f((37 + treeShift) + 33 * cos(rad), 204 + 33 * sin(rad));
        }
        glEnd();

        // --- UPPER FOLIAGE (Small Circle) ---
        // CHECK IF MIDDLE TREE (i == 1)
        if (i == 1)
        {
            drawCircle(37 + treeShift, 209, 28, 0.38f, 0.65f, 0.24f);
        }
        else
        {
            // Original Dark Green
            drawCircle(37 + treeShift, 209, 28, 0.07f, 0.55f, 0.27f);
        }
    }

    // ==========================================
    // 3 TREES ON THE RIGHT SIDE
    // ==========================================

    glNormal3f(0.0f, 0.0f, 1.0f);

    for(int i = 0; i < 3; i++)
    {
        float xShift = i * 86.0f;

        // --- TRUNK ---
        glColor3f(0.56f, 0.33f, 0.15f);

        float trunkL = 806 + xShift;
        float trunkR = 818 + xShift;
        float trunkY_Bot = 135;
        float trunkY_Top = 180;
        float step = (trunkY_Top - trunkY_Bot) / 5.0f;

        glBegin(GL_QUADS);
        for(int k=0; k<5; k++)
        {
            float y1 = trunkY_Bot + k*step;
            float y2 = trunkY_Bot + (k+1)*step;

            glVertex2f(trunkL, y1);
            glVertex2f(trunkR, y1);
            glVertex2f(trunkR, y2);
            glVertex2f(trunkL, y2);
        }
        glEnd();

        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(trunkL, trunkY_Top);
        glVertex2f(trunkR, trunkY_Top);
        glVertex2f(819 + xShift, 135);
        glVertex2f(805 + xShift, 135);
        glEnd();

        // --- LOWER FOLIAGE ---
        glColor3f(0.07f, 0.33f, 0.17f);
        drawCircle(812 + xShift, 204, 33, 0.07f, 0.33f, 0.17f);

        // Lower Outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        for(int j=0; j<=360; j+=10)
        {
            float rad = j * 3.1416 / 180.0;
            glVertex2f((812 + xShift) + 33 * cos(rad), 204 + 33 * sin(rad));
        }
        glEnd();

        // --- UPPER FOLIAGE ---
        if (i == 1)
        {
            // Middle Tree Lighter Green
            glColor3f(0.38f, 0.65f, 0.24f);
            drawCircle(812 + xShift, 209, 28, 0.38f, 0.65f, 0.24f);
        }
        else
        {
            // Normal Dark Green
            glColor3f(0.07f, 0.55f, 0.27f);
            drawCircle(812 + xShift, 209, 28, 0.07f, 0.55f, 0.27f);
        }
    }

    // ==========================================
    // MONORAIL / METRO TRAIN
    // ==========================================

    glPushMatrix();
    glTranslatef(trainKLCCX, 0.0f, 0.0f);

    // --- 1. ENGINE / FRONT COACH (Coach 1) ---

    // Main Body
    glColor3f(0.95f, 0.93f, 0.89f);
    glBegin(GL_POLYGON);
    glVertex2f(194, 362);
    glVertex2f(241, 362);
    glVertex2f(241, 359);
    glVertex2f(241, 340);
    glVertex2f(241, 331);
    glVertex2f(189, 331);
    glVertex2f(181, 338);
    glVertex2f(181, 340);
    glVertex2f(181, 343);
    glVertex2f(183, 346);
    glVertex2f(189, 357);
    glVertex2f(191, 359);
    glVertex2f(194, 362);
    glEnd();

    // Outline
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(194, 362);
    glVertex2f(241, 362);
    glVertex2f(241, 359);
    glVertex2f(241, 340);
    glVertex2f(241, 331);
    glVertex2f(189, 331);
    glVertex2f(181, 338);
    glVertex2f(181, 340);
    glVertex2f(181, 343);
    glVertex2f(183, 346);
    glVertex2f(189, 357);
    glVertex2f(191, 359);
    glVertex2f(194, 362);
    glEnd();

    // Inner Designs
    glColor3f(0.87f, 0.16f, 0.13f);
    // Top Stripe
    glBegin(GL_POLYGON);
    glVertex2f(194, 362);
    glVertex2f(241, 362);
    glVertex2f(241, 359);
    glVertex2f(191, 359);
    glEnd();
    // Bottom Stripe
    glBegin(GL_POLYGON);
    glVertex2f(241, 340);
    glVertex2f(241, 331);
    glVertex2f(189, 331);
    glVertex2f(181, 338);
    glVertex2f(181, 340);
    glEnd();

    // Windows

    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange

        glEnable(GL_LIGHT4);
        GLfloat metroPos[] = { 500.0f, 345.0f, 180.0f, 1.0f };
        glLightfv(GL_LIGHT4, GL_POSITION, metroPos);

        // Warm yellow/orange light for metro
        GLfloat metroDiffuse[] = { 1.0f, 0.9f, 0.65f, 1.0f };
        GLfloat metroSpecular[] = { 1.0f, 0.9f, 0.65f, 1.0f };
        GLfloat metroAmbient[] = { 0.35f, 0.3f, 0.2f, 1.0f };
        glLightfv(GL_LIGHT4, GL_DIFFUSE, metroDiffuse);
        glLightfv(GL_LIGHT4, GL_SPECULAR, metroSpecular);
        glLightfv(GL_LIGHT4, GL_AMBIENT, metroAmbient);

        // Attenuation for metro window light
        glLightf(GL_LIGHT4, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT4, GL_LINEAR_ATTENUATION, 0.008f);
        glLightf(GL_LIGHT4, GL_QUADRATIC_ATTENUATION, 0.0004f);
    }
    else
    {
        // Day mode: Normal blue windows
        glColor3f(0.50f, 0.74f, 0.83f);
        glDisable(GL_LIGHT4);
    }

    // Window 1 (Driver) - 4 points provided
    glBegin(GL_POLYGON);
    glVertex2f(189, 357);
    glVertex2f(195, 357);
    glVertex2f(195, 346);
    glVertex2f(183, 346);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f); // Outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(189, 357);
    glVertex2f(195, 357);
    glVertex2f(195, 346);
    glVertex2f(183, 346);
    glEnd();

    // Window 2
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON);
    glVertex2f(215, 357);
    glVertex2f(224, 357);
    glVertex2f(224, 348);
    glVertex2f(215, 348);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f); // Outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(215, 357);
    glVertex2f(224, 357);
    glVertex2f(224, 348);
    glVertex2f(215, 348);
    glEnd();

    // Window 3
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON);
    glVertex2f(228, 357);
    glVertex2f(237, 357);
    glVertex2f(237, 348);
    glVertex2f(228, 348);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f); // Outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(228, 357);
    glVertex2f(237, 357);
    glVertex2f(237, 348);
    glVertex2f(228, 348);
    glEnd();

    // Doors
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON); // Left Panel
    glVertex2f(199, 357);
    glVertex2f(205, 357);
    glVertex2f(205, 340);
    glVertex2f(199, 340);
    glEnd();
    glBegin(GL_POLYGON); // Right Panel
    glVertex2f(205, 357);
    glVertex2f(210, 357);
    glVertex2f(210, 340);
    glVertex2f(205, 340);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(199, 357);
    glVertex2f(210, 357);
    glVertex2f(210, 340);
    glVertex2f(199, 340);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(205, 357);
    glVertex2f(205, 340);
    glEnd(); // Center line

    // --- 2. COACH CONNECTOR 1 ---
    glColor3f(0.30f, 0.31f, 0.27f);
    glBegin(GL_POLYGON);
    glVertex2f(241, 359);
    glVertex2f(248, 359);
    glVertex2f(248, 334);
    glVertex2f(241, 334);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(241, 359);
    glVertex2f(248, 359);
    glVertex2f(248, 334);
    glVertex2f(241, 334);
    glEnd();

    // --- 3. COACH 2 (Middle) ---

    // Body
    glColor3f(0.95f, 0.93f, 0.89f);
    glBegin(GL_POLYGON);
    glVertex2f(248, 362);
    glVertex2f(295, 362);
    glVertex2f(295, 331);
    glVertex2f(248, 331);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(248, 362);
    glVertex2f(295, 362);
    glVertex2f(295, 331);
    glVertex2f(248, 331);
    glEnd();

    // Inner Designs (Red)
    glColor3f(0.87f, 0.16f, 0.13f);
    glBegin(GL_POLYGON); // Top Stripe
    glVertex2f(248, 362);
    glVertex2f(295, 362);
    glVertex2f(295, 359);
    glVertex2f(248, 359);
    glEnd();
    glBegin(GL_POLYGON); // Bottom Stripe
    glVertex2f(248, 340);
    glVertex2f(295, 340);
    glVertex2f(295, 331);
    glVertex2f(248, 331);
    glEnd();

    // Windows (Coach 2)
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON); // Left
    glVertex2f(252, 356);
    glVertex2f(261, 356);
    glVertex2f(261, 348);
    glVertex2f(252, 348);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP); // Left Outline
    glVertex2f(252, 356);
    glVertex2f(261, 356);
    glVertex2f(261, 348);
    glVertex2f(252, 348);
    glEnd();

    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON); // Right
    glVertex2f(281, 356);
    glVertex2f(290, 356);
    glVertex2f(290, 348);
    glVertex2f(281, 348);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP); // Right Outline
    glVertex2f(281, 356);
    glVertex2f(290, 356);
    glVertex2f(290, 348);
    glVertex2f(281, 348);
    glEnd();

    // Doors (Coach 2)
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON); // Left Panel
    glVertex2f(265, 356);
    glVertex2f(271, 356);
    glVertex2f(271, 340);
    glVertex2f(265, 340);
    glEnd();
    glBegin(GL_POLYGON); // Right Panel
    glVertex2f(271, 356);
    glVertex2f(277, 356);
    glVertex2f(277, 340);
    glVertex2f(271, 340);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(265, 356);
    glVertex2f(277, 356);
    glVertex2f(277, 340);
    glVertex2f(265, 340);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(271, 356);
    glVertex2f(271, 340);
    glEnd();

    // --- 4. COACH CONNECTOR 2 ---
    glColor3f(0.30f, 0.31f, 0.27f);
    glBegin(GL_POLYGON);
    glVertex2f(295, 359);
    glVertex2f(302, 359);
    glVertex2f(302, 334);
    glVertex2f(295, 334);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(295, 359);
    glVertex2f(302, 359);
    glVertex2f(302, 334);
    glVertex2f(295, 334);
    glEnd();

    // --- 5. COACH 3 (Replica of Coach 2) ---
    float c3 = 54.0f;

    // Body
    glColor3f(0.95f, 0.93f, 0.89f);
    glBegin(GL_POLYGON);
    glVertex2f(248+c3, 362);
    glVertex2f(295+c3, 362);
    glVertex2f(295+c3, 331);
    glVertex2f(248+c3, 331);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(248+c3, 362);
    glVertex2f(295+c3, 362);
    glVertex2f(295+c3, 331);
    glVertex2f(248+c3, 331);
    glEnd();

    // Red Stripes
    glColor3f(0.87f, 0.16f, 0.13f);
    glBegin(GL_POLYGON);
    glVertex2f(248+c3, 362);
    glVertex2f(295+c3, 362);
    glVertex2f(295+c3, 359);
    glVertex2f(248+c3, 359);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(248+c3, 340);
    glVertex2f(295+c3, 340);
    glVertex2f(295+c3, 331);
    glVertex2f(248+c3, 331);
    glEnd();

    // Windows
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON); // Left
    glVertex2f(252+c3, 356);
    glVertex2f(261+c3, 356);
    glVertex2f(261+c3, 348);
    glVertex2f(252+c3, 348);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(252+c3, 356);
    glVertex2f(261+c3, 356);
    glVertex2f(261+c3, 348);
    glVertex2f(252+c3, 348);
    glEnd();

    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON); // Right
    glVertex2f(281+c3, 356);
    glVertex2f(290+c3, 356);
    glVertex2f(290+c3, 348);
    glVertex2f(281+c3, 348);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(281+c3, 356);
    glVertex2f(290+c3, 356);
    glVertex2f(290+c3, 348);
    glVertex2f(281+c3, 348);
    glEnd();

    // Doors
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON);
    glVertex2f(265+c3, 356);
    glVertex2f(277+c3, 356);
    glVertex2f(277+c3, 340);
    glVertex2f(265+c3, 340);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(265+c3, 356);
    glVertex2f(277+c3, 356);
    glVertex2f(277+c3, 340);
    glVertex2f(265+c3, 340);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(271+c3, 356);
    glVertex2f(271+c3, 340);
    glEnd();

    // --- 6. COACH CONNECTOR 3 ---
    // Coach 3 ends at 295+54 = 349
    glColor3f(0.30f, 0.31f, 0.27f);
    glBegin(GL_POLYGON);
    glVertex2f(349, 359);
    glVertex2f(356, 359);
    glVertex2f(356, 334);
    glVertex2f(349, 334);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(349, 359);
    glVertex2f(356, 359);
    glVertex2f(356, 334);
    glVertex2f(349, 334);
    glEnd();

    // --- 7. ENGINE / REAR COACH (Mirrored Coach 1) ---

    // Body
    glColor3f(0.95f, 0.93f, 0.89f);
    glBegin(GL_POLYGON);
    glVertex2f(403, 362);
    glVertex2f(356, 362);
    glVertex2f(356, 359);
    glVertex2f(356, 340);
    glVertex2f(356, 331);
    glVertex2f(408, 331);
    glVertex2f(416, 338);
    glVertex2f(416, 340);
    glVertex2f(416, 343);
    glVertex2f(414, 346);
    glVertex2f(408, 357);
    glVertex2f(406, 359);
    glVertex2f(403, 362);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(403, 362);
    glVertex2f(356, 362);
    glVertex2f(356, 359);
    glVertex2f(356, 340);
    glVertex2f(356, 331);
    glVertex2f(408, 331);
    glVertex2f(416, 338);
    glVertex2f(416, 340);
    glVertex2f(416, 343);
    glVertex2f(414, 346);
    glVertex2f(408, 357);
    glVertex2f(406, 359);
    glVertex2f(403, 362);
    glEnd();

    // Red Designs
    glColor3f(0.87f, 0.16f, 0.13f);
    glBegin(GL_POLYGON); // Top
    glVertex2f(403, 362);
    glVertex2f(356, 362);
    glVertex2f(356, 359);
    glVertex2f(406, 359);
    glEnd();
    glBegin(GL_POLYGON); // Bottom
    glVertex2f(356, 340);
    glVertex2f(356, 331);
    glVertex2f(408, 331);
    glVertex2f(416, 338);
    glVertex2f(416, 340);
    glEnd();

    // Windows
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    // Rear Driver
    glBegin(GL_POLYGON);
    glVertex2f(408, 357);
    glVertex2f(402, 357);
    glVertex2f(402, 346);
    glVertex2f(414, 346);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(408, 357);
    glVertex2f(402, 357);
    glVertex2f(402, 346);
    glVertex2f(414, 346);
    glEnd();

    // Win 2
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON);
    glVertex2f(382, 357);
    glVertex2f(373, 357);
    glVertex2f(373, 348);
    glVertex2f(382, 348);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(382, 357);
    glVertex2f(373, 357);
    glVertex2f(373, 348);
    glVertex2f(382, 348);
    glEnd();

    // Win 3
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON);
    glVertex2f(369, 357);
    glVertex2f(360, 357);
    glVertex2f(360, 348);
    glVertex2f(369, 348);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(369, 357);
    glVertex2f(360, 357);
    glVertex2f(360, 348);
    glVertex2f(369, 348);
    glEnd();

    // Door
    if(!isDayM2)
    {
        glColor3f(1.0f, 0.9f, 0.6f); // Warm yellow/orange at night
    }
    else
    {
        glColor3f(0.50f, 0.74f, 0.83f); // Normal blue during day
    }
    glBegin(GL_POLYGON);
    glVertex2f(398, 357);
    glVertex2f(387, 357);
    glVertex2f(387, 340);
    glVertex2f(398, 340);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(398, 357);
    glVertex2f(387, 357);
    glVertex2f(387, 340);
    glVertex2f(398, 340);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(392, 357);
    glVertex2f(392, 340);
    glEnd();

    glPopMatrix();

    // >>> Red Car <<<
    drawRedCarKLCC();

    // ==========================================
    // CYBER TRUCK
    // ==========================================

    setHeadlightKLCC(carKLCCX, 50.0f, true);

    drawCybertruckKLCC(carKLCCX, 50.0f, 10.0f, true);





    // SETUP LIGHTS
    setBusHeadlight(busXM2, 5.0f, false);
    drawBusKLCC(busXM2, 5.0f, 1.0f, false);

    // ==========================================
    // LAMP POSTS (Controlled by GL_LIGHT1)
    // ==========================================

    if(!isDayM2 && lampsOnM2)
    {
        // --- CLEANUP: Kill Global Ambient ---
        GLfloat globalDark[] = { 0.05f, 0.05f, 0.05f, 1.0f };
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalDark);

        glDisable(GL_LIGHT2);

        // --- SPOTLIGHT SETTINGS ---
        GLfloat spotDir[]   = { 0.0f, -1.0f, 0.0f };
        GLfloat spotCutoff  = 45.0f;
        GLfloat spotExp     = 2.0f;

        // --- COLOR ---
        GLfloat lampColor[] = { 0.8f, 0.6f, 0.2f, 1.0f };
        GLfloat noAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };

        // --- ATTENUATION ---
        GLfloat kC = 1.0f;
        GLfloat kL = 0.005f;
        GLfloat kQ = 0.0f;

        // --- LIGHT 1  ---
        glEnable(GL_LIGHT1);
        GLfloat pos1[] = { 90.0f, 220.0f, 50.0f, 1.0f };
        glLightfv(GL_LIGHT1, GL_POSITION, pos1);
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, spotDir);
        glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, spotCutoff);
        glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, spotExp);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, lampColor);
        glLightfv(GL_LIGHT1, GL_SPECULAR, lampColor);
        glLightfv(GL_LIGHT1, GL_AMBIENT, noAmbient);
        glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, kC);
        glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, kL);
        glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, kQ);

        // --- LIGHT 2  ---
        glEnable(GL_LIGHT2);
        GLfloat pos2[] = { 430.0f, 220.0f, 50.0f, 1.0f };
        glLightfv(GL_LIGHT2, GL_POSITION, pos2);
        glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, spotDir);
        glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, spotCutoff);
        glLightf(GL_LIGHT2, GL_SPOT_EXPONENT, spotExp);
        glLightfv(GL_LIGHT2, GL_DIFFUSE, lampColor);
        glLightfv(GL_LIGHT2, GL_SPECULAR, lampColor);
        glLightfv(GL_LIGHT2, GL_AMBIENT, noAmbient);
        glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, kC);
        glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, kL);
        glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, kQ);

        // --- LIGHT 3  ---
        glEnable(GL_LIGHT5);
        GLfloat pos3[] = { 940.0f, 220.0f, 50.0f, 1.0f };
        glLightfv(GL_LIGHT5, GL_POSITION, pos3);
        glLightfv(GL_LIGHT5, GL_SPOT_DIRECTION, spotDir);
        glLightf(GL_LIGHT5, GL_SPOT_CUTOFF, spotCutoff);
        glLightf(GL_LIGHT5, GL_SPOT_EXPONENT, spotExp);
        glLightfv(GL_LIGHT5, GL_DIFFUSE, lampColor);
        glLightfv(GL_LIGHT5, GL_SPECULAR, lampColor);
        glLightfv(GL_LIGHT5, GL_AMBIENT, noAmbient);
        glLightf(GL_LIGHT5, GL_CONSTANT_ATTENUATION, kC);
        glLightf(GL_LIGHT5, GL_LINEAR_ATTENUATION, kL);
        glLightf(GL_LIGHT5, GL_QUADRATIC_ATTENUATION, kQ);
    }
    else
    {
        glDisable(GL_LIGHT1);
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT3);

        // Restore Day Ambient
        if(isDayM2)
        {
            GLfloat globalDay[] = { 0.2f, 0.2f, 0.2f, 1.0f };
            glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalDay);
        }
    }

    // ==========================================
    // 2. DRAW ALL POSTS
    // ==========================================
    for (int i = 90; i < 1000; i += 170)
    {
        float x = (float)i;

        // --- POLE ---
        glColor3f(0.18f, 0.18f, 0.22f);
        glBegin(GL_QUADS);
        glVertex2f(x - 3, 120);
        glVertex2f(x + 3, 120);
        glVertex2f(x + 3, 210);
        glVertex2f(x - 3, 210);
        glEnd();

        // --- HEAD ---
        glColor3f(0.22f, 0.22f, 0.28f);
        glBegin(GL_QUADS);
        glVertex2f(x - 8, 210);
        glVertex2f(x + 8, 210);
        glVertex2f(x + 8, 225);
        glVertex2f(x - 8, 225);
        glEnd();

        // --- BULB VISUAL ---
        if(isDayM2 || !lampsOnM2)
        {
            glColor3f(0.4f, 0.4f, 0.4f); // Off
        }
        else
        {
            // Bulb glows orange to match the light
            glColor3f(1.0f, 0.9f, 0.2f);
        }

        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, 222);
        for (int j = 0; j <= 360; j+=20)
        {
            float rad = j * 3.1416f / 180.0f;
            glVertex2f(x + 6 * cos(rad), 222 + 6 * sin(rad));
        }
        glEnd();
    }

}





void selectKeyboard(unsigned char key, int x, int y)
{


    // Day/Night Toggle
    if(key == 'd' || key == 'D')
    {
        isDayM2 = true;
        glutPostRedisplay();
    }
    if(key == 'n' || key == 'N')
    {
        isDayM2 = false;
        glutPostRedisplay();
    }

    // Lamp Toggle
    if(key == 'l' || key == 'L')
    {
        lampsOnM2 = !lampsOnM2;
        glutPostRedisplay();
    }

    // Fountain Toggle
    if(key == 'f' || key == 'F')
    {
        fountainsOnM2 = !fountainsOnM2; // Just switch the flag

        if (fountainsOnM2)
        {
            fountainStageM2 = 0; // Reset animation to start

        }
        glutPostRedisplay();
    }

}

void selectSpecialKeys(int key, int x, int y)
{

    // -----------------------------
    // 1. TRAIN SPEED (UP/DOWN)
    // -----------------------------
    if (key == GLUT_KEY_UP)
    {
        trainKLCCSpeed += 0.5f; // Train goes faster
    }

    if (key == GLUT_KEY_DOWN)
    {
        trainKLCCSpeed -= 0.5f; // Train slows down

        if (trainKLCCSpeed < 0.1f) trainKLCCSpeed = 0.0f;
    }

    if (key == GLUT_KEY_PAGE_UP)
    {
        carKLCCSpeed += 0.5f;
    }

    if (key == GLUT_KEY_PAGE_DOWN)
    {
        carKLCCSpeed -= 0.5f;

        if (carKLCCSpeed < 0.0f)
        {
            carKLCCSpeed = 0.0f;
        }
    }

    if( key == GLUT_KEY_HOME)
    {
        busSpeedM2 += 0.5f;
    }

    if (key == GLUT_KEY_END)
    {
        busSpeedM2 -= 0.5f;

        if (busSpeedM2 < 0.0f)
        {
            busSpeedM2 = 0.0f;
        }
    }

    // -----------------------------------
    // 2. SUN & MOON SPEED (LEFT/RIGHT)
    // -----------------------------------

    if (isDayM2)
    {
        // === DAY MODE:  ===
        if (key == GLUT_KEY_RIGHT)
        {
            sunSpeedM2 += 0.5f;
        }
        if (key == GLUT_KEY_LEFT)
        {
            sunSpeedM2 -= 0.5f;
            if (sunSpeedM2 < 0.1f) sunSpeedM2 = 0.1f;
        }
    }
    else
    {
        // === NIGHT MODE: ===
        if (key == GLUT_KEY_RIGHT)
        {
            moonSpeedM2 += 0.5f;
        }
        if (key == GLUT_KEY_LEFT)
        {
            moonSpeedM2 -= 0.5f;
            if (moonSpeedM2 < 0.1f) moonSpeedM2 = 0.1f;
        }

        glutPostRedisplay();
    }
}

void selectMouse(int button, int state, int x, int y)
{

    // Left Click: Pause/Resume Train
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        isTrainPausedM2 = !isTrainPausedM2;
    }

    // >>> RIGHT CLICK: PAUSE/RESUME SUN & MOON <<<
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    {
        isSunMoonPausedM2 = !isSunMoonPausedM2;
    }


}


void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glDisable(GL_LIGHTING);


    Mohaiminul();

    glutSwapBuffers();
}

int main(int argc, char** argv)
{

    cout<<"********** >>> Keyboard & Mouse Controls <<< **********"<<endl;

    cout<<"Press 'd' or 'D' for Day Mode"<<endl;
    cout<<"Press 'n' or 'N' for Night Mode"<<endl;
    cout<<"Press 'l' or 'L'           : Toggle Street Lamps"<<endl;
    cout<<"Press 'f' or 'F'           : Toggle Fountains"<<endl;
    cout<<"Press key_up / key_down    : Metro Train Speed"<<endl;
    cout<<"Press key_left / key_right : Sun/Moon Speed"<<endl;
    cout<<"Mouse Left Click           : Pause/Resume Metro Train"<<endl;
    cout<<"Mouse Right Click          : Pause/Resume Sun/Moon"<<endl;
    cout<<"Page Up / Page Down        : CyberTruck Speed Control"<<endl;
    cout<<"Home / End                 : Bus Speed Control"<<endl;

    // --- Window Initialization ---
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_MULTISAMPLE);
    glutInitWindowSize(1000, 700);
    glutInitWindowPosition(200, 50);
    glutCreateWindow("Going Through Places - A Journey By Car (Mohaiminul)");

    // --- Graphics & Smoothing Setup ---
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_POLYGON_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    // Shade Model:
    glShadeModel(GL_SMOOTH);

    glEnable(GL_LIGHTING);


    glEnable(GL_LIGHT0);   // Sun/Moon
    glEnable(GL_LIGHT1);   // Street Lamps Group 1
    glEnable(GL_LIGHT2);   // Street Lamps Group 2
    glEnable(GL_LIGHT3);   // CyberTruck Headlight

    glEnable(GL_COLOR_MATERIAL);

    // Set Initial Light Properties
    GLfloat sunColor[] = { 1.0f, 0.95f, 0.8f, 1.0f }; // Warm sunlight
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sunColor);
    glLightfv(GL_LIGHT0, GL_SPECULAR, sunColor);

    // Ambient Light
    GLfloat ambientColor[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientColor);

    // --- Projection Setup ---
    glClearColor(0, 0, 0, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1000, 0, 700);

    // --- Callback Registration ---
    glutDisplayFunc(display);


    // Timers: Mohaiminul (KLCC scene)
    glutTimerFunc(16, updateSunM2, 0);
    glutTimerFunc(16, updateMoonM2, 0);
    glutTimerFunc(0, updateTrainKLCC, 0);
    glutTimerFunc(0, updateCloudsKLCC, 0);
    glutTimerFunc(0, updateFountainAnimM2, 0);
    glutTimerFunc(0, updateCarKLCC, 0);
    glutTimerFunc(20, updateBusKLCC, 0);
    glutTimerFunc(20, updateRedCarKLCC, 0);

    // Input Callbacks
    glutKeyboardFunc(selectKeyboard);
    glutSpecialFunc(selectSpecialKeys);
    glutMouseFunc(selectMouse);

    glutMainLoop();

    return 0;
}

