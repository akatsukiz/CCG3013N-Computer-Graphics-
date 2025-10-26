#include <GL/glut.h>
#include <cmath>
#include <string>
#include "Graphics.h"

// Color constants
const float LOGO_GREY_R = 0.45f;  
const float LOGO_GREY_G = 0.45f;  
const float LOGO_GREY_B = 0.45f;  
const float LOGO_BLUE_R = 0.22f;  
const float LOGO_BLUE_G = 0.71f;  
const float LOGO_BLUE_B = 1.0f;

void setColor(float r, float g, float b) {
    glColor3f(r, g, b);
}

void drawFilledCircle(float cx, float cy, float r, int num_segments) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= num_segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void drawRoundedRectangle(float x, float y, float width, float height, float radius) {
    // Draw the main rectangle
    glBegin(GL_QUADS);
    glVertex2f(x + radius, y);
    glVertex2f(x + width - radius, y);
    glVertex2f(x + width - radius, y + height);
    glVertex2f(x + radius, y + height);
    glEnd();

    // Draw two smaller rectangles to fill the sides
    glBegin(GL_QUADS);
    glVertex2f(x, y + radius);
    glVertex2f(x + radius, y + radius);
    glVertex2f(x + radius, y + height - radius);
    glVertex2f(x, y + height - radius);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(x + width - radius, y + radius);
    glVertex2f(x + width, y + radius);
    glVertex2f(x + width, y + height - radius);
    glVertex2f(x + width - radius, y + height - radius);
    glEnd();

    // Draw the four corner circles
    drawFilledCircle(x + radius, y + radius, radius, 40);
    drawFilledCircle(x + width - radius, y + radius, radius, 40);
    drawFilledCircle(x + radius, y + height - radius, radius, 40);
    drawFilledCircle(x + width - radius, y + height - radius, radius, 40);
}

void drawFilledRoundedRectangle(float x, float y, float width, float height, float radius, float r, float g, float b) {
    glColor3f(r, g, b);
    drawRoundedRectangle(x, y, width, height, radius);

    // Fill the rectangle
    glBegin(GL_QUADS);
    glVertex2f(x + radius, y);
    glVertex2f(x + width - radius, y);
    glVertex2f(x + width - radius, y + height);
    glVertex2f(x + radius, y + height);
    glEnd();

    // Fill the side rectangles
    glBegin(GL_QUADS);
    glVertex2f(x, y + radius);
    glVertex2f(x + radius, y + radius);
    glVertex2f(x + radius, y + height - radius);
    glVertex2f(x, y + height - radius);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(x + width - radius, y + radius);
    glVertex2f(x + width, y + radius);
    glVertex2f(x + width, y + height - radius);
    glVertex2f(x + width - radius, y + height - radius);
    glEnd();
}

void drawGradientRoundedRectangle(float x, float y, float width, float height, float radius,
                                  float r1, float g1, float b1, float r2, float g2, float b2) {
    // Draw the main rectangle with gradient
    glBegin(GL_QUADS);
    glColor3f(r1, g1, b1);
    glVertex2f(x + radius, y);
    glVertex2f(x + width - radius, y);
    glColor3f(r2, g2, b2);
    glVertex2f(x + width - radius, y + height);
    glVertex2f(x + radius, y + height);
    glEnd();

    // Draw two smaller rectangles to fill the sides
    glBegin(GL_QUADS);
    glColor3f(r1, g1, b1);
    glVertex2f(x, y + radius);
    glVertex2f(x + radius, y + radius);
    glColor3f(r2, g2, b2);
    glVertex2f(x + radius, y + height - radius);
    glVertex2f(x, y + height - radius);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(r1, g1, b1);
    glVertex2f(x + width - radius, y + radius);
    glVertex2f(x + width, y + radius);
    glColor3f(r2, g2, b2);
    glVertex2f(x + width, y + height - radius);
    glVertex2f(x + width - radius, y + height - radius);
    glEnd();

    // Draw the four corner circles with gradient
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(r1, g1, b1);
    for (int i = 0; i <= 40; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(40);
        float cx = x + radius;
        float cy = y + radius;
        glVertex2f(radius * cosf(theta) + cx, radius * sinf(theta) + cy);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glColor3f(r1, g1, b1);
    for (int i = 0; i <= 40; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(40);
        float cx = x + width - radius;
        float cy = y + radius;
        glVertex2f(radius * cosf(theta) + cx, radius * sinf(theta) + cy);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glColor3f(r2, g2, b2);
    for (int i = 0; i <= 40; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(40);
        float cx = x + radius;
        float cy = y + height - radius;
        glVertex2f(radius * cosf(theta) + cx, radius * sinf(theta) + cy);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glColor3f(r2, g2, b2);
    for (int i = 0; i <= 40; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(40);
        float cx = x + width - radius;
        float cy = y + height - radius;
        glVertex2f(radius * cosf(theta) + cx, radius * sinf(theta) + cy);
    }
    glEnd();
}

void drawLogo(float cx, float cy, float size) {
    float roofWidth = size * 0.8f;
    float houseWidth = size * 0.6f;
    float houseHeight = size * 0.5f;
    float roofHeight = size * 0.25f;
    float lineThickness = size * 0.08f;
    float chimneyWidth = size * 0.05f;
    float chimneyHeight = size * 0.15f;
    float triangleHeight = size * 0.175f;
    float roofTriangleGap = size * 0.05f;  


    float verticalOffset = size * 0.1f;
    cy -= verticalOffset;

    // Draw roof
    setColor(LOGO_GREY_R, LOGO_GREY_G, LOGO_GREY_B);
    glLineWidth(lineThickness);
    glBegin(GL_LINES);
    glVertex2f(cx - roofWidth / 2, cy);
    glVertex2f(cx, cy - roofHeight);
    glVertex2f(cx, cy - roofHeight);
    glVertex2f(cx + roofWidth / 2, cy);
    glEnd();
    glLineWidth(1.0f);  

    // Draw chimney 
    glBegin(GL_QUADS);
    glVertex2f(cx - roofWidth / 2 + chimneyWidth * 2, cy - roofHeight * 0.3f);
    glVertex2f(cx - roofWidth / 2 + chimneyWidth * 3, cy - roofHeight * 0.3f);
    glVertex2f(cx - roofWidth / 2 + chimneyWidth * 3, cy - roofHeight * 1.2f);
    glVertex2f(cx - roofWidth / 2 + chimneyWidth * 2, cy - roofHeight * 1.2f);
    glEnd();

    // Draw triangle (house body)
    glBegin(GL_TRIANGLES);
    glVertex2f(cx - houseWidth / 2, cy + roofTriangleGap);
    glVertex2f(cx + houseWidth / 2, cy + roofTriangleGap);
    glVertex2f(cx, cy - triangleHeight + roofTriangleGap);
    glEnd();

    // Draw rectangle (house body) 
    glBegin(GL_QUADS);
    glVertex2f(cx - houseWidth / 2, cy + roofTriangleGap);
    glVertex2f(cx + houseWidth / 2, cy + roofTriangleGap);
    glVertex2f(cx + houseWidth / 2, cy + houseHeight);
    glVertex2f(cx - houseWidth / 2, cy + houseHeight);
    glEnd();

    // Draw quarter circle
    setColor(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx + houseWidth / 2, cy + houseHeight);
    for (int i = 0; i <= 90; i++) {
        float theta = 3.14159f * float(i) / 180.0f;
        float x = cx + houseWidth / 2 - size * 0.45f * cosf(theta);
        float y = cy + houseHeight - size * 0.45f * sinf(theta);
        glVertex2f(x, y);
    }
    glEnd();

    // Draw WiFi symbol inside the quarter circle
    setColor(LOGO_BLUE_R, LOGO_BLUE_G, LOGO_BLUE_B);
    glLineWidth(lineThickness * 0.6f);
    float wifiRadius = size * 0.45f;
    float wifiSpacing = wifiRadius / 5.0f;
    for (int i = 1; i <= 3; i++) {
        glBegin(GL_LINE_STRIP);
        for (int j = 0; j <= 90; j++) {
            float theta = 3.14159f * float(j) / 180.0f;
            float x = (wifiRadius - i * wifiSpacing) * sinf(theta);
            float y = (wifiRadius - i * wifiSpacing) * cosf(theta);
            glVertex2f(cx + houseWidth / 2 - x, cy + houseHeight - y);
        }
        glEnd();
    }
    glLineWidth(1.0f);  
}

void drawHomeIcon(float x, float y, float size) {
    // Draw roof (triangle)
    glBegin(GL_TRIANGLES);
    glVertex2f(x, y - size/2);
    glVertex2f(x - size/2, y);
    glVertex2f(x + size/2, y);
    glEnd();

    // Draw house body (rectangle)
    glBegin(GL_QUADS);
    glVertex2f(x - size/2, y);
    glVertex2f(x + size/2, y);
    glVertex2f(x + size/2, y + size/2);
    glVertex2f(x - size/2, y + size/2);
    glEnd();
}

void drawDeviceIcon(float x, float y, float size) {
    float cornerRadius = size / 10.0f;
    float monitorWidth = size;
    float monitorHeight = size * 0.75f;
    float standWidth = size * 0.3f;
    float standHeight = size * 0.2f;
    float innerPadding = size * 0.05f;

    // Draw outer white monitor 
    setColor(1.0f, 1.0f, 1.0f);  // White
    drawRoundedRectangle(x - monitorWidth/2, y - monitorHeight/2, monitorWidth, monitorHeight, cornerRadius);

    // Draw inner monitor 
    drawFilledRoundedRectangle(
        x - monitorWidth/2 + innerPadding,
        y - monitorHeight/2 + innerPadding,
        monitorWidth - 2*innerPadding,
        monitorHeight - 2*innerPadding,
        cornerRadius/2,
        0.682f, 0.855f, 0.929f  // #AEDAED
    );

    // Draw monitor stand 
    setColor(1.0f, 1.0f, 1.0f);  // White
    glBegin(GL_TRIANGLES);
    glVertex2f(x - standWidth/2, y + monitorHeight/2 + standHeight);
    glVertex2f(x + standWidth/2, y + monitorHeight/2 + standHeight);
    glVertex2f(x, y + monitorHeight/2);
    glEnd();
}

void drawBellIcon(float x, float y, float size) {
    float scaleFactor = 1.85f;  
    size *= scaleFactor;

    float tinyRadius = size * 0.06f; 
    float regularRadius = size * 0.15f;
    float trapeziumHeight = size * 0.3f;
    float trapeziumTopWidth = regularRadius * 2;  
    float trapeziumBottomWidth = size * 0.4f;


    float yOffset = (size * (scaleFactor - 1)) / 2;
    y += yOffset;

    // Draw tiny semi-circle at the top 
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y - size/2);
    for (int i = 0; i <= 180; i++) {
        float theta = 3.14159f * float(i) / 180.0f;
        float px = x + tinyRadius * cosf(theta);
        float py = y - size/2 - tinyRadius * sinf(theta);
        glVertex2f(px, py);
    }
    glEnd();

    // Draw regular semi-circle 
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y - size/2 + tinyRadius);
    for (int i = 0; i <= 180; i++) {
        float theta = 3.14159f * float(i) / 180.0f;
        float px = x + regularRadius * cosf(theta);
        float py = y - size/2 + tinyRadius - regularRadius * sinf(theta);
        glVertex2f(px, py);
    }
    glEnd();

    // Draw trapezium
    glBegin(GL_QUADS);
    glVertex2f(x - trapeziumTopWidth/2, y - size/2 + tinyRadius);
    glVertex2f(x + trapeziumTopWidth/2, y - size/2 + tinyRadius);
    glVertex2f(x + trapeziumBottomWidth/2, y - size/2 + tinyRadius + trapeziumHeight);
    glVertex2f(x - trapeziumBottomWidth/2, y - size/2 + tinyRadius + trapeziumHeight);
    glEnd();

    // Draw tiny semi-circle at the bottom 
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y - size/2 + tinyRadius + trapeziumHeight);
    for (int i = 0; i <= 180; i++) {
        float theta = 3.14159f * float(i) / 180.0f;
        float px = x + tinyRadius * cosf(theta);
        float py = y - size/2 + tinyRadius + trapeziumHeight + tinyRadius * sinf(theta);
        glVertex2f(px, py);
    }
    glEnd();
}

void drawSettingsIcon(float x, float y, float size) {
    float outerRadius = size * 0.4f;
    float innerRadius = size * 0.2f;  
    float teethLength = size * 0.15f;  
    int numTeeth = 8;

    // Draw outer circle 
    setColor(1.0f, 1.0f, 1.0f);  // White
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(x + outerRadius * cosf(angle), y + outerRadius * sinf(angle));
    }
    glEnd();

    // Draw gear teeth
    for (int i = 0; i < numTeeth; i++) {
        float angle = i * 2 * 3.14159f / numTeeth;
        float x1 = x + outerRadius * cosf(angle);
        float y1 = y + outerRadius * sinf(angle);
        float x2 = x + (outerRadius + teethLength) * cosf(angle);
        float y2 = y + (outerRadius + teethLength) * sinf(angle);
        
        glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x2 + teethLength * sinf(angle), y2 - teethLength * cosf(angle));
        glVertex2f(x1 + teethLength * sinf(angle), y1 - teethLength * cosf(angle));
        glEnd();
    }

    // Draw inner circle 
    setColor(0.737f, 0.922f, 0.894f); //#B6E4E8
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(x + innerRadius * cosf(angle), y + innerRadius * sinf(angle));
    }
    glEnd();
}


void drawMenuItem(float x, float y, float size, const char* text, void (*drawIcon)(float, float, float)) {
    drawIcon(x, y, size);
    setColor(1.0f, 1.0f, 1.0f); 
    drawText(x + size * 1.5, y + size / 4, text, true);  
}

void drawLightBulb(float x, float y, float size) {
    float bulbRadius = size * 0.6f;
    float baseWidth = size * 0.5f;
    float baseHeight = size * 0.4f;
    float lineLength = baseWidth;
    float lineSpacing = size * 0.1f;
    float shortLineLength = baseWidth * 0.5f;

    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glLineWidth(3.0f);
    setColor(0.45f, 0.45f, 0.45f);  // #737373

    // Draw rectangle outline
    glBegin(GL_LINE_LOOP);
    glVertex2f(x - baseWidth / 2, y + bulbRadius * 0.5f);
    glVertex2f(x + baseWidth / 2, y + bulbRadius * 0.5f);
    glVertex2f(x + baseWidth / 2, y + bulbRadius * 0.5f + baseHeight);
    glVertex2f(x - baseWidth / 2, y + bulbRadius * 0.5f + baseHeight);
    glEnd();

    // Draw rectangle
    setColor(1.0f, 1.0f, 1.0f);  // #FFF742
    glBegin(GL_QUADS);
    glVertex2f(x - baseWidth / 2, y + bulbRadius * 0.5f);
    glVertex2f(x + baseWidth / 2, y + bulbRadius * 0.5f);
    glVertex2f(x + baseWidth / 2, y + bulbRadius * 0.5f + baseHeight);
    glVertex2f(x - baseWidth / 2, y + bulbRadius * 0.5f + baseHeight);
    glEnd();

    // Draw circle outline
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 360; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / 360.0f;
        float px = x + bulbRadius * cosf(theta);
        float py = (y - bulbRadius * 0.2f) + bulbRadius * sinf(theta);
        
        if (py < y + bulbRadius * 0.5f || px < x - baseWidth / 2 || px > x + baseWidth / 2) {
            glVertex2f(px, py);
        }
    }
    glEnd();

    // Draw circle
    setColor(1.0f, 1.0f, 1.0f);  // #FFF742
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y - bulbRadius * 0.2f);
    for (int i = 0; i <= 360; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / 360.0f;
        float px = x + bulbRadius * cosf(theta);
        float py = (y - bulbRadius * 0.2f) + bulbRadius * sinf(theta);
        glVertex2f(px, py);
    }
    glEnd();

    // Draw lightning symbol
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x + bulbRadius * 0.2f, y - bulbRadius * 0.5f);
    glVertex2f(x - bulbRadius * 0.1f, y - bulbRadius * 0.1f);
    glVertex2f(x + bulbRadius * 0.2f, y - bulbRadius * 0.1f);
    glVertex2f(x - bulbRadius * 0.2f, y + bulbRadius * 0.3f);
    glEnd();

    // Draw 3 lines
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    float lineStartY = y + bulbRadius * 0.5f + baseHeight + lineSpacing;
    for (int i = 0; i < 3; i++) {
        glBegin(GL_LINES);
        glVertex2f(x - lineLength / 2, lineStartY + i * lineSpacing);
        glVertex2f(x + lineLength / 2, lineStartY + i * lineSpacing);
        glEnd();
    }

    // Draw shorter line
    glBegin(GL_LINES);
    glVertex2f(x - shortLineLength / 2, lineStartY + 3 * lineSpacing);
    glVertex2f(x + shortLineLength / 2, lineStartY + 3 * lineSpacing);
    glEnd();

    glLineWidth(1.0f);  
}

void drawButton(float x, float y, float width, float height, const char* text, bool isActive) {
    if (isActive) {
        setColor(0.58f, 0.73f, 1.0f);  // #94b9ff
    } else {
        setColor(0.45f, 0.45f, 0.45f);  // #737373
    }
    drawRoundedRectangle(x, y, width, height, height / 2);
    
    setColor(1.0f, 1.0f, 1.0f);  // White text
    float textWidth = glutBitmapLength(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)text);
    drawText(x + (width - textWidth) / 2, y + height / 2 + 5, text);
}

void drawToggleSwitch(float x, float y, float width, float height, bool isOn) {
    // Background color based on state
    if (isOn) {
         setColor(0.58f, 0.73f, 1.0f); 
    } else {
        setColor(0.75f, 0.75f, 0.75f);  
    }
    drawRoundedRectangle(x, y, width, height, height / 2);

    // Circle color (consistent white, but can be modified)
    setColor(1.0f, 1.0f, 1.0f);  // White for toggle circle

    // Radius and position of toggle circle
    float circleRadius = height * 0.4f;  // Adjusted to keep it proportional
    if (isOn) {
        drawFilledCircle(x + width - height / 2, y + height / 2, circleRadius, 20);  // Right side for "on"
    } else {
        drawFilledCircle(x + height / 2, y + height / 2, circleRadius, 20);  // Left side for "off"
    }
}

void drawCCTVIcon(float x, float y, float size) {
    float outerRadius = size * 0.55f;
    float middleRadius = size * 0.3f;
    float innerRadius = size * 0.2f;
    float baseWidth = size * 0.9f;
    float baseHeight = size * 0.2f;
    float innerCircleOffset = size * 0.1f;

    setColor(0.45f, 0.45f, 0.45f);  // #737373
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glLineWidth(2.0f);

    // Draw outer circle
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= 360; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(360);
        float px = x + outerRadius * cosf(theta);
        float py = y + outerRadius * sinf(theta);
        glVertex2f(px, py);
    }
    glEnd();

    // Draw two inner circles
    for (float radius : {middleRadius, innerRadius}) {
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i <= 360; i++) {
            float theta = 2.0f * 3.1415926f * float(i) / float(360);
            float px = x + radius * cosf(theta);
            float py = y + innerCircleOffset + radius * sinf(theta);
            glVertex2f(px, py);
        }
        glEnd();
    }

    // Draw base of CCTV
    glBegin(GL_LINE_STRIP);
    for (int i = -30; i <= 210; i++) {
        float theta = 3.1415926f * float(i) / float(180);
        float px = x + baseWidth / 2 * cosf(theta);
        float py = y + outerRadius + baseHeight * sinf(theta);
        glVertex2f(px, py);
    }
    glEnd();

    glLineWidth(1.0f);
    glDisable(GL_LINE_SMOOTH);
}

void drawNetworkIcon(float x, float y, float size) {
    float centralCircleRadius = size * 0.1f; // Central circle radius
    float arcOffset = size * 0.2f;  // The offset between each arc
    float arcRadiusIncrement = size * 0.25f; // Increment between arcs

    setColor(0.45f, 0.45f, 0.45f);

    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    // Draw central circle (dot)
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        float theta = i * 3.14159f / 180;
        glVertex2f(x + centralCircleRadius * cos(theta), y + centralCircleRadius * sin(theta));
    }
    glEnd();
    
    // Draw arcs for Wi-Fi waves (flipped to be on top)
    glLineWidth(3.0f);
    for (float radius = centralCircleRadius + arcOffset; radius <= centralCircleRadius + arcOffset + arcRadiusIncrement * 2; radius += arcRadiusIncrement) {
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= 90; i += 10) {  // Arc angles from 0 to 180 degrees (top half)
            float theta = i * 3.14159f / -180;
            // Flipping the arc to draw it upwards
            glVertex2f(x + radius * cos(theta), y + radius * sin(theta));  // Arcs above the center
        }
        glEnd();
    }


    glLineWidth(1.0f);
    glDisable(GL_LINE_SMOOTH);
}

//temperature
void drawCircularDisplay(float x, float y, float radius) {
    // Draw outer grey ring 
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    drawFilledCircle(x, y, radius, 100);

    // Draw inner blue circle 
    setColor(0.58f, 0.73f, 1.0f);  // #94b9ff
    drawFilledCircle(x, y, radius * 0.80f, 100);

    // Draw temperature text 
    setColor(0.0f, 0.0f, 0.0f);  // Black
    char tempText[] = "25";
    void* font = GLUT_BITMAP_TIMES_ROMAN_24;  
    float textWidth = 0;
    for (const char* c = tempText; *c != '\0'; c++) {
        textWidth += glutBitmapWidth(font, *c);
    }
    float textHeight = 24;  

    float textX = x - (textWidth + glutBitmapWidth(font, 'C') + radius * 0.15f) / 2;
    float textY = y + textHeight / 3;  

    glRasterPos2f(textX, textY);
    for (const char* c = tempText; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }

    // Draw tiny black circle for degree symbol
    float degreeRadius = radius * 0.03f;
    float degreeX = textX + textWidth + degreeRadius;
    float degreeY = textY - textHeight * 0.65f; 
    glColor3f(0.0f, 0.0f, 0.0f);  // Black
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= 360; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(360);
        float px = degreeX + degreeRadius * cosf(theta);
        float py = degreeY + degreeRadius * sinf(theta);
        glVertex2f(px, py);
    }
    glEnd();

    // Draw "C" for Celsius
    glRasterPos2f(degreeX + degreeRadius * 2, textY);
    glutBitmapCharacter(font, 'C');
}

void drawCircularButton(float x, float y, float radius, const char* symbol) {
    // Draw blue circle
    setColor(0.58f, 0.73f, 1.0f);  // #94b9ff
    drawFilledCircle(x, y, radius, 100);

    // Draw symbol (larger font)
    setColor(1.0f, 1.0f, 1.0f);  // White
    void* font = GLUT_BITMAP_TIMES_ROMAN_24;  
    float symbolWidth = glutBitmapWidth(font, *symbol);
    float symbolHeight = 24;  
    glRasterPos2f(x - symbolWidth / 2, y + symbolHeight / 4);
    glutBitmapCharacter(font, *symbol);
}

//Door lock
void drawLockIcon(float x, float y, float width, float height) {
    float lockBodyWidth = width * 0.6f;  
    float lockBodyHeight = height * 1.75f;  

    float cornerRadius = width * 0.2f;
    float buttonSize = width * 0.08f; 
    float buttonSpacing = width * 0.05f;  
    float handleBaseRadius = width * 0.2f; 
    float handleWidth = width * 0.55f;
    float handleHeight = width * 0.2f; 
    float innerOffset = 2.0f; 

    glLineWidth(2.0f);

    // Draw main body (grey curvy rectangle) 
    drawGradientRoundedRectangle(x, y, lockBodyWidth, lockBodyHeight, cornerRadius,
                                 0.45f, 0.45f, 0.45f,  // #737373 
                                 0.45f, 0.45f, 0.45f); // #737373 

    // Draw inner white rectangle 
    drawGradientRoundedRectangle(x + innerOffset, y + innerOffset, 
                                 lockBodyWidth - 2 * innerOffset, lockBodyHeight - 2 * innerOffset, 
                                 cornerRadius - innerOffset,
                                 1.0f, 1.0f, 1.0f,  // White 
                                 1.0f, 1.0f, 1.0f); // White

    // Draw 9 tiny circles in 3x3 grid
    float buttonsStartX = x + (lockBodyWidth - 2 * buttonSpacing - 3 * buttonSize) / 2;
    float buttonsStartY = y + lockBodyHeight * 0.15f;  

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float buttonX = buttonsStartX + j * (buttonSize + buttonSpacing);
            float buttonY = buttonsStartY + i * (buttonSize + buttonSpacing);
            
            setColor(0.45f, 0.45f, 0.45f); //#737373
            drawFilledCircle(buttonX + buttonSize / 2, buttonY + buttonSize / 2, buttonSize / 2, 20);
            
            setColor(1.0f, 1.0f, 1.0f); // White
            drawFilledCircle(buttonX + buttonSize / 2, buttonY + buttonSize / 2, buttonSize / 2 - innerOffset, 20);
        }
    }

    float handleCenterX = x + lockBodyWidth / 2;
    float handleCenterY = y + lockBodyHeight - handleBaseRadius - lockBodyHeight * 0.1f;

    // Draw handle base grey part
    setColor(0.45f, 0.45f, 0.45f);
    drawFilledCircle(handleCenterX, handleCenterY, handleBaseRadius, 40);

    // Draw handle base white part
    setColor(1.0f, 1.0f, 1.0f);
    drawFilledCircle(handleCenterX, handleCenterY, handleBaseRadius - innerOffset, 40);

    // Draw handle grey part
    float handleX = handleCenterX + handleBaseRadius * 0.001f;
    float handleY = handleCenterY - handleHeight * 0.5f; 

    drawGradientRoundedRectangle(handleX, handleY, handleWidth, handleHeight, handleHeight / 2,
                                 0.45f, 0.45f, 0.45f,  // #737373 
                                 0.45f, 0.45f, 0.45f); // #737373 

    // Draw handle white part
    drawGradientRoundedRectangle(handleX + innerOffset, handleY + innerOffset, 
                                 handleWidth - 2 * innerOffset, handleHeight - 2 * innerOffset, 
                                 (handleHeight - 2 * innerOffset) / 2,
                                 1.0f, 1.0f, 1.0f,  // White 
                                 1.0f, 1.0f, 1.0f); // White

    glLineWidth(1.0f);  
}

void drawProgressBar(float x, float y, float width, float height, float progress) {
    // Draw background line
    setColor(0.8f, 0.8f, 0.8f);  // Light grey
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glEnd();

    // Draw progress line
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x + width * progress +50, y);
    glEnd();

    // Draw circle at progress point
    drawFilledCircle(x + width * progress +50, y, height +5 / 2, 50);
    glLineWidth(1.0f);
}

void drawSpotifyControls(float x, float y, float size, float spacing) {
    setColor(0.45f, 0.45f, 0.45f);  // #737373

    // Previous
    glBegin(GL_TRIANGLES);
    glVertex2f(x + size, y);
    glVertex2f(x + size, y + size);
    glVertex2f(x + size / 2, y + size / 2);
    glVertex2f(x + size / 2, y);
    glVertex2f(x + size / 2, y + size);
    glVertex2f(x, y + size / 2);
    glEnd();

    x += spacing;

    // Play/Pause
    drawFilledCircle(x + size / 2, y + size / 2, size / 2, 20);
    setColor(1.0f, 1.0f, 1.0f);  // White
    glBegin(GL_TRIANGLES);
    glVertex2f(x + size / 3, y + size / 4);
    glVertex2f(x + size / 3, y + 3 * size / 4);
    glVertex2f(x + 2 * size / 3, y + size / 2);
    glEnd();

    x += spacing;
    setColor(0.45f, 0.45f, 0.45f);  // #737373

    // Next
    glBegin(GL_TRIANGLES);
    glVertex2f(x, y);
    glVertex2f(x, y + size);
    glVertex2f(x + size / 2, y + size / 2);
    glVertex2f(x + size / 2, y);
    glVertex2f(x + size / 2, y + size);
    glVertex2f(x + size, y + size / 2);
    glEnd();
}

void drawText(float x, float y, const char* text, bool bold) {
    glRasterPos2f(x, y);
    void* font = bold ? GLUT_BITMAP_HELVETICA_12 : GLUT_BITMAP_HELVETICA_12;
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
    if (bold) {
        glRasterPos2f(x + 1, y);
        for (const char* c = text; *c != '\0'; c++) {
            glutBitmapCharacter(font, *c);
        }
    }
}

void drawRightCurveSquare(float x, float y, float width, float height) {
    // Set the color for the new curved square, e.g., a grey color
    
    // Draw a rounded rectangle at the specified location with given width and height
    drawRoundedRectangle(x, y, width, height, 20.0f);  // 20.0f is the radius of the corners
}

void drawTick(float centerX, float centerY) {
    // Set color for the tick (usually black or white depending on your background)
    setColor(0.0f, 0.0f, 0.0f); // Black color

    // Draw the tick mark
    glBegin(GL_LINES);
    glVertex2f(centerX - 5, centerY); // Left bottom of the tick
    glVertex2f(centerX, centerY + 5); // Top point of the tick
    glVertex2f(centerX, centerY + 5); // Top point of the tick
    glVertex2f(centerX + 5, centerY - 5); // Right bottom of the tick
    glEnd();
}

// Function to draw the slider
void drawSlider(float startX, float startY, float width, float height, float value) {
    // Draw the track (background) of the slider with a black outline
    setColor(0.7f, 0.7f, 0.7f); // Light gray color for the track
    drawFilledRectangle(startX, startY, width, height);  // Draw the filled rectangle for the track
    
    // Draw the black outline around the slider track
    setColor(0.0f, 0.0f, 0.0f); // Black color for the outline
    drawRectangleOutline(startX, startY, width, height);  // Draw the outline
    
    // Draw the thumb (the moving circle) in black with a larger size
    setColor(0.0f, 0.0f, 0.0f); // Black color for the thumb
    float thumbRadius = height * 1.5f; // Larger thumb radius (bigger circle)
    float thumbX = startX + value * width; // Move thumb based on the value (0 to 1 range)
    drawFilledCircle(thumbX, startY + height / 2, thumbRadius, 20); // Draw the thumb
}

// Function to draw a filled rectangle
void drawFilledRectangle(float x, float y, float width, float height) {
    glBegin(GL_QUADS);  // Begin drawing a quadrilateral (rectangle)
    glVertex2f(x, y);  // Bottom-left corner
    glVertex2f(x + width, y);  // Bottom-right corner
    glVertex2f(x + width, y + height);  // Top-right corner
    glVertex2f(x, y + height);  // Top-left corner
    glEnd();  // End the drawing of the rectangle
}

// Function to draw a rectangle outline (border)
void drawRectangleOutline(float x, float y, float width, float height) {
    glLineWidth(3.0f);  // Set the line width to make the outline thicker
    glBegin(GL_LINE_LOOP);  // Begin drawing the outline as a loop
    glVertex2f(x, y);  // Bottom-left corner
    glVertex2f(x + width, y);  // Bottom-right corner
    glVertex2f(x + width, y + height);  // Top-right corner
    glVertex2f(x, y + height);  // Top-left corner
    glEnd();  // End the drawing of the outline
}

void drawRectangle(float x, float y, float width, float height) {
    glBegin(GL_QUADS);
    glVertex2f(x, y);                   // Bottom-left
    glVertex2f(x + width, y);           // Bottom-right
    glVertex2f(x + width, y + height);  // Top-right
    glVertex2f(x, y + height);          // Top-left
    glEnd();
}


void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}


void drawText1(float x, float y, const char* text, float scale, const float color[3]) {
    glColor3fv(color); // Set color
    glPushMatrix();
    glTranslatef(x, y, 0.0f); // Adjust position

    // Scale along X axis but invert along Y axis to fix upside down issue
    glScalef(scale, -scale, scale); // Invert Y scaling to correct the flip

    // Draw each character of the text
    for (const char* c = text; *c != '\0'; c++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, *c);
    }
    glPopMatrix();
}

