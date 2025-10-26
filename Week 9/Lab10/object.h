#ifndef __OBJECT_H__
#define __OBJECT_H__
#include <GL/glut.h>

#define PI 3.14159265

class Object{
public:
	Object();
	Object(GLfloat x, GLfloat y, 
	       GLfloat xVel, GLfloat yVel);
	       
	void drawPoint(GLfloat size);
	
	void translate(GLfloat tx, GLfloat ty);
	
	void rotate(GLfloat centerX, GLfloat centerY,
	 			GLfloat radius, GLfloat& angle);
	
	void scale(GLfloat factor);
	
	GLfloat x, y, xVel, yVel, size;
};
#endif
