#include <GL/glut.h>
#include <GL/glui.h>

// Global variables
GLUI *glui;
int checkbox_state = 0;

// Callback function for button
void button_callback(int id) { // Accept an int parameter
    printf("Button pressed! ID: %d\n", id);
}

// Main display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glFlush();
}

// Reshape function
void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)width / (float)height, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Main function
int main(int argc, char **argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(400, 400);
    glutCreateWindow("Simple GLUI Example");

    // Initialize GLUI
    glui = GLUI_Master.create_glui("GLUI Control Panel");

    // Add a checkbox
    GLUI_Checkbox *checkbox = glui->add_checkbox("Checkbox", &checkbox_state);

    // Add a button with the corrected callback
    glui->add_button("Press Me", 0, button_callback);

    // Set display and reshape functions
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    // Start the main GLUT loop
    GLUI_Master.set_glutIdleFunc(NULL);
    glutMainLoop();

    return 0;
}
