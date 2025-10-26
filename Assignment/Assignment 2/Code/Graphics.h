#ifndef GRAPHICS_H
#define GRAPHICS_H

void setColor(float r, float g, float b);
void drawFilledCircle(float cx, float cy, float r, int num_segments);
void drawRoundedRectangle(float x, float y, float width, float height, float radius);
void drawFilledRoundedRectangle(float x, float y, float width, float height, float radius, float r, float g, float b);
void drawGradientRoundedRectangle(float x, float y, float width, float height, float radius,
                                  float r1, float g1, float b1, float r2, float g2, float b2);
void drawLogo(float cx, float cy, float size);
void drawMenuItem(float x, float y, float size, const char* text, void (*drawIcon)(float, float, float));
void drawLightBulb(float x, float y, float size);
void drawHomeIcon(float x, float y, float size);  // Add this line
void drawDeviceIcon(float x, float y, float size);  // Add this line
void drawBellIcon(float x, float y, float size);  // Add this line
void drawSettingsIcon(float x, float y, float size);  // Add this line
void drawButton(float x, float y, float width, float height, const char* text, bool isActive);
void drawToggleSwitch(float x, float y, float width, float height, bool isOn);
void drawCCTVIcon(float x, float y, float size);
void drawNetworkIcon(float x, float y, float size);
void drawCircularDisplay(float x, float y, float radius);
void drawCircularButton(float x, float y, float radius, const char* symbol);
void drawLockIcon(float x, float y, float width, float height);
void drawProgressBar(float x, float y, float width, float height, float progress);
void drawSpotifyControls(float x, float y, float size, float spacing);
void drawText(float x, float y, const char* text, bool bold = false);  // Ensure this line matches

void drawRightCurveSquare(float x, float y, float width, float height);
//void drawThreeColoredCircles(float startX, float startY);
void drawSlider(float startX, float startY, float width, float height, float value);
void drawFilledRectangle(float x, float y, float width, float height);
void drawRectangleOutline(float x, float y, float width, float height);
void drawTick(float centerX, float centerY);
void drawRectangle(float x, float y, float width, float height); 
void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3);
void drawText1(float x, float y, const char* text, float scale, const float color[3]); 

#endif // GRAPHICS_H

