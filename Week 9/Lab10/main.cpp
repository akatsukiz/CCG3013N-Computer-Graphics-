#include <windows.h>
#include <math.h>
#include <gl/glut.h>
#include "object.h"

#define PI 3.14159265
GLfloat angle = 0.0;

using namespace std;

Object sprite01 = Object(400, 300, 0.1, 0.1);
Object sprite02 = Object(400, 300, 0.1, 0.1);
Object sprite03 = Object(400, 300, 0.1, 0.1);

void drawPoint(GLint x, GLint y, GLfloat size){
	glPushMatrix();
	glPointSize(size);
	glBegin(GL_POINTS);
		glVertex2i(x, y);
	glEnd();	
	glPopMatrix();
}

void drawLine(GLint x1, GLint y1,
			  GLint x2, GLint y2){
	glPushMatrix();
	glBegin(GL_LINES);
		glVertex2i(x1, y1);
		glVertex2i(x2, y2);
	glEnd();
	glPopMatrix();
}

void drawTriangle(GLint x1, GLint y1,
				  GLint x2, GLint y2,
				  GLint x3, GLint y3){
	glPushMatrix();
	glBegin(GL_TRIANGLES);
		glVertex2i(x1, y1);
		glVertex2i(x2, y2);
		glVertex2i(x3, y3);
	glEnd();
	glPopMatrix();
}

void drawRegularPolygon(GLint x, GLint y,
						GLint radius, GLint side,
						GLfloat orientation){
	glPushMatrix();
	GLint xp, yp;
	glBegin(GL_POLYGON);
		for(int i=0; i<side; i++){
			xp = (int)(x + radius * cos(orientation + 2*PI/side*i));
			yp = (int)(y + radius * sin(orientation + 2*PI/side*i));
			glVertex2i(xp, yp);
		}
	glEnd();
	glPopMatrix();
}

void renderScene(){
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // white background color
	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, 800, 0, 600); // Cartesian coordinates system
	
	glClear(GL_COLOR_BUFFER_BIT);
	
	// Sprite01 translate
	glColor3f(1.0f, 0.0f, 0.0f); // Set brush color to red.
	sprite01.drawPoint(5.0);
	sprite01.translate(sprite01.xVel, 0.0);
	if(sprite01.x >= 800){
		sprite01.x = 0.0;
	}
	
	// Sprite02 rotation
	sprite02.drawPoint(10.0);
	sprite02.rotate(400,300,100,angle);
	
	// Sprite03 scale
	glColor3f(0.0f, 0.0f, 1.0f); // Set brush color to blue.
	sprite03.drawPoint(sprite03.size);
	sprite03.scale(1.01);
	if(sprite03.size > 200){
		sprite03.size = 1.0;
	}
	
	glColor3f(0.0f, 1.0f, 0.0f); // Set brush color to green.
	drawTriangle(0, 0, 0, 100, 100, 100);
	
	// drawRegularPolygon(400, 300, 50, 500, 0);
	
	glColor3f(0.0f, 1.0f, 1.0f); // Set brush color to cyan.
	drawLine(5, 5, 300, 300);
	
	glFlush();
	glutSwapBuffers();
	glutPostRedisplay();	
}

int main(){
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(800,600);
	glutInitWindowPosition(50, 50);
	glutCreateWindow("Animation");
	
	sprite03.size = 1.0;
	
	glutDisplayFunc(renderScene);
	glutMainLoop();
	
	system("PAUSE");
	return 0;
}
