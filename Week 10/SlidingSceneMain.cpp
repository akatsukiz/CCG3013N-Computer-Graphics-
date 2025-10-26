#include <GL/glut.h>
#include <cmath>

// Global variables
bool buttonPressed = false;
float buttonGlow = 0.0f; // Glow intensity
float fadeAlpha = 0.0f; // For fading transition (0.0 to 1.0)
int currentScene = 1; // Track the current scene
bool transitioning = false; // Is the scene transitioning?
float transitionProgress = 0.0f; // Horizontal transition progress (0 to 1)

// Function to draw a glowing button
void drawButton(float x, float y, float width, float height, float glow) {
    // Draw glowing effect
    glColor4f(1.0f, 1.0f, 0.0f, glow); // Yellow glow with alpha
    glBegin(GL_QUADS);
    glVertex2f(x - 0.02f, y - 0.02f);
    glVertex2f(x + width + 0.02f, y - 0.02f);
    glVertex2f(x + width + 0.02f, y + height + 0.02f);
    glVertex2f(x - 0.02f, y + height + 0.02f);
    glEnd();

    // Draw button itself
    glColor3f(0.2f, 0.6f, 1.0f); // Blue button
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

// Function to draw scene 1
void drawScene1() {
    glColor3f(0.8f, 0.8f, 0.8f); // Light gray background
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -1.0f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(-1.0f, 1.0f);
    glEnd();

    drawButton(-0.2f, -0.1f, 0.4f, 0.2f, buttonGlow); // Button in Scene 1
}

// Function to draw scene 2
void drawScene2() {
    glColor3f(0.3f, 0.5f, 0.8f); // Blue background
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -1.0f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(-1.0f, 1.0f);
    glEnd();
}

// Display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    if (transitioning) {
        // Fade and slide effect
        glPushMatrix();
        glTranslatef(-1.0f + 2.0f * transitionProgress, 0.0f, 0.0f);

        if (currentScene == 1) {
            drawScene1();
        } else {
            drawScene2();
        }

        glPopMatrix();

        // Apply fade overlay
        glColor4f(0.0f, 0.0f, 0.0f, fadeAlpha); // Black overlay with alpha
        glBegin(GL_QUADS);
        glVertex2f(-1.0f, -1.0f);
        glVertex2f(1.0f, -1.0f);
        glVertex2f(1.0f, 1.0f);
        glVertex2f(-1.0f, 1.0f);
        glEnd();
    } else {
        // Draw the current scene
        if (currentScene == 1) {
            drawScene1();
        } else {
            drawScene2();
        }
    }

    glutSwapBuffers();
}

// Timer callback for smooth transitions
void updateTransition(int value) {
    if (transitioning) {
        transitionProgress += 0.02f;
        fadeAlpha += 0.02f;

        if (transitionProgress >= 1.0f) {
            transitioning = false;
            currentScene = (currentScene == 1) ? 2 : 1;
            transitionProgress = 0.0f;
            fadeAlpha = 0.0f;
        }

        glutPostRedisplay();
        glutTimerFunc(16, updateTransition, 0);
    }
}

// Function to start the transition
void startTransition(int value) {
    transitioning = true;
    updateTransition(0);
}

// Idle function for glowing effect
void idle() {
    if (buttonPressed) {
        buttonGlow = fmin(buttonGlow + 0.02f, 1.0f); // Increase glow
    } else {
        buttonGlow *= 0.9f; // Gradually fade glow
    }

    glutPostRedisplay();
}

// Mouse function to detect button press
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        buttonPressed = true;
        glutTimerFunc(3000, startTransition, 0); // Start transition in 3 seconds
    } else if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) {
        buttonPressed = false;
    }
}

// OpenGL initialization
void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Smart Home Panel");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}
