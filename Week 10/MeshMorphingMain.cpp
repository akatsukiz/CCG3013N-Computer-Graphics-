#include <GL/glut.h>
#include <cmath>

// Mesh resolution
const int rows = 10, cols = 10;

// Mesh vertex positions
float sourceMesh[rows][cols][2];
float targetMesh[rows][cols][2];
float currentMesh[rows][cols][2];

// Morphing factor
float t = 0.0f;

// Timer interval
int interval = 16; // ~60 FPS

void initializeMeshes() {
    // Initialize the source mesh (square)
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            sourceMesh[i][j][0] = -1.0f + 2.0f * j / (cols - 1); // X-coordinate
            sourceMesh[i][j][1] = -1.0f + 2.0f * i / (rows - 1); // Y-coordinate
        }
    }

    // Initialize the target mesh (circle)
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            float x = -1.0f + 2.0f * j / (cols - 1);
            float y = -1.0f + 2.0f * i / (rows - 1);
            float distance = sqrt(x * x + y * y);
            if (distance > 1.0f) distance = 1.0f; // Clamp to circle boundary
            targetMesh[i][j][0] = x * distance;
            targetMesh[i][j][1] = y * distance;
        }
    }

    // Initialize the current mesh to the source mesh
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            currentMesh[i][j][0] = sourceMesh[i][j][0];
            currentMesh[i][j][1] = sourceMesh[i][j][1];
        }
    }
}

void interpolateMesh() {
    // Interpolate between source and target meshes
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            currentMesh[i][j][0] = (1 - t) * sourceMesh[i][j][0] + t * targetMesh[i][j][0];
            currentMesh[i][j][1] = (1 - t) * sourceMesh[i][j][1] + t * targetMesh[i][j][1];
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the current mesh
    glColor3f(0.0f, 0.0f, 1.0f); // Blue color
    glBegin(GL_LINES);
    // Horizontal lines
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols - 1; ++j) {
            glVertex2f(currentMesh[i][j][0], currentMesh[i][j][1]);
            glVertex2f(currentMesh[i][j + 1][0], currentMesh[i][j + 1][1]);
        }
    }
    // Vertical lines
    for (int j = 0; j < cols; ++j) {
        for (int i = 0; i < rows - 1; ++i) {
            glVertex2f(currentMesh[i][j][0], currentMesh[i][j][1]);
            glVertex2f(currentMesh[i + 1][j][0], currentMesh[i + 1][j][1]);
        }
    }
    glEnd();

    glutSwapBuffers();
}

void timer(int value) {
    // Increment the morphing factor
    t += 0.01f;
    if (t > 1.0f) t = 0.0f;

    interpolateMesh(); // Update the mesh
    glutPostRedisplay(); // Redraw the scene
    glutTimerFunc(interval, timer, 0); // Register the next timer event
}

void init() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // White background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0); // 2D coordinate system
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Mesh-Based Morphing");

    init();
    initializeMeshes();
    glutDisplayFunc(display);
    glutTimerFunc(interval, timer, 0);
    glutMainLoop();

    return 0;
}

