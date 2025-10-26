#include "object.h"
#include "math.h"

Object::Object(){};

Object::Object(GLfloat x, GLfloat y,
			   GLfloat xVel, GLfloat yVel){
	this->x = x;
	this->y = y;
	this->xVel = xVel;
	this->yVel = yVel;
}
void Object::drawPoint(GLfloat size){
	glPushMatrix();
	glPointSize(size);
	glBegin(GL_POINTS);
		glVertex2i(this->x, this->y);
	glEnd();
	glPopMatrix();
}
void Object::translate(GLfloat tx, GLfloat ty){
	this->x = this->x + tx;
	this->y = this->y + ty;
}
void Object::rotate(GLfloat centerX, GLfloat centerY,
	 			    GLfloat radius, GLfloat& angle){
	this->x = centerX + radius*cos(angle * PI / 180);
	this->y = centerY + radius*sin(angle * PI / 180);
	if(angle < 360){
		angle++;
	}
	else{
		angle = 0.0;
	}
}
void Object::scale(GLfloat factor){
	this->size = this->size*factor;
}
