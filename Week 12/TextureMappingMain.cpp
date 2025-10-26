#include <GL/glut.h>

const int textureWidth = 64;
const int textureHeight = 64;
GLubyte checkerboard[textureWidth][textureHeight][3];

GLuint textureID;

void generateCheckerboardTexture() {
    for (int i = 0; i < textureWidth; ++i) {
        for (int j = 0; j < textureHeight; ++j) {
            int checker = ((i / 8) % 2 == (j / 8) % 2) ? 255 : 0;
            checkerboard[i][j][0] = (GLubyte)checker;
            checkerboard[i][j][1] = (GLubyte)checker;
            checkerboard[i][j][2] = (GLubyte)checker;
        }
    }
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);

    generateCheckerboardTexture();

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, textureWidth, textureHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, checkerboard);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glBindTexture(GL_TEXTURE_2D, textureID);

    glBegin(GL_QUADS);
    // Map the texture multiple times over the quad
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, -2.0f, 0.0f); // Bottom-left
    glTexCoord2f(4.0f, 0.0f); glVertex3f( 2.0f, -2.0f, 0.0f); // Bottom-right
    glTexCoord2f(4.0f, 4.0f); glVertex3f( 2.0f,  2.0f, 0.0f); // Top-right
    glTexCoord2f(0.0f, 4.0f); glVertex3f(-2.0f,  2.0f, 0.0f); // Top-left
    glEnd();

    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Texture Wrapping Example");

    init();

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

