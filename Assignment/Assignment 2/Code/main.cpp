#include <GL/glut.h>
#include <cmath>
#include <string>
#include <cstring>
#include "Graphics.h"

#include <cstdio>
const float M_PI=3.142;
bool toggleState = true; // Global variable to track the state

const int WIDTH = 800;
const int HEIGHT = 600;
const int SIDEBAR_WIDTH = 150;
const float CORNER_RADIUS = 30.0f;
const float CIRCLE_RADIUS = 35.0f;
char currentScene = '1'; // Start with the first scene

enum CCTVScene {
    INITIAL_SCENE,
    LIVING_ROOM_SCENE,
    BEDROOM_SCENE,
    KITCHEN_SCENE,
    STUDY_ROOM_SCENE
};

int pressedButton = -1; 


bool toggleLivingRoom = true;
bool toggleBedroom = true;
bool toggleKitchen = true;
bool toggleStudyRoom = true;

float sliderLivingRoom = 0.5f; // Slider value for Living Room
float sliderBedroom = 0.7f;    // Slider value for Bedroom
float sliderKitchen = 0.8f;    // Slider value for Kitchen
float sliderStudyRoom = 0.6f;  // Slider value for Study Room

bool isDraggingLivingRoom = true;
bool isDraggingBedroom = true;
bool isDraggingKitchen = true;
bool isDraggingStudyRoom = true;

float sliderPos = 0.5f;
float alpha = 0.0f;
float transitionTime = 0.0f;  // To track transition time

bool isTransitioning = false; // Flag to indicate if a transition is in progress
float transitionProgress = 0.0f; // Progress of the transition (0.0 to 1.0)
char nextScene; // The scene to transition to

float buttonPosX = 0.0f; // Initial X position of the sliding button
bool isSliding = false;  // Flag to indicate if the button is sliding

int selectedColor = -1; // -1 means no color selected  
int selectedLivingRoomColor = -1; // -1 means no color selected
int selectedBedroomColor = -1;
int selectedKitchenColor = -1;
int selectedStudyRoomColor = -1;



// Easing function for slow in and slow out effect (quadratic easing)
float easeInOut(float t) {
    if (t < 0.5f) {
        return 2.0f * t * t; // Ease in
    } else {
        return -1.0f + (4.0f - 2.0f * t) * t; // Ease out
    }
}

void updateTransition(int value) {
    if (isTransitioning) {
        transitionTime += 0.02f;  // Increment transition time (slower increment)
        alpha = easeInOut(transitionTime); // Apply easing function

        if (transitionTime >= 1.0f) {
            alpha = 1.0f;
            currentScene = nextScene; // Change the scene after the transition is complete
            isTransitioning = false; // Stop the transition
        }

        glutPostRedisplay(); // Redraw the screen
        glutTimerFunc(16, updateTransition, 0); // Continue updating the transition
    }
    if (isSliding) {
        // Slow down the movement by decreasing the increment value
        transitionProgress += 0.002f; // Slower transition 
        
        if (transitionProgress >= 1.0f) {
            transitionProgress = 1.0f;
            isSliding = false; // Stop the sliding when progress reaches 1.0
        }

        glutPostRedisplay(); // Redraw the scene
        glutTimerFunc(16, updateTransition, 0); // Continue updating the transition
    }
}

void drawThreeColoredCircles(float startX, float startY, int selectedColor) {
    float circleRadius = 20.0f;
    float circleSpacing = 80.0f; // Space between circles

    // Draw first circle (White)
    setColor(1.0f, 1.0f, 1.0f); // White
    drawFilledCircle(startX + 30, startY + 5, circleRadius, 20);
    if (selectedColor == 0) {
        drawTick(startX + 30, startY + 5); // Draw tick for selected color
    }

    // Draw second circle (Yellow)
    setColor(1.0f, 0.87f, 0.35f); // Yellow
    drawFilledCircle(startX + 20 + circleSpacing, startY + 5, circleRadius, 20);
    if (selectedColor == 1) {
        drawTick(startX + 20 + circleSpacing, startY + 5); // Draw tick for selected color
    }

    // Draw third circle (Blue)
    setColor(0.36f, 0.88f, 0.90f); // Blue
    drawFilledCircle(startX + 2.1 * circleSpacing, startY + 5, circleRadius, 20);
    if (selectedColor == 2) {
        drawTick(startX + 2.1 * circleSpacing, startY + 5); // Draw tick for selected color
    }
}

// Check if a click is within the bounds of a button
bool isClickInsideButton(float x, float y, float buttonX, float buttonY, float buttonWidth, float buttonHeight) {
    return (x > buttonX && x < buttonX + buttonWidth && y > buttonY && y < buttonY + buttonHeight);
}

void drawScene1() {
	// Draw the main content area
    setColor(200.0f/255.0f, 200.0f/255.0f, 200.0f/255.0f); // Light grey
    drawRoundedRectangle(50, 50, WIDTH - 100, HEIGHT - 100, CORNER_RADIUS);

    // Draw gradient sidebar
    drawGradientRoundedRectangle(50, 50, SIDEBAR_WIDTH, HEIGHT - 100, CORNER_RADIUS,
                                 0.58f, 0.73f, 1.0f,  // #94b9ff
                                 0.80f, 1.0f, 0.85f); // #cdffd8

    
    setColor(1.0f, 1.0f, 1.0f); // White
    drawFilledCircle(50 + SIDEBAR_WIDTH / 2, 120, CIRCLE_RADIUS, 40);

    // Draw logo
    drawLogo(50 + SIDEBAR_WIDTH / 2, 120, CIRCLE_RADIUS * 1.5);

    // Draw menu items
    setColor(1.0f, 1.0f, 1.0f); // White
    float menuItemSize = 20.0f;
    float menuItemSpacing = 60.0f;
    float menuStartY = 225.0f;
    drawMenuItem(70, menuStartY, menuItemSize, "Home", drawHomeIcon);
    drawMenuItem(70, menuStartY + menuItemSpacing, menuItemSize, "Devices", drawDeviceIcon);
    drawMenuItem(70, menuStartY + 2 * menuItemSpacing, menuItemSize, "Notifications", drawBellIcon);
    drawMenuItem(70, menuStartY + 3 * menuItemSpacing, menuItemSize, "Settings", drawSettingsIcon);

	// Draw 3 curvy square on the grey area
	float contWidth = WIDTH - SIDEBAR_WIDTH - 100;
	float contHeight = HEIGHT - 50;
	float squareWidth = (contWidth - 65) / 3; // Adjust to center the squares horizontally
	float squareHeight = (contHeight - 40) / 3.5f; 
	float squareX = SIDEBAR_WIDTH + 60; // Starting X position for the squares
	float squareY = 65; // Y position for the squares, above the rectangles
	float squarePadding = 15.0f; // Spacing between the squares

	setColor(1.0f, 1.0f, 1.0f); // White color for the squares

	//draw first square
	drawRoundedRectangle(squareX, squareY, squareWidth, squareHeight, CORNER_RADIUS);
	
	//draw second square 
	drawRoundedRectangle(squareX + squareWidth + squarePadding, squareY, squareWidth, squareHeight, CORNER_RADIUS);

	//draw third square
	drawRoundedRectangle(squareX + 2 * (squareWidth + squarePadding), squareY, squareWidth, squareHeight, CORNER_RADIUS);


    // Draw 3 curvy rectangles on the grey area
    float contentWidth = WIDTH - SIDEBAR_WIDTH - 100;
    float contentHeight = HEIGHT - 100;
    float rectWidth = (contentWidth - 30) / 2;
    float rectHeight = (contentHeight - 40) / 2.75f; // Increased height for the 2 rectangles
    float longRectHeight = (contentHeight - 40) / 4.0; // Decreased height for the long rectangle
    float startX = SIDEBAR_WIDTH + 60;
    float startY = 65;
    float padding = 5;

    setColor(1.0f, 1.0f, 1.0f); // White
    

    // Draw 2 equal-sized rectangles
    drawRoundedRectangle(startX, startY + rectHeight + padding, rectWidth, rectHeight, CORNER_RADIUS);
    drawRoundedRectangle(startX + rectWidth + padding, startY + rectHeight + padding, rectWidth, rectHeight, CORNER_RADIUS);

    // Draw the long rectangle at the bottom
    drawRoundedRectangle(startX, startY + 2 * (rectHeight + padding), 2 * rectWidth + padding, longRectHeight, CORNER_RADIUS);

    // Draw Lights control section
    float lightBulbSize = 50;
    float lightBulbX = squareX + 80;  
    float lightBulbY = squareY + squareHeight / 3 + 4;  
    drawLightBulb(lightBulbX, lightBulbY, lightBulbSize);

    
    // Draw "Lights" text
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    float textX = squareX + 65;  
    float textY = squareY + squareHeight - 15;  
    drawText(textX, textY, "Lights", true);  
	
	// Draw CCTV control section
    float cctvIconSize = 60;
    float cctvIconX = squareX + squareWidth + squarePadding + 80;
    float cctvIconY = squareY + squareHeight / 3 + 5; 
    drawCCTVIcon(cctvIconX, cctvIconY, cctvIconSize);
    
    // Draw "CCTV" text 
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    float cctvTextX = squareX + squareWidth + squarePadding + 65;  
    float cctvTextY = squareY + squareHeight - 15;  
    drawText(cctvTextX, cctvTextY, "CCTV", true);

	//Draw Network
	float NetworkSize = 80;
    float NetworkX = squareX + squareWidth + squarePadding + 235;  
    float NetworkY = squareY + squareHeight / 3 + 40;  
    drawNetworkIcon(NetworkX, NetworkY, NetworkSize);
    
    // Draw "Network" text 
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    float NetworkTextX = squareX + squareWidth + squarePadding + 235;  
    float NetworkTextY = squareY + squareHeight - 15;  
    drawText(NetworkTextX, NetworkTextY, "Network", true);
    
    // Draw divider bar
	float lineStartX = squareX + 10; // Center of the last square
	float lineStartY = squareY + 160; // Bottom of the last square

	float lineEndX = squareX + squareWidth + squarePadding + 330; // Center of the first rectangle
	float lineEndY = squareY + 160; // Top of the first rectangle

	glLineWidth(2.0f); // Set line thickness
	setColor(0.45f, 0.45f, 0.45f); // Grey color for the line

	// Draw the line
	glBegin(GL_LINES);
	glVertex2f(lineStartX, lineStartY); // Starting point of the line
	glVertex2f(lineEndX, lineEndY);     // Ending point of the line
	glEnd();

	// Diamond properties
	float diamondSize = 10.0f; // Adjust the size of the diamonds
	float halfSize = diamondSize / 2.0f;

	// Draw diamond at the start of the line
	glBegin(GL_POLYGON);
	glVertex2f(lineStartX, lineStartY + halfSize);     // Top vertex
	glVertex2f(lineStartX + halfSize, lineStartY);    // Right vertex
	glVertex2f(lineStartX, lineStartY - halfSize);    // Bottom vertex
	glVertex2f(lineStartX - halfSize, lineStartY);    // Left vertex
	glEnd();

	// Draw diamond at the end of the line
	glBegin(GL_POLYGON);
	glVertex2f(lineEndX, lineEndY + halfSize);     // Top vertex
	glVertex2f(lineEndX + halfSize, lineEndY);    // Right vertex
	glVertex2f(lineEndX, lineEndY - halfSize);    // Bottom vertex
	glVertex2f(lineEndX - halfSize, lineEndY);    // Left vertex
	glEnd();

	glLineWidth(1.0f); // Reset line thickness

    // Draw Thermostat control section 
    float thermostatCenterX = startX + rectWidth / 2;
    float thermostatCenterY = startY + rectHeight + padding + rectHeight * 0.45f;  
    float thermostatRadius = rectWidth * 0.175f;
    
    // Draw "Thermostat" text 
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    float thermostatTextX = startX + rectWidth / 2;
    float thermostatTextY = startY + rectHeight + padding + 20;
    float textWidth = glutBitmapLength(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)"Thermostat");
    drawText(thermostatTextX - textWidth / 2, thermostatTextY, "Thermostat", true);

    // Draw circular display for thhermostat
    drawCircularDisplay(thermostatCenterX, thermostatCenterY, thermostatRadius);
    
    // Draw "-" button
    drawCircularButton(thermostatCenterX - thermostatRadius - 30, thermostatCenterY, thermostatRadius * 0.4f, "-");
    
    // Draw "+" button
    drawCircularButton(thermostatCenterX + thermostatRadius + 30, thermostatCenterY, thermostatRadius * 0.4f, "+");
    
    // Draw toggle switch 
    float switchWidth = 100;
    float switchHeight = 40;
    drawToggleSwitch(thermostatCenterX - switchWidth / 2, thermostatCenterY + thermostatRadius +2, switchWidth, switchHeight, true);
	
	// Draw lock section
	float lockStartX = 50;
	float lockStartY = 50;
	float lockRectWidth = 300;
	float lockRectHeight = 200;
	float lockPadding = 20;
	
	float lockSectionX = startX + rectWidth + padding + 20;  
	float lockSectionY = startY + rectHeight + padding;
	float lockIconWidth = rectWidth * 0.4f;
	float lockIconHeight = rectHeight * 0.4f;
	float lockIconX = lockSectionX + 20;
	float lockIconY = lockSectionY + 20;
	
	// Draw door lock icon
	drawLockIcon(lockIconX, lockIconY, lockIconWidth, lockIconHeight);
	
	// Draw "Front Door Lock" text 
	setColor(0.45f, 0.45f, 0.45f);  // #737373
	float lockTextWidth = glutBitmapLength(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)"Front Door Lock");
	float lockTextY = lockIconY + lockIconHeight + 65; 
	drawText(lockIconX, lockTextY, "Front Door Lock", true);
	
	// Draw password input field
	setColor(0.85f, 0.85f, 0.85f);  // #d9d9d9
	float inputFieldX = lockSectionX + lockIconWidth + 20;
	float inputFieldY = lockSectionY + lockIconHeight / 2;  
	float inputFieldWidth = rectWidth - lockIconWidth - 60;
	float inputFieldHeight = 40;
	drawRoundedRectangle(inputFieldX, inputFieldY, inputFieldWidth, inputFieldHeight, 5);
	
	// Draw "Password" text inside the input field
	setColor(0.4f, 0.4f, 0.4f);  // Darker grey
	drawText(inputFieldX + 20, inputFieldY + inputFieldHeight / 2 + 5, "Password");
	
	// Draw unlock button
	setColor(0.58f, 0.73f, 1.0f);  // #94b9ff
	float lockButtonX = inputFieldX;
	float lockButtonY = inputFieldY + inputFieldHeight + 20;
	float lockButtonWidth = inputFieldWidth;
	float lockButtonHeight = 40;
	drawRoundedRectangle(lockButtonX, lockButtonY, lockButtonWidth, lockButtonHeight, lockButtonHeight / 2);
	
	// Draw "Unlock" text 
	setColor(1.0f, 1.0f, 1.0f);  // White
	float unlockTextWidth = glutBitmapLength(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)"Unlock");
	drawText(lockButtonX + (lockButtonWidth - unlockTextWidth) / 2, lockButtonY + lockButtonHeight / 2 + 5, "Unlock");

 	// Draw Spotify section 
    float spotifyX = startX;
    float spotifyY = startY + 2 * (rectHeight + padding);
    float spotifyWidth = 2 * rectWidth + padding;
    float spotifyHeight = longRectHeight;

    // Draw "Spotify" text
    setColor(0.45f, 0.45f, 0.45f);  // #737373
    float spotifyTextWidth = glutBitmapLength(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)"Spotify");
    drawText(spotifyX + (spotifyWidth - spotifyTextWidth) / 2, spotifyY + 30, "Spotify", true);

    // Draw song title and artist names
    const char* songInfo = "Payphone - Maroon 5, Wiz Khalifa";
    float songInfoWidth = glutBitmapLength(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)songInfo);
    drawText(spotifyX + (spotifyWidth - songInfoWidth) / 2, spotifyY + 55, songInfo, false);

    // Draw progress bar
    float progressBarWidth = spotifyWidth * 0.4f;  
    drawProgressBar(spotifyX + (spotifyWidth - progressBarWidth) / 2, spotifyY + spotifyHeight - 50, progressBarWidth, 4, 0.3f);

    // Draw control icons
    float iconSize = 20;
    float iconSpacing = iconSize * 2;  
    float totalIconsWidth = iconSize * 3 + iconSpacing * 2;
    float iconsStartX = spotifyX * 1.1 + (spotifyWidth - totalIconsWidth) / 2;
    drawSpotifyControls(iconsStartX, spotifyY + spotifyHeight - 35, iconSize, iconSpacing);
}

void drawScene2() {
    // Draw the main content area
    setColor(200.0f/255.0f, 200.0f/255.0f, 200.0f/255.0f); // Light grey
    drawRoundedRectangle(50, 50, WIDTH - 100, HEIGHT - 100, CORNER_RADIUS);

    // Draw gradient sidebar
    drawGradientRoundedRectangle(50, 50, SIDEBAR_WIDTH, HEIGHT - 100, CORNER_RADIUS,
                                 0.58f, 0.73f, 1.0f,  // #94b9ff
                                 0.80f, 1.0f, 0.85f); // #cdffd8

    setColor(1.0f, 1.0f, 1.0f); // White
    drawFilledCircle(50 + SIDEBAR_WIDTH / 2, 120, CIRCLE_RADIUS, 40);

    // Draw logo
    drawLogo(50 + SIDEBAR_WIDTH / 2, 120, CIRCLE_RADIUS * 1.5);

    // Draw menu items
    setColor(1.0f, 1.0f, 1.0f); // White
    float menuItemSize = 20.0f;
    float menuItemSpacing = 60.0f;
    float menuStartY = 225.0f;
    drawMenuItem(70, menuStartY, menuItemSize, "Home", drawHomeIcon);
    drawMenuItem(70, menuStartY + menuItemSpacing, menuItemSize, "Devices", drawDeviceIcon);
    drawMenuItem(70, menuStartY + 2 * menuItemSpacing, menuItemSize, "Notifications", drawBellIcon);
    drawMenuItem(70, menuStartY + 3 * menuItemSpacing, menuItemSize, "Settings", drawSettingsIcon);
    
    // Draw the new curved square on the right grey area
    setColor(1.0f, 1.0f, 1.0f);
    drawRightCurveSquare(215.0f, 60.0f, 520.0f, 480.0f);  // Adjust these values based on your layout
    
    // Draw back arrow and text
    float backTextX = 225.0f;    // X position for the back button
    float backTextY = 90.0f;     // Y position for the back button
    float arrowY = backTextY - 6.0f; // Y position for the arrow

    // Set color for both arrow and text
    setColor(0.5f, 0.5f, 0.5f);  // Gray color

    // Draw back arrow
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(backTextX, arrowY - 3);
        glVertex2f(backTextX + 8, arrowY - 7);
        glVertex2f(backTextX, arrowY - 3);
        glVertex2f(backTextX + 8, arrowY + 1);
    glEnd();
    glLineWidth(1.0f); // Reset line width

    // Draw "Back" text (now in the same gray color)
    drawText(backTextX + 15, backTextY - 5, "Back", true); 

    // Draw "Light" text inside the big curved square at top-center
    setColor(0.45f, 0.45f, 0.45f);
    float textX = 215.0f + 520.0f / 2.1f;  // Center X position of the curved square
    float textY = 60.0f + 20.0f;  // Top-center Y position (adjust for padding from the top edge)
    drawText(textX, textY, "Light", true); // Adjust text size and style as need
    
    // Draw the four smaller squares with text
    float squareWidth = 230.0f; // Width of the new smaller squares
    float squareHeight = 205.0f; // Height of the new smaller squares
    float squareSpacing = 20.0f; // Spacing between squares
    float startX = 235.0f; // Starting X position of the first square
    float startY = textY + 30.0f; // Y position just below the "Light" text

	setColor(0.85f, 0.85f, 0.85f);
    // Draw first row of squares and add text
    drawRightCurveSquare(startX, startY, squareWidth, squareHeight);
    drawRightCurveSquare(startX + squareWidth + squareSpacing, startY, squareWidth, squareHeight);
    // Draw second row of squares and add text
    float secondRowY = startY + squareHeight + squareSpacing / 2; // Y position for second row
    drawRightCurveSquare(startX, secondRowY, squareWidth, squareHeight);
    drawRightCurveSquare(startX + squareWidth + squareSpacing, secondRowY, squareWidth, squareHeight);
    
    setColor(0.0f, 0.0f, 0.0f); // Black color
    drawText(startX + 15, startY + 20, "Living Room", false); // Text inside the first square (top-left corner)
    drawText(startX + 15, startY + 70, "Intensity", false); // Add "Intensity" below
    drawText(startX + 15, startY + 130, "Lighting Colour", false); 
    drawThreeColoredCircles(startX + 15, startY + 160, selectedLivingRoomColor);
    drawSlider(245.0f, 200.0f, 120.0f, 10.0f, sliderLivingRoom); // Living Room
    
    setColor(0.0f, 0.0f, 0.0f); // Black color
    drawText(startX + squareWidth + squareSpacing + 15, startY + 20, "Bedroom", false); // Text inside the second square (top-left corner)
    drawText(startX + squareWidth + squareSpacing + 15, startY + 70, "Intensity", false); // Add "Intensity" below
    drawText(startX + squareWidth + squareSpacing + 15, startY + 130, "Lighting  Colour", false);
    drawThreeColoredCircles(startX + squareWidth + squareSpacing + 15, startY + 160, selectedBedroomColor);
    drawSlider(500.0f, 200.0f, 120.0f, 10.0f, sliderBedroom); // Bedroom
    
    setColor(0.0f, 0.0f, 0.0f); // Black color
    drawText(startX + 15, secondRowY + 20, "Kitchen", false); // Text inside the third square (top-left corner)
    drawText(startX + 15, secondRowY + 70, "Intensity", false); // Add "Intensity" below
    drawText(startX + 15, secondRowY + 130, "Lighting Colour", false);
    drawThreeColoredCircles(startX + 15, secondRowY + 160, selectedKitchenColor);
    drawSlider(245.0f, 415.0f, 120.0f, 10.0f, sliderKitchen); // Kitchen
    
    setColor(0.0f, 0.0f, 0.0f); // Black color
    drawText(startX + squareWidth + squareSpacing + 15, secondRowY + 20, "Study Room", false); // Text inside the fourth square (top-left corner)
    drawText(startX + squareWidth + squareSpacing + 15, secondRowY + 70, "Intensity", false); // Add "Intensity" below
    drawText(startX + squareWidth + squareSpacing + 15, secondRowY + 130, "Lighting Colour", false);
    drawThreeColoredCircles(startX + squareWidth + squareSpacing + 15, secondRowY + 160, selectedStudyRoomColor);
    drawSlider(500.0f, 410.0f, 120.0f, 10.0f, sliderStudyRoom); // Study Room

	// Draw toggle switches at the top-right corner of each square
    float toggleWidth = 60.0f;  // Width of the toggle switch
    float toggleHeight = 30.0f; // Height of the toggle switch
    float offsetX = squareWidth - toggleWidth - 10.0f;  // Position of the toggle switch (top-right of square)
    float offsetY = 5.0f;  // Y offset to align with the top edge    
    drawToggleSwitch(startX + offsetX, startY + offsetY, toggleWidth, toggleHeight, toggleLivingRoom);
	drawToggleSwitch(startX + squareWidth + squareSpacing + offsetX, startY + offsetY, toggleWidth, toggleHeight, toggleBedroom);
	drawToggleSwitch(startX + offsetX, secondRowY + offsetY, toggleWidth, toggleHeight, toggleKitchen);
	drawToggleSwitch(startX + squareWidth + squareSpacing + offsetX, secondRowY + offsetY, toggleWidth, toggleHeight, toggleStudyRoom);
    
    // Draw lines below toggle buttons
    setColor(0.0f, 0.0f, 0.0f); // Black color
    // Draw lines below the top-left text inside each square
    float textLineOffset = 25.0f; // Adjust offset for the line below the text
    for (int row = 0; row < 2; row++) { // Top and bottom rows
        for (int col = 0; col < 2; col++) { // Left and right squares
            float currentStartX = startX + (col * (squareWidth + squareSpacing)) ; // Start from the margin
            float currentStartY = startY + (row * (squareHeight + squareSpacing / 2)) + 20 + textLineOffset;

            // First line under text
            glBegin(GL_LINES);
            glVertex2f(currentStartX, currentStartY);
            glVertex2f(currentStartX + squareWidth, currentStartY); // Line spans most of the square width
            glEnd();

        }
    }


}

void drawScene3(){
    const int WIDTH = 800;
    const int HEIGHT = 600;
    const int SIDEBAR_WIDTH = 150;
    const float CORNER_RADIUS = 30.0f;
    const float CIRCLE_RADIUS = 35.0f;

    // Constants for layout
    float contentWidth = WIDTH - SIDEBAR_WIDTH - 100;
    float startX = SIDEBAR_WIDTH + 60;
    float startY = 65;
    float longRectHeight = HEIGHT - 60 - startY;

    // Main content area
    setColor(1.0f, 1.0f, 1.0f); // White
    drawRoundedRectangle(startX, startY, 2 * ((contentWidth - 30) / 2) + 5, longRectHeight, CORNER_RADIUS);
    
    // Main content area text
    float backTextX = startX + 30;
    float backTextY = startY + 35;
    float arrowY = backTextY - 6;
    float cctvTextX = startX + (contentWidth / 2) - 50;
    float cctvTextY = startY + 45;
    
    // Draw back arrow
    setColor(0.5f, 0.5f, 0.5f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(backTextX, arrowY - 3);
        glVertex2f(backTextX + 8, arrowY - 7);
        glVertex2f(backTextX, arrowY - 3);
        glVertex2f(backTextX + 8, arrowY + 1);
    glEnd();
    
    // Draw "Back" text
    drawText(backTextX + 15, backTextY - 5, "Back", true);
    
    // Draw "CCTV" text
    float color[3] = {0.0f, 0.0f, 0.0f};
    float scale = 0.21f;
    drawText1(cctvTextX, cctvTextY, "CCTV", scale, color);
    
    // Button dimensions and spacing
    float buttonWidth = 115.0f;
    float buttonHeight = 43.0f;
    float buttonSpacing = 10.0f;
    float buttonsStartX = startX + 15;
    float buttonsStartY = startY + 75;
    
    // Draw the four buttons
    const char* buttonLabels[] = {"Living Room", "Bedroom", "Kitchen", "Study Room"};
    for (int i = 0; i < 4; i++) {
        float currentX = buttonsStartX + i * (buttonWidth + buttonSpacing);
        
        // Set button color to #d9d9d9 (217, 217, 217)
        setColor(0.851f, 0.851f, 0.851f);
        
        // Calculate button dimensions based on animation state
        float finalWidth = buttonWidth;
        float finalHeight = buttonHeight;
        float finalX = currentX;
        float finalY = buttonsStartY;
        
        // Apply animation if this button is currently pressed
        if (pressedButton == i) {
            // Scale down to 90%
            finalWidth *= 0.9f;
            finalHeight *= 0.9f;
            // Adjust position to keep button centered
            finalX += (buttonWidth - finalWidth) / 2;
            finalY += (buttonHeight - finalHeight) / 2;
        }
        
        // Draw the button
        drawRoundedRectangle(finalX, finalY, finalWidth, finalHeight, 20.0f);
        
        // Button text
        setColor(0.0f, 0.0f, 0.0f); // Black text
        float textX = finalX + finalWidth/2 - strlen(buttonLabels[i])*3.5f;
        float textY = finalY + finalHeight/2 + 3;
        if (buttonLabels[i] == "Kitchen") {
	        // Draw "itchen" normally
	        drawText(textX + 7.0f, textY, "itchen", true);
	        // Draw "K" with extra boldness
	        drawText(textX, textY, "K", true);
	        drawText(textX + 0.5f, textY, "K", true);
	        drawText(textX, textY + 0.5f, "K", true);
	    } else {
	        // Draw other buttons normally
	        drawText(textX, textY, buttonLabels[i], true);
	    }
    }
    
    // CCTV footage section
    float smallerWidth = contentWidth - 55;
    float smallerHeight = longRectHeight - 155;
    float smallerStartX = startX + 15;
    float smallerStartY = startY + 135;
    setColor(0.45f, 0.45f, 0.45f);
    drawRoundedRectangle(smallerStartX, smallerStartY, smallerWidth, smallerHeight, CORNER_RADIUS);
}

void drawLivingRoomScene() {
	const int WIDTH = 800;
	const int HEIGHT = 600;
	const int SIDEBAR_WIDTH = 150;
	const float CORNER_RADIUS = 30.0f;
	const float CIRCLE_RADIUS = 35.0f;

    // Constants for layout
    float contentWidth = WIDTH - SIDEBAR_WIDTH - 100;
    float startX = SIDEBAR_WIDTH + 60;
    float startY = 65;
    float longRectHeight = HEIGHT - 60 - startY;

    // Main content area
    setColor(1.0f, 1.0f, 1.0f); // White
    drawRoundedRectangle(startX, startY, 2 * ((contentWidth - 30) / 2) + 5, longRectHeight, CORNER_RADIUS);
	
	// Main content area text
	float backTextX = startX + 30;
	float backTextY = startY + 35;  // Keep this the same for "Back" text
	float arrowY = backTextY - 6;  // Move the arrow up by 10 units
	float cctvTextX = startX + (contentWidth / 2) - 50;
	float cctvTextY = startY + 45;	
	
	// Draw back arrow using lines
	setColor(0.5f, 0.5f, 0.5f); // Gray color for arrow and "Back"
	glLineWidth(2.0f);
	glBegin(GL_LINES);
	    // First line of arrow (top)
	    glVertex2f(backTextX, arrowY - 3);
	    glVertex2f(backTextX + 8, arrowY - 7);
	    // Second line of arrow (bottom)
	    glVertex2f(backTextX, arrowY - 3);
	    glVertex2f(backTextX + 8, arrowY + 1);
	glEnd();
	
	// Draw "Back" text
	drawText(backTextX + 15, backTextY - 5, "Back", true);
	
	// Define color (black)
	float color[3] = {0.0f, 0.0f, 0.0f}; // RGB black
	// Define scale for the text (adjust as needed)
	float scale = 0.21f;  // Adjust scale based on the desired size
	
	// Call the drawText function to replace the original text drawing code
	drawText1(cctvTextX, cctvTextY, "CCTV", scale, color);

	
	// Button dimensions and spacing
	float buttonWidth = 115.0f;
	float buttonHeight = 43.0f;
	float buttonSpacing = 10.0f;
	float buttonsStartX = startX + 15;
	float buttonsStartY = startY + 75;
	
	// Draw the four buttons
	const char* buttonLabels[] = {"Living Room", "Bedroom", "Kitchen", "Study Room"};
	for (int i = 0; i < 4; i++) {
	    float currentX = buttonsStartX + i * (buttonWidth + buttonSpacing);
	    
	    setColor(0.851f, 0.851f, 0.851f);
        
        // Calculate button dimensions based on animation state
        float finalWidth = buttonWidth;
        float finalHeight = buttonHeight;
        float finalX = currentX;
        float finalY = buttonsStartY;
        
        // Apply animation if this button is currently pressed
        if (pressedButton == i) {
            // Scale down to 90%
            finalWidth *= 0.9f;
            finalHeight *= 0.9f;
            // Adjust position to keep button centered
            finalX += (buttonWidth - finalWidth) / 2;
            finalY += (buttonHeight - finalHeight) / 2;
        }
        
        if (i == 0) {
            setColor(0.58f, 0.725f, 1.0f); // #94b9ff
        }
        
        // Draw the button
        drawRoundedRectangle(finalX, finalY, finalWidth, finalHeight, 20.0f);
	    
	    // Button text
	    setColor(0.0f, 0.0f, 0.0f); // Black text
	    float textX = finalX + finalWidth/2 - strlen(buttonLabels[i])*3.5f;
        float textY = finalY + finalHeight/2 + 3;
	    
	    if (buttonLabels[i] == "Kitchen") {
	        // Draw "itchen" normally
	        drawText(textX + 7.0f, textY, "itchen", true);
	        // Draw "K" with extra boldness
	        drawText(textX, textY, "K", true);
	        drawText(textX + 0.5f, textY, "K", true);
	        drawText(textX, textY + 0.5f, "K", true);
	    } else {
	        // Draw other buttons normally
	        drawText(textX, textY, buttonLabels[i], true);
	    }
	}
	

    // CCTV footage section
    float smallerWidth = contentWidth - 55, smallerHeight = longRectHeight - 155;
    float smallerStartX = startX + 15, smallerStartY = startY + 135;
    setColor(0.808f, 0.733f, 0.667f);
    drawRoundedRectangle(smallerStartX, smallerStartY, smallerWidth, smallerHeight, CORNER_RADIUS);

    // TV screen
    float tvScreenWidth = smallerWidth * 0.65f, tvScreenHeight = smallerHeight * 0.4f;
    float tvScreenStartX = smallerStartX + (smallerWidth - tvScreenWidth) / 2.0f, tvScreenStartY = smallerStartY + (smallerHeight - tvScreenHeight) / 3.5f;
    setColor(0.0f, 0.0f, 0.0f); // Black
    drawRectangle(tvScreenStartX, tvScreenStartY, tvScreenWidth, tvScreenHeight);

    // Drawer below TV
    float drawerWidth = tvScreenWidth * 0.65f, drawerHeight = smallerHeight * 0.20f;
    float drawerStartX = tvScreenStartX + 60.0f, drawerStartY = tvScreenStartY + 140.0f;
    setColor(0.623f, 0.533f, 0.435f); // Brown
    drawRectangle(drawerStartX, drawerStartY, drawerWidth, drawerHeight);
    setColor(0.0f, 0.0f, 0.0f); glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP); glVertex2f(drawerStartX, drawerStartY); glVertex2f(drawerStartX + drawerWidth, drawerStartY); glVertex2f(drawerStartX + drawerWidth, drawerStartY + drawerHeight); glVertex2f(drawerStartX, drawerStartY + drawerHeight); glEnd();

    // Couch
    float couchWidth = tvScreenWidth + 50.0f, couchHeight = smallerHeight - 250;
    float couchStartX = drawerStartX - 85.0f, couchStartY = drawerStartY + 50.0f;
    setColor(0.984f, 0.757f, 0.333f); // Yellow
    drawRectangle(couchStartX, couchStartY, couchWidth, couchHeight);
    setColor(0.486f, 0.122f, 0.0f); glLineWidth(2.0f); // Black border
    glBegin(GL_LINE_LOOP);
    glVertex2f(couchStartX - 1.0f, couchStartY - 1.0f); glVertex2f(couchStartX + couchWidth + 1.0f, couchStartY - 1.0f);
    glVertex2f(couchStartX + couchWidth + 1.0f, couchStartY + couchHeight + 1.0f); glVertex2f(couchStartX - 1.0f, couchStartY + couchHeight + 1.0f);
    glEnd();

    // Couch handles
    float handleWidth = 40.0f, handleHeight = 50.0f;
    float handlePositions[2][2] = {{couchStartX - handleWidth - 1.5f, couchStartY - handleHeight + 70}, {couchStartX + couchWidth + 1.5f, couchStartY - handleHeight + 70}};
    for (int i = 0; i < 2; i++) {
        setColor(0.612f, 0.325f, 0.118f); // Brown
        drawRectangle(handlePositions[i][0], handlePositions[i][1], handleWidth, handleHeight);
        setColor(0.486f, 0.122f, 0.0f); // Black border
        glBegin(GL_LINE_LOOP);
        glVertex2f(handlePositions[i][0] - 1.0f, handlePositions[i][1] - 1.0f);
        glVertex2f(handlePositions[i][0] + handleWidth + 1.0f, handlePositions[i][1] - 1.0f);
        glVertex2f(handlePositions[i][0] + handleWidth + 1.0f, handlePositions[i][1] + handleHeight + 1.0f);
        glVertex2f(handlePositions[i][0] - 1.0f, handlePositions[i][1] + handleHeight + 1.0f);
        glEnd();
    }
}

void drawBedroomScene() {
    const int WIDTH = 800;
    const int HEIGHT = 600;
    const int SIDEBAR_WIDTH = 150;
    const float CORNER_RADIUS = 30.0f;
    const float CIRCLE_RADIUS = 35.0f;

    // Constants for layout
    float contentWidth = WIDTH - SIDEBAR_WIDTH - 100;
    float startX = SIDEBAR_WIDTH + 60;
    float startY = 65;
    float longRectHeight = HEIGHT - 60 - startY;

    // Main content area
    setColor(1.0f, 1.0f, 1.0f); // White
    drawRoundedRectangle(startX, startY, 2 * ((contentWidth - 30) / 2) + 5, longRectHeight, CORNER_RADIUS);
    
    // Main content area text
    float backTextX = startX + 30;
    float backTextY = startY + 35;
    float arrowY = backTextY - 6;
    float cctvTextX = startX + (contentWidth / 2) - 50;
    float cctvTextY = startY + 45;    
    
    // Draw back arrow using lines
    setColor(0.5f, 0.5f, 0.5f); // Gray color for arrow and "Back"
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(backTextX, arrowY - 3);
        glVertex2f(backTextX + 8, arrowY - 7);
        glVertex2f(backTextX, arrowY - 3);
        glVertex2f(backTextX + 8, arrowY + 1);
    glEnd();
    
    // Draw "Back" text
    drawText(backTextX + 15, backTextY - 5, "Back", true);
    
    // Define color (black)
    float color[3] = {0.0f, 0.0f, 0.0f}; // RGB black
    // Define scale for the text (adjust as needed)
    float scale = 0.21f;  // Adjust scale based on the desired size
    
    // Call the drawText function to replace the original text drawing code
    drawText1(cctvTextX, cctvTextY, "CCTV", scale, color);

    // Button dimensions and spacing
    float buttonWidth = 115.0f;
    float buttonHeight = 43.0f;
    float buttonSpacing = 10.0f;
    float buttonsStartX = startX + 15;
    float buttonsStartY = startY + 75;
    
    // Draw the four buttons
    const char* buttonLabels[] = {"Living Room", "Bedroom", "Kitchen", "Study Room"};
    for (int i = 0; i < 4; i++) {
        float currentX = buttonsStartX + i * (buttonWidth + buttonSpacing);
        
        // Set button color to #d9d9d9 (217, 217, 217)
        setColor(0.851f, 0.851f, 0.851f);
        
        // Calculate button dimensions based on animation state
        float finalWidth = buttonWidth;
        float finalHeight = buttonHeight;
        float finalX = currentX;
        float finalY = buttonsStartY;
        
        // Apply animation if this button is currently pressed
        if (pressedButton == i) {
            // Scale down to 90%
            finalWidth *= 0.9f;
            finalHeight *= 0.9f;
            // Adjust position to keep button centered
            finalX += (buttonWidth - finalWidth) / 2;
            finalY += (buttonHeight - finalHeight) / 2;
        }
        
        // Highlight the active button (Bedroom in this case)
        if (i == 1) {
            setColor(0.58f, 0.725f, 1.0f); // #94b9ff
        }
        
        // Draw the button
        drawRoundedRectangle(finalX, finalY, finalWidth, finalHeight, 20.0f);
        
        // Button text
        setColor(0.0f, 0.0f, 0.0f); // Black text
        float textX = finalX + finalWidth/2 - strlen(buttonLabels[i])*3.5f;
        float textY = finalY + finalHeight/2 + 3;
        
        if (buttonLabels[i] == "Kitchen") {
	        // Draw "itchen" normally
	        drawText(textX + 7.0f, textY, "itchen", true);
	        // Draw "K" with extra boldness
	        drawText(textX, textY, "K", true);
	        drawText(textX + 0.5f, textY, "K", true);
	        drawText(textX, textY + 0.5f, "K", true);
	    } else {
	        // Draw other buttons normally
	        drawText(textX, textY, buttonLabels[i], true);
	    }
    }
    
    // CCTV footage section
    float smallerWidth = contentWidth - 55;
    float smallerHeight = longRectHeight - 155;
    float smallerStartX = startX + 15;
    float smallerStartY = startY + 135;
    setColor(0.482f, 0.651f, 0.769f); // Blue
    drawRoundedRectangle(smallerStartX, smallerStartY, smallerWidth, smallerHeight, CORNER_RADIUS);
    
    // Bottom gray rectangle
    float grayRectHeight = 60; // Height of the bottom rectangle
    float grayStartY = startY + longRectHeight - grayRectHeight - 20; // Position it below the existing content
    
    // Modify startX and grayRectWidth
    float newStartX = startX + 15; // Move startX 15 units to the right
    float grayRectWidth = contentWidth - 55; // Reduce the width by 50 units
    
    setColor(0.851f, 0.851f, 0.851f); // Light gray color
    drawRectangle(newStartX, grayStartY, grayRectWidth, grayRectHeight);
    
    // Add a window rectangle in the center of the main content area
    float windowWidth = contentWidth - 350; // Window width (smaller than the main content area)
    float windowHeight = longRectHeight - 300; // Window height (smaller than the main content area)
    
    float windowStartX = startX + (contentWidth - windowWidth) - 80; // Center the window horizontally
    float windowStartY = startY + (longRectHeight - windowHeight) / 1.8; // Center the window vertically
    
    setColor(0.773f, 0.961f, 1.0f); // Set the color to light blue
    drawRectangle(windowStartX, windowStartY, windowWidth, windowHeight); // Draw the window
    
    // Add a rectangle on top of the window with the same width but smaller height
    float topRectHeight = 10; // Height of the top rectangle (adjust as needed)
    float topRectStartY = windowStartY - topRectHeight; // Position the rectangle above the window
    float topRectWidth = windowWidth + 20;  // Make the top rectangle 20 units wider than the window
    float topRectStartX = windowStartX - 10;
    
    setColor(0.835f, 0.592f, 0.388f); // Use the same color as the window
    drawRectangle(topRectStartX, topRectStartY, topRectWidth, topRectHeight); // Draw the top rectangle

    // Add a vertical rectangle in the middle of the top window rectangle
    float verticalRectWidth = 30;  // Width of the vertical rectangle
    float verticalRectHeight = topRectHeight + 165;  // Same height as the top window rectangle
    float verticalRectStartX = topRectStartX + (topRectWidth / 2) - (verticalRectWidth / 2);  // Position it in the middle horizontally
    float verticalRectStartY = topRectStartY + 10;  // Align it with the top of the top window rectangle
    
    setColor(0.835f, 0.592f, 0.388f); // Use the same color as the window
    drawRectangle(verticalRectStartX, verticalRectStartY, verticalRectWidth, verticalRectHeight); // Draw the vertical rectangle

    // Add a horizontal line in the middle of the window
    float middleLineHeight = verticalRectWidth; // Height of the horizontal line (thin line for appearance)
    float middleLineWidth = 200; // Width of the line matches the vertical rectangle's width
    float middleLineStartX = windowStartX; // Center it horizontally in the window
    float middleLineStartY = windowStartY + (windowHeight / 2) - (middleLineHeight / 2); // Center it vertically in the window
    
    setColor(0.835f, 0.592f, 0.388f); // Use the same color as the vertical rectangle
    drawRectangle(middleLineStartX, middleLineStartY, middleLineWidth, middleLineHeight); // Draw the horizontal line

    // Add a horizontal line below the window
    float lineHeight = topRectHeight; // Height of the horizontal line
    float lineWidth = windowWidth; // Width of the line (matching the top rectangle width)
    float lineStartX = windowStartX; // Align it with the top rectangle
    float lineStartY = windowStartY + windowHeight; // Position it just below the window
    
    setColor(0.835f, 0.592f, 0.388f); // Use the same color as the window or a different color for contrast
    drawRectangle(lineStartX, lineStartY, lineWidth, lineHeight); // Draw the horizontal line

    // Curtain dimensions
    float curtainWidth = 40; // Width of the curtain (each side)
    float curtainHeight = windowHeight + 40; // Same height as the window
    
    // Curtain positions (left and right of the window inside)
    float leftCurtainStartX = windowStartX; // Padding inside the window for left curtain
    float rightCurtainStartX = windowStartX + windowWidth - curtainWidth; // Padding inside the window for right curtain
    float curtainStartY = windowStartY - 10; // Curtains start at the top of the window
    
    // Set curtain color (e.g., a dark color for curtains)
    setColor(0.827f, 0.569f, 0.565f); // Dark gray color for the curtains
    
    // Draw the left curtain inside the window
    drawRectangle(leftCurtainStartX, curtainStartY, curtainWidth, curtainHeight);
    
    // Draw the right curtain inside the window
    drawRectangle(rightCurtainStartX, curtainStartY, curtainWidth, curtainHeight);

    // Add a vertical rectangle (cupboard) on top of the gray rectangle and at the corner right of the CCTV curved rectangle
    float cupboardWidth = 20;  // Width of the cupboard
    float cupboardHeight = windowHeight - 50;  // Height of the cupboard
    float cupboardStartX = smallerStartX + smallerWidth - cupboardWidth; // Align it with the right edge of the CCTV section
    float cupboardStartY = grayStartY - cupboardHeight + 20; // Place it on top of the gray rectangle

    // Define border dimensions
    float borderThickness = 2.0f; // Thickness of the border
    float borderWidth = cupboardWidth + borderThickness * 1;  // Border width
    float borderHeight = cupboardHeight + borderThickness * 2;  // Border height
    float borderStartX = cupboardStartX - borderThickness; // Shift left to cover the border thickness
    float borderStartY = cupboardStartY - borderThickness; // Shift up to cover the border thickness
    
    // Set the border color (e.g., black or a dark contrasting color)
    setColor(0.745f, 0.118f, 0.141f);
    drawRectangle(borderStartX, borderStartY, borderWidth, borderHeight); // Draw the border
    
    // Draw the cupboard inside the border
    setColor(0.929f, 0.392f, 0.282f); // Cupboard color (rgba(237,100,72,255))
    drawRectangle(cupboardStartX, cupboardStartY, cupboardWidth, cupboardHeight); // Draw the cupboard

    // Add a horizontal rectangle in the middle of the cupboard
    float horizontalWidth = cupboardWidth;  // Horizontal rectangle width slightly wider than the cupboard
    float horizontalHeight = 5;  // Height of the horizontal rectangle
    
    // Position the horizontal rectangle in the middle of the cupboard
    float horizontalStartX = cupboardStartX;  // Center it horizontally
    float horizontalStartY = cupboardStartY + (cupboardHeight - horizontalHeight) / 2;  // Center it vertically
    
    // Set color for the horizontal rectangle (can be same as cupboard or different)
    setColor(0.745f, 0.110f, 0.133f);  // Same color as the cupboard or choose another color
    drawRectangle(horizontalStartX, horizontalStartY, horizontalWidth, horizontalHeight); // Draw the horizontal rectangle

    // Add a rectangle on top of the cupboard with modified width
    topRectHeight = 5;  // Height of the top rectangle
    topRectWidth = cupboardWidth + 5;  // Modify width of the top rectangle (e.g., 10 units wider)
    topRectStartY = cupboardStartY - topRectHeight;  // Position it above the cupboard
    
    setColor(0.745f, 0.110f, 0.133f);  // Same color as the horizontal rectangle
    drawRectangle(cupboardStartX - 5, topRectStartY, topRectWidth, topRectHeight); // Draw the top rectangle
    
    // Add a rectangle at the bottom of the cupboard with modified width
    float bottomRectHeight = 5;  // Height of the bottom rectangle
    float bottomRectWidth = cupboardWidth + 5;  // Modify width of the bottom rectangle (e.g., 10 units wider)
    float bottomRectStartY = cupboardStartY + cupboardHeight;  // Position it below the cupboard
    
    setColor(0.745f, 0.110f, 0.133f);  // Same color as the horizontal rectangle
    drawRectangle(cupboardStartX - 5, bottomRectStartY, bottomRectWidth, bottomRectHeight); // Draw the bottom rectangle
    
    // Add handles to the cupboard
    float handleWidth = 10;  // Width of the handle
    float handleHeight = 10;  // Height of the handle
    
    // Position the handles vertically in the center of the cupboard
    float handleStartX = cupboardStartX + (cupboardWidth - handleWidth) - 20; // Center the handle horizontally
    float handleStartY = cupboardStartY + (cupboardHeight - handleHeight) - 90; // Center the handle vertically
    
    setColor(0.741f, 0.259f, 0.263f);  // Black color for the handles
    drawRectangle(handleStartX, handleStartY, handleWidth, handleHeight); // Draw the first handle
    
    // Optionally, you can add a second handle at the bottom or top (depending on the design)
    float secondHandleStartY = handleStartY + cupboardHeight - handleHeight - 40; // Place second handle near the bottom
    drawRectangle(handleStartX, secondHandleStartY, handleWidth, handleHeight); // Draw the second handle

    // Add a bed inside the CCTV footage section, above the bottom gray rectangle
    float bedWidth = 180; // Bed width
    float bedHeight = 45; // Bed height (same height as the gray rectangle)
    float radius = 15; // Radius for rounded corners
    
    // Position the bed relative to the CCTV footage section
    float bedStartX = smallerStartX; // Add some padding from the left side
    float bedStartY = grayStartY - bedHeight - 20; // Position the bed above the gray rectangle
    
    setColor(1.0f, 1.0f, 1.0f); // Color for the bed
    
    // Draw the bed as a rounded rectangle
    drawRoundedRectangle(bedStartX, bedStartY, bedWidth, bedHeight, radius); // Draw the rounded bed
    
    // Add a horizontal rounded rectangle first, aligned with the bed
    float horizontalRoundedRectWidth = bedWidth - 40;  // Width for the horizontal rounded rectangle
    float horizontalRoundedRectHeight = bedHeight;  // Same height as the bed
    float horizontalRoundedRectRadius = radius;  // Same corner radius as the bed
    
    // Position the horizontal rounded rectangle relative to the bed
    float horizontalRoundedRectStartX = bedStartX + (bedWidth - horizontalRoundedRectWidth) + 10; // Center it horizontally in the bed
    float horizontalRoundedRectStartY = bedStartY; // Align it vertically with the bed
    
    setColor(0.275f, 0.639f, 0.745f); // Color for the horizontal rounded rectangle
    
    // Draw the horizontal rounded rectangle
    drawRoundedRectangle(horizontalRoundedRectStartX, horizontalRoundedRectStartY, horizontalRoundedRectWidth, horizontalRoundedRectHeight, horizontalRoundedRectRadius);
    
    // Add a vertical rounded rectangle in the middle of the bed after the horizontal rectangle
    float verticalRoundedRectWidth = 15;  // Width of the vertical rounded rectangle
    float verticalRoundedRectHeight = bedHeight + 10;  // Height of the vertical rounded rectangle
    float verticalRoundedRectRadius = 7.0f;  // Radius for rounded corners
    
    // Position the vertical rounded rectangle in the middle of the bed
    float verticalRoundedRectStartX = bedStartX + (bedWidth - verticalRoundedRectWidth) - 115; // Center it horizontally in the bed
    float verticalRoundedRectStartY = bedStartY - (verticalRoundedRectHeight - bedHeight) / 2; // Center it vertically in the bed
    
    setColor(0.424f, 0.808f, 0.796f); // Color for the vertical rounded rectangle
    
    // Draw the vertical rounded rectangle
    drawRoundedRectangle(verticalRoundedRectStartX, verticalRoundedRectStartY, verticalRoundedRectWidth, verticalRoundedRectHeight, verticalRoundedRectRadius);
    
    // Add a smaller rounded rectangle under the bed
    float smallerRectHeight = 20; // Decrease the height of the smaller rectangle
    float smallerRectWidth = bedWidth + 5; // Decrease the width of the smaller rectangle
    
    // Adjust the corner radius proportionally to the new size (if needed)
    float newRadius = 0.1f * smallerRectHeight; // Use a smaller radius for better proportion
    
    // Position the smaller rectangle just below the bed
    float smallerRectStartX = bedStartX; // Padding inside the bed's width
    float smallerRectStartY = bedStartY - smallerRectHeight + 65; // Position it below the bed with some space
    
    setColor(0.882f, 0.227f, 0.196f); // Color for the smaller rectangle (light gray)
    
    // Draw the smaller rounded rectangle under the bed
    drawRoundedRectangle(smallerRectStartX, smallerRectStartY, smallerRectWidth, smallerRectHeight, newRadius);

    // Add the first vertical rectangle below the small rounded rectangle
    verticalRectWidth = 15; // Width of the vertical rectangle
    verticalRectHeight = 25; // Height of the vertical rectangle
    
    // Position the first vertical rectangle below the smaller rounded rectangle
    verticalRectStartX = smallerRectStartX + 10; // Position it to the right of the smaller rectangle
    verticalRectStartY = smallerRectStartY - verticalRectHeight + 45; // Position it just below the smaller rectangle
    
    setColor(0.929f, 0.400f, 0.286f); 
    
    // Draw the first vertical rectangle
    drawRectangle(verticalRectStartX, verticalRectStartY, verticalRectWidth, verticalRectHeight);
    
    // Add another vertical rectangle with a different startX but same startY
    float secondVerticalRectStartX = verticalRectStartX + verticalRectWidth + 135; // Position it further to the right
    
    setColor(0.929f, 0.400f, 0.286f); 
    
    // Draw the second vertical rectangle
    drawRectangle(secondVerticalRectStartX, verticalRectStartY, verticalRectWidth, verticalRectHeight);
    
    // Picture frame dimensions
    float pictureFrameWidth = bedWidth - 90.0f;  // Slightly smaller than the bed width
    float pictureFrameHeight = 120.0f;  // Height of the picture frame, smaller than the bed height
    
    // Position the picture frame above the bed
    float pictureFrameStartX = bedStartX + 35.0f;  // Align with the bed horizontally
    float pictureFrameStartY = bedStartY + bedHeight - 200.0f;  // Position it above the bed
    
    // Set color for the picture frame (e.g., dark brown for a wooden frame)
    setColor(0.882f, 0.227f, 0.196f); // Dark brown color for the frame
    
    // Draw the picture frame as a rectangle
    drawRectangle(pictureFrameStartX, pictureFrameStartY, pictureFrameWidth, pictureFrameHeight);

    // Smaller rectangle inside the picture frame (representing the picture itself)
    float innerPictureWidth = pictureFrameWidth - 20.0f;  // Make it smaller than the frame width
    float innerPictureHeight = pictureFrameHeight - 20.0f;  // Make it smaller than the frame height
    
    // Position the smaller rectangle inside the picture frame
    float innerPictureStartX = pictureFrameStartX + 10.0f;  // Offset inside the frame
    float innerPictureStartY = pictureFrameStartY + 10.0f;  // Offset inside the frame

    // Now draw the inner rectangle on top of the outer border
    setColor(0.792f, 0.824f, 0.859f); 
    
    // Draw the inner rectangle inside the picture frame
    drawRectangle(innerPictureStartX, innerPictureStartY, innerPictureWidth, innerPictureHeight);

    // Rounded rectangle dimensions (inside the inner picture rectangle)
    float roundedRectWidth = innerPictureWidth - 20.0f;  // Slightly smaller than the inner picture width
    float roundedRectHeight = innerPictureHeight - 70.0f;  // Slightly smaller than the inner picture height
    float roundedRectRadius = 10.0f;  // Radius for rounded corners
    
    // Position the rounded rectangle in the middle of the inner picture rectangle
    float roundedRectStartX = innerPictureStartX + (innerPictureWidth - roundedRectWidth) / 2;  // Center horizontally
    float roundedRectStartY = innerPictureStartY + (innerPictureHeight - roundedRectHeight) / 2;  // Center vertically
    
    // Set color for the rounded rectangle (e.g., light blue)
    setColor(1.0f, 0.0f, 0.0f);  // Light blue color for the curved rectangle
    
    // Draw the rounded rectangle in the middle of the inner picture rectangle
    drawRoundedRectangle(roundedRectStartX, roundedRectStartY, roundedRectWidth, roundedRectHeight, roundedRectRadius);

    // Smaller Triangle (play button) dimensions
    float triangleBase = 10.0f;  // Reduced base length of the triangle
    float triangleHeight = 10.0f;  // Reduced height of the triangle
    
    // Position the smaller triangle (play button) in the center of the rounded rectangle
    float triangleStartX = roundedRectStartX + (roundedRectWidth - triangleBase) / 2;  // Center it horizontally
    float triangleStartY = roundedRectStartY + (roundedRectHeight - triangleHeight) / 2;  // Center it vertically
    
    // Set color for the play button (e.g., white)
    setColor(1.0f, 1.0f, 1.0f);  // White color for the play button
    
    // Draw the smaller triangle (play button) using a set of three vertices
    drawTriangle(
        triangleStartX, triangleStartY,  // First point (left corner of the triangle)
        triangleStartX + triangleBase, triangleStartY + triangleHeight / 2,  // Second point (right corner of the triangle)
        triangleStartX, triangleStartY + triangleHeight  // Third point (bottom corner of the triangle)
    );
}

void drawKitchenScene() {
    const int WIDTH = 800;
    const int HEIGHT = 600;
    const int SIDEBAR_WIDTH = 150;
    const float CORNER_RADIUS = 30.0f;
    const float CIRCLE_RADIUS = 35.0f;

    // Constants for layout
    float contentWidth = WIDTH - SIDEBAR_WIDTH - 100;
    float startX = SIDEBAR_WIDTH + 60;
    float startY = 65;
    float longRectHeight = HEIGHT - 60 - startY;

    // Main content area
    setColor(1.0f, 1.0f, 1.0f); // White
    drawRoundedRectangle(startX, startY, 2 * ((contentWidth - 30) / 2) + 5, longRectHeight, CORNER_RADIUS);
    
    // Main content area text
    float backTextX = startX + 30;
    float backTextY = startY + 35;
    float arrowY = backTextY - 6;
    float cctvTextX = startX + (contentWidth / 2) - 50;
    float cctvTextY = startY + 45;    
    
    // Draw back arrow using lines
    setColor(0.5f, 0.5f, 0.5f); // Gray color for arrow and "Back"
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(backTextX, arrowY - 3);
        glVertex2f(backTextX + 8, arrowY - 7);
        glVertex2f(backTextX, arrowY - 3);
        glVertex2f(backTextX + 8, arrowY + 1);
    glEnd();
    
    // Draw "Back" text
    drawText(backTextX + 15, backTextY - 5, "Back", true);
    
    // Define color (black)
    float color[3] = {0.0f, 0.0f, 0.0f}; // RGB black
    // Define scale for the text (adjust as needed)
    float scale = 0.21f;  // Adjust scale based on the desired size
    
    // Call the drawText function to replace the original text drawing code
    drawText1(cctvTextX, cctvTextY, "CCTV", scale, color);
    
    // Button dimensions and spacing
    float buttonWidth = 115.0f;
    float buttonHeight = 43.0f;
    float buttonSpacing = 10.0f;
    float buttonsStartX = startX + 15;
    float buttonsStartY = startY + 75;
    
    // Draw the four buttons
    const char* buttonLabels[] = {"Living Room", "Bedroom", "Kitchen", "Study Room"};
    for (int i = 0; i < 4; i++) {
        float currentX = buttonsStartX + i * (buttonWidth + buttonSpacing);
        
        // Set button color to #d9d9d9 (217, 217, 217)
        setColor(0.851f, 0.851f, 0.851f);
        
        // Calculate button dimensions based on animation state
        float finalWidth = buttonWidth;
        float finalHeight = buttonHeight;
        float finalX = currentX;
        float finalY = buttonsStartY;
        
        // Apply animation if this button is currently pressed
        if (pressedButton == i) {
            // Scale down to 90%
            finalWidth *= 0.9f;
            finalHeight *= 0.9f;
            // Adjust position to keep button centered
            finalX += (buttonWidth - finalWidth) / 2;
            finalY += (buttonHeight - finalHeight) / 2;
        }
        
        // Highlight the active button (Kitchen in this case)
        if (i == 2) {
            setColor(0.58f, 0.725f, 1.0f); // #94b9ff
        }
        
        // Draw the button
        drawRoundedRectangle(finalX, finalY, finalWidth, finalHeight, 20.0f);
        
        // Button text
        setColor(0.0f, 0.0f, 0.0f); // Black text
        float textX = finalX + finalWidth/2 - strlen(buttonLabels[i])*3.5f;
        float textY = finalY + finalHeight/2 + 3;
        if (buttonLabels[i] == "Kitchen") {
	        // Draw "itchen" normally
	        drawText(textX + 7.0f, textY, "itchen", true);
	        // Draw "K" with extra boldness
	        drawText(textX, textY, "K", true);
	        drawText(textX + 0.5f, textY, "K", true);
	        drawText(textX, textY + 0.5f, "K", true);
	    } else {
	        // Draw other buttons normally
	        drawText(textX, textY, buttonLabels[i], true);
	    }
    }
    
    // CCTV footage section
    float smallerWidth = contentWidth - 55;
    float smallerHeight = longRectHeight - 155;
    float smallerStartX = startX + 15;
    float smallerStartY = startY + 135;
    setColor(0.894f, 0.894f, 0.894); 
    drawRoundedRectangle(smallerStartX, smallerStartY, smallerWidth, smallerHeight, CORNER_RADIUS);

	// Bottom gray rectangle
	float grayRectHeight = 60; // Height of the bottom rectangle
	float grayStartY = startY + longRectHeight - grayRectHeight - 20; // Position it below the existing content
	
	// Modify startX and grayRectWidth
	float newStartX = startX + 15; // Move startX 15 units to the right
	float grayRectWidth = contentWidth - 55; // Reduce the width by 50 units
	
	setColor(0.988f, 0.941f, 0.855f); // Light gray color
	drawRectangle(newStartX, grayStartY, grayRectWidth, grayRectHeight);
	
	// Cabinet dimensions and position
	float cabinetWidth = smallerWidth * 0.4;  // Cabinet occupies 20% of the footage width
	float cabinetHeight = smallerHeight * 0.3; // Cabinet occupies 40% of the footage height
	float cabinetX = smallerStartX; // Position at bottom left with some padding
	float cabinetY = smallerStartY + smallerHeight - cabinetHeight - 15; // Position from bottom with padding
		
	// Draw cabinet body
	setColor(0.8706f, 0.7412f, 0.5216f); // White cabinet
	drawRectangle(cabinetX, cabinetY, cabinetWidth, cabinetHeight);

	// Add a smaller rounded rectangle above the cabinet
	float roundedRectHeight = 15.0f;  // Reduced height for the rounded rectangle
	float roundedRectWidth = cabinetWidth + 10;  // Reduced width for the rounded rectangle
	float roundedRectX = cabinetX; // Centered above the cabinet
	float roundedRectY = cabinetY - 15.0f; // Position above the cabinet with padding
	float cornerRadius = 5.0f;  // Smaller radius to fit the reduced size
	
	setColor(1.0f, 1.0f, 1.0f); // Match the cabinet's color
	drawRoundedRectangle(roundedRectX, roundedRectY, roundedRectWidth, roundedRectHeight, cornerRadius);

	// Add a vertical rectangle on top and in the middle of the rounded rectangle
	float verticalRectWidth = 20.0f;  // Width of the vertical rectangle
	float verticalRectHeight = 30.0f;  // Height of the vertical rectangle (above the rounded rectangle)
	float verticalRectX = roundedRectX + (roundedRectWidth - verticalRectWidth) / 1.3f;  // Centered horizontally
 	float verticalRectY = roundedRectY - verticalRectHeight;  // Positioned above the rounded rectangle
	
	setColor(0.478f, 0.478f, 0.486f); // RGB(150, 129, 103) in 3 decimal precision
	drawRectangle(verticalRectX, verticalRectY, verticalRectWidth, verticalRectHeight);

	// Add a smaller rectangle in the middle of the vertical rectangle
	float innerRectWidth = verticalRectWidth - 8.0f;  // Smaller width than the vertical rectangle
	float innerRectHeight = verticalRectHeight - 10.0f;  // Smaller height than the vertical rectangle
	float innerRectX = verticalRectX + (verticalRectWidth - innerRectWidth) / 2;  // Centered horizontally inside
	float innerRectY = verticalRectY + (verticalRectHeight - innerRectHeight) / 2;  // Centered vertically inside
	
	setColor(0.8f, 0.8f, 0.8f); // Light gray color for the inner rectangle
	drawRectangle(innerRectX, innerRectY, innerRectWidth, innerRectHeight);

	// Draw drawer handles
	float handleWidth = cabinetWidth * 0.15f;
	float handleHeight = 8.0f;
	float handleX = smallerStartX;
	
	// Bottom drawer handle
	float bottomHandleY = cabinetY + (cabinetHeight * 0.25f) - (handleHeight / 2) + 10;
	float radius = 4.0f; // Radius for rounded corners
	setColor(0.588f, 0.505f, 0.403f);
	drawRoundedRectangle(handleX, bottomHandleY, handleWidth, handleHeight, radius);
	
	// Add first vertical rectangle beside the gray drawer handle
	verticalRectWidth = 8.0f;  // Width of the vertical rectangle
	verticalRectHeight = cabinetHeight;  // Height of the vertical rectangle
	verticalRectX = handleX + handleWidth + 30.0f; // Position beside the handle with padding
	verticalRectY = cabinetY; // Align with the cabinet's base
	
	setColor(0.713f, 0.552f, 0.384f); // Color matching the cabinet
	drawRectangle(verticalRectX, verticalRectY, verticalRectWidth, verticalRectHeight);
	
	// Add second vertical rectangle to the right of the first one
	float secondVerticalRectX = verticalRectX + verticalRectWidth + 70.0f; // Add padding between the two rectangles
	drawRectangle(secondVerticalRectX, verticalRectY, verticalRectWidth, verticalRectHeight);

	// Add the first horizontal line in the middle of the two vertical rectangles
	float horizontalLineWidth = secondVerticalRectX - 232; // Distance between the two rectangles
	float horizontalLineHeight = 8.0f; // Thickness of the line
	float horizontalLineX = verticalRectX + verticalRectWidth; // Start at the end of the first rectangle
	float horizontalLineY = cabinetY + (verticalRectHeight / 2.0f) - (horizontalLineHeight / 2.0f) + 20.0f; // Center vertically
	
	setColor(0.713f, 0.552f, 0.384f); // Match the color of the rectangles
	drawRectangle(horizontalLineX, horizontalLineY, horizontalLineWidth, horizontalLineHeight);
	
	// Add the second horizontal line
	float secondHorizontalLineY = horizontalLineY - 30.0f; // Position below the first line with padding
	drawRectangle(horizontalLineX, secondHorizontalLineY, horizontalLineWidth, horizontalLineHeight);




	// Dimensions and position for the second cabinet (on top of the CCTV screen)
	float secondCabinetWidth = cabinetWidth;  // Same width as the first cabinet
	float secondCabinetHeight = cabinetHeight - 30;  // Same height as the first cabinet
	float secondCabinetX = smallerStartX; // Same X position for alignment
	float secondCabinetY = cabinetY - secondCabinetHeight - 110; // Position above the first cabinet, 20 units of padding
	
	// Draw the second cabinet body
	setColor(0.8706f, 0.7412f, 0.5216f); // Same color as the first cabinet
	drawRectangle(secondCabinetX, secondCabinetY, secondCabinetWidth, secondCabinetHeight);
	
	// Add a vertical rectangle in the middle of the second cabinet
	verticalRectWidth = 8.0f;  // Width of the vertical rectangle
	verticalRectHeight = secondCabinetHeight - 20.0f;  // Height of the vertical rectangle (same as cabinet height)
	verticalRectX = secondCabinetX + (secondCabinetWidth - verticalRectWidth) / 3.5f; // Centered horizontally
	verticalRectY = secondCabinetY;  // Aligned with the cabinet's base
	
	// Draw the vertical rectangle in the middle of the second cabinet
	setColor(0.713f, 0.552f, 0.384f); // Choose the desired color for the vertical rectangle
	drawRectangle(verticalRectX, verticalRectY, verticalRectWidth, verticalRectHeight);
	
	// Add another vertical rectangle to the right of the first vertical rectangle
	secondVerticalRectX = verticalRectX + verticalRectWidth + 70.0f;  // Position to the right with padding
	
	// Draw the second vertical rectangle
	drawRectangle(secondVerticalRectX, verticalRectY, verticalRectWidth, verticalRectHeight);
	
	// Add a horizontal rectangle beneath the vertical rectangles
	float horizontalRectWidth = secondCabinetWidth;  // Same width as the cabinet body
	float horizontalRectHeight = 8.0f;  // Set the height of the horizontal rectangle
	float horizontalRectX = secondCabinetX;  // Align with the cabinet's X position
	float horizontalRectY = verticalRectY + verticalRectHeight;  // Position below the vertical rectangles with padding
	
	// Draw the horizontal rectangle
	setColor(0.713f, 0.552f, 0.384f); // Use the same color for the horizontal rectangle
	drawRectangle(horizontalRectX, horizontalRectY, horizontalRectWidth, horizontalRectHeight);

	// Dimensions and position for the rounded rectangle between the two cabinets
	float roundedRectMiddleHeight = 15.0f;  // Height of the rounded rectangle
	float roundedRectMiddleWidth = cabinetWidth - 125;  // Width of the rounded rectangle (slightly larger than the cabinet)
	float roundedRectMiddleX = smallerStartX;  // Horizontally centered
	float roundedRectMiddleY = secondCabinetY + (cabinetHeight / 2.0f) + 35;  // Vertically centered between the two cabinets
	float cornerRadiusMiddle = 7.0f;  // Radius for rounded corners of the rectangle
	
	// Set color for the rounded rectangle (same as cabinet color or different for contrast)
	setColor(0.8706f, 0.7412f, 0.5216f); // Matching color with the cabinet	
	// Draw the rounded rectangle
	drawRoundedRectangle(roundedRectMiddleX, roundedRectMiddleY, roundedRectMiddleWidth, roundedRectMiddleHeight, cornerRadiusMiddle);

	// Dimensions and position for the rectangle below the rounded rectangle
	float rectBelowHeight = 8.0f;  // Height of the rectangle (adjust as needed)
	float rectBelowWidth = roundedRectMiddleWidth - 7;  // Same width as the rounded rectangle
	float rectBelowX = roundedRectMiddleX + 3;  // Align horizontally with the rounded rectangle
	float rectBelowY = roundedRectMiddleY + roundedRectMiddleHeight;  // Position below the rounded rectangle, with padding
	
	// Set color for the rectangle (same as rounded rectangle or different for contrast)
	setColor(0.713f, 0.552f, 0.384f); // You can use the same color or adjust for contrast
	
	// Draw the rectangle below the rounded rectangle
	drawRectangle(rectBelowX, rectBelowY, rectBelowWidth, rectBelowHeight);
	
	// Dimensions and position for the vertical rounded rectangle in the middle of the rounded rectangle
	float verticalRoundedRectWidth = 12.0f;  // Width of the vertical rectangle
	float verticalRoundedRectHeight = roundedRectMiddleHeight + 10;  // Height of the vertical rectangle (same as the rounded rectangle but adjusted for padding)
	float verticalRoundedRectX = roundedRectMiddleX + (roundedRectMiddleWidth - verticalRoundedRectWidth) / 1.5f;  // Centered horizontally
	float verticalRoundedRectY = roundedRectMiddleY + (roundedRectMiddleHeight - verticalRoundedRectHeight) + 15.0f;  // Vertically centered within the rounded rectangle
	float cornerRadiusVertical = 6.0f;  // Radius for rounded corners of the vertical rectangle
	
	// Set color for the vertical rounded rectangle (different color for contrast or same color as the rectangle)
	setColor(0.0f, 0.0f, 0.0f);  // Adjust the color as desired
	
	// Draw the vertical rounded rectangle in the middle of the rounded rectangle
	drawRoundedRectangle(verticalRoundedRectX, verticalRoundedRectY, verticalRoundedRectWidth, verticalRoundedRectHeight, cornerRadiusVertical);
	
	// Dimensions and position for the vertical rectangle below the vertical rounded rectangle
	float verticalRectBelowWidth = 5.0f;  // Width of the vertical rectangle (adjust as needed)
	float verticalRectBelowHeight = verticalRoundedRectHeight - 5;  // Height of the vertical rectangle (adjust based on the rounded rectangle height)
	float verticalRectBelowX = verticalRoundedRectX + (verticalRoundedRectWidth - verticalRectBelowWidth) / 2.0f;  // Centered horizontally with the rounded rectangle
	float verticalRectBelowY = verticalRoundedRectY + verticalRoundedRectHeight;  // Positioned below the vertical rounded rectangle with padding
	
	// Set color for the vertical rectangle (you can use the same color or adjust it for contrast)
	setColor(0.713f, 0.552f, 0.384f);  // You can adjust this color as desired
	
	// Draw the vertical rectangle below the vertical rounded rectangle
	drawRectangle(verticalRectBelowX, verticalRectBelowY, verticalRectBelowWidth, verticalRectBelowHeight);
	
	// Dimensions and position for the circle below the vertical rectangle
	float circleRadius = 18.0f;  // Radius of the circle (adjust as needed)
	float circleCenterX = verticalRectBelowX + verticalRectBelowWidth / 2.0f;  // Horizontally centered with the vertical rectangle
	float circleCenterY = verticalRectBelowY + verticalRectBelowHeight + 5.0f;  // Positioned below the vertical rectangle with padding
	
	// Set color for the circle (you can use the same color as the rectangle or adjust it)
	setColor(0.0f, 0.0f, 0.0f);  // Adjust the color as desired
	
	// Draw the filled circle
	drawFilledCircle(circleCenterX, circleCenterY, circleRadius, 100);  // 100 segments for a smooth circle


 	// Draw fridge in the middle of the CCTV footage
    float fridgeWidth = smallerWidth * 0.3;  // Fridge occupies 30% of the footage width
    float fridgeHeight = smallerHeight * 0.75; // Fridge occupies 85% of the footage height
    float fridgeX = smallerStartX + (smallerWidth - fridgeWidth) / 1.4; // Center horizontally
    float fridgeY = smallerStartY + (smallerHeight - fridgeHeight) / 1.3; // Center vertically
    cornerRadius = 20; // Rounded corners for the fridge

    // Border for the fridge
	float borderWidth = 3.0f; // Thickness of the border
	float borderFridgeWidth = fridgeWidth + borderWidth * 2;
	float borderFridgeHeight = fridgeHeight + borderWidth * 2;
	float borderFridgeX = fridgeX - borderWidth;
	float borderFridgeY = fridgeY - borderWidth;
	
	setColor(0.658f, 0.690f, 0.741f);; // Black border
	drawRoundedRectangle(borderFridgeX, borderFridgeY, borderFridgeWidth, borderFridgeHeight, cornerRadius);
	
	// Draw the fridge itself
	setColor(1.0f, 1.0f, 1.0f); // White fridge
	drawRoundedRectangle(fridgeX, fridgeY, fridgeWidth, fridgeHeight, cornerRadius);

	// Gray horizontal rectangle in the middle of the fridge
	grayRectHeight = 3; 
	grayRectWidth = fridgeWidth; // 80% of the fridge width
	float grayRectX = fridgeX + (fridgeWidth - grayRectWidth) / 2; // Center horizontally within the fridge
	float grayRectY = fridgeY + (fridgeHeight - grayRectHeight) / 1.8; // Center vertically within the fridge
	
	setColor(0.6588f, 0.6902f, 0.7412f); // Gray color
	drawRectangle(grayRectX, grayRectY, grayRectWidth, grayRectHeight);

	// Vertical rectangle from the middle of the horizontal rectangle to the top of the fridge
	verticalRectWidth = 3.0f; // Thickness of the vertical rectangle
	verticalRectHeight = grayRectY - fridgeY - 10; // Distance from the horizontal line to the top of the fridge
	verticalRectX = grayRectX + grayRectWidth / 2 - verticalRectWidth / 2; // Centered horizontally within the fridge
	verticalRectY = fridgeY + 10; // Top of the fridge
	
	setColor(0.6588f, 0.6902f, 0.7412f); // Gray color for the vertical rectangle
	drawRectangle(verticalRectX, verticalRectY, verticalRectWidth, verticalRectHeight);

	// Horizontal rectangle at the top of the vertical rectangle
	float topGrayRectX = grayRectX; // Same X as the first horizontal rectangle
	float topGrayRectY = verticalRectY; // Align it at the top of the vertical rectangle
	float topGrayRectWidth = grayRectWidth; // Same width as the first horizontal rectangle
	float topGrayRectHeight = grayRectHeight; // Same height as the first horizontal rectangle
	
	setColor(0.6588f, 0.6902f, 0.7412f); // Gray color
	drawRectangle(topGrayRectX, topGrayRectY, topGrayRectWidth, topGrayRectHeight);

	// Constants for the handle dimensions
	handleWidth = 15.0f; // Width of the handle
	handleHeight = 40.0f; // Same height as the vertical rectangle
	float handleRadius = 6.0f; // Radius for the curved corners
	
	// Left handle (curved rectangle) ? on the left of the vertical line
	float leftHandleX = verticalRectX - handleWidth - 5.0f; // Positioned to the left of the vertical line
	float leftHandleY = verticalRectY + 60; // Align vertically with the vertical rectangle
	
	setColor(0.658f, 0.690f, 0.741f); // Gray color for the handles
	drawRoundedRectangle(leftHandleX, leftHandleY, handleWidth, handleHeight, handleRadius);
	
	// Right handle (curved rectangle) ? on the right of the vertical line
	float rightHandleX = verticalRectX + verticalRectWidth + 5.0f; // Positioned to the right of the vertical line
	float rightHandleY = verticalRectY + 60; // Align vertically with the vertical rectangle
	
	setColor(0.658f, 0.690f, 0.741f); // Gray color for the handles
	drawRoundedRectangle(rightHandleX, rightHandleY, handleWidth, handleHeight, handleRadius);

	// Add a horizontal rectangle at the bottom of the fridge
	float bottomGrayRectX = fridgeX + (fridgeWidth - grayRectWidth) / 2; // Same X as the first horizontal rectangle
	float bottomGrayRectY = fridgeY + fridgeHeight - grayRectHeight - 60; // Position it below the fridge (with a little gap)
	
	// Draw the bottom gray rectangle
	setColor(0.6588f, 0.6902f, 0.7412f); // Gray color
	drawRectangle(bottomGrayRectX, bottomGrayRectY, grayRectWidth, grayRectHeight);

	// Constants for the horizontal handles
	handleWidth = 40.0f;  // Width of each handle
	handleHeight = 10.0f; // Height of each handle
	
	// Top handle
	float TopHandleX = bottomGrayRectX + 55; // Position it 1/4 width of the bottom rectangle
	float TopHandleY = bottomGrayRectY + grayRectHeight - 40;         // Position below the bottom rectangle
	
	setColor(0.6588f, 0.6902f, 0.7412f); // Gray color for the handles
	drawRectangle(TopHandleX, TopHandleY, handleWidth, handleHeight);
	
	// Right handle
	float BottomHandleX = bottomGrayRectX + 55; // Position it 3/4 width of the bottom rectangle
	float BottomHandleY = bottomGrayRectY + grayRectHeight + 10;             // Position below the bottom rectangle
	
	setColor(0.6588f, 0.6902f, 0.7412f); // Gray color for the handles
	drawRectangle(BottomHandleX, BottomHandleY, handleWidth, handleHeight);
	
	// Dimensions and position for the rectangle on the right of the fridge
	float rightSideRectWidth = 60.0f; // Width of the rectangle to the right of the fridge (adjust as needed)
	float rightSideRectHeight = fridgeHeight + 20; // Same height as the fridge
	float rightSideRectX = fridgeX + fridgeWidth + 38.0f; // Position it slightly to the right of the fridge
	float rightSideRectY = fridgeY - 20; // Align it vertically with the fridge
	
	// Set color for the right-side rectangle itself (white, no border)
	setColor(0.89f, 0.89f, 0.89f); // White color for the rectangle itself
	// Draw the right-side rectangle (inside the border)
	drawRectangle(rightSideRectX, rightSideRectY, rightSideRectWidth, rightSideRectHeight);
	
	float newRectWidth = 70.0f;  // Modify this value for the new rectangle's width
	float newRectHeight = 100.0f; // Modify this value for the new rectangle's height
	
	// Position the new rectangle from the bottom to the middle of the right-side rectangle
	float newRectX = rightSideRectX + (rightSideRectWidth - newRectWidth); // Center horizontally within the right-side rect
	float newRectY = rightSideRectY + rightSideRectHeight - newRectHeight; // Position it at the bottom
	
	// Border for the new rectangle (same color as the top rectangle's border)
	borderWidth = 3.0f; // Set the border thickness (same as the top rectangle border)
	
	float borderNewRectWidth = newRectWidth + borderWidth * 1;
	float borderNewRectHeight = newRectHeight + borderWidth * 2;
	float borderNewRectX = newRectX - borderWidth;
	float borderNewRectY = newRectY - borderWidth;
	
	// Set color for the border (same as fridge border)
	setColor(0.70f, 0.55f, 0.38f); // Gray color for the border
	// Draw the border for the new rectangle
	drawRectangle(borderNewRectX, borderNewRectY, borderNewRectWidth, borderNewRectHeight);
	
	// Set color for the new rectangle itself (white)
	setColor(0.870f, 0.741f, 0.521f); // White color for the new rectangle
	// Draw the new rectangle (inside the border)
	drawRectangle(newRectX, newRectY, newRectWidth, newRectHeight);
	
	// **Rounded Rectangle in the middle of the new rectangle**
	// Dimensions for the rounded rectangle
	float horizRectWidth = newRectWidth * 0.5f; // Width is 80% of the parent rectangle
	float horizRectHeight = newRectHeight * 0.1f; // Height is 20% of the parent rectangle
	cornerRadius = horizRectHeight * 0.5f; // Set corner radius to 50% of the rectangle's height for smoother edges
	
	// Position of the rounded rectangle
	float horizRectX = newRectX + (newRectWidth - horizRectWidth) / 1.5; // Center horizontally within the parent rectangle
	float horizRectY = newRectY + (newRectHeight - horizRectHeight) / 4; // Center vertically within the parent rectangle
	
	// Set color for the rounded rectangle itself
	setColor(0.71f, 0.54f, 0.38f); // Lighter color for the rounded rectangle
	
	// Draw the rounded rectangle
	drawRoundedRectangle(horizRectX, horizRectY, horizRectWidth, horizRectHeight, cornerRadius);

	
	// **New Rectangle on top of the first vertical rectangle**
	// Dimensions for the top rectangle (you can adjust width and height as needed)
	float topRectWidth = rightSideRectWidth + 10; // Same width as the first rectangle
	float topRectHeight = 20.0f; // Height of the top rectangle (adjust as needed)
	
	// Position the new rectangle on top of the first vertical rectangle
	float topRectX = rightSideRectX - 10; // Align horizontally with the first rectangle
	float topRectY = rightSideRectY - topRectHeight; // Position it at the top
	
	// Border for the new top rectangle (same as the top rectangle border color)
	borderWidth = 3.0f; // Set the border thickness (same as the other borders)
	
	float borderTopRectWidth = topRectWidth + borderWidth * 1;
	float borderTopRectHeight = topRectHeight + borderWidth * 2;
	float borderTopRectX = topRectX - borderWidth;
	float borderTopRectY = topRectY - borderWidth;
	
	// Set color for the border (same as fridge border)
	setColor(0.70f, 0.55f, 0.38f); // Gray color for the border
	// Draw the border for the top rectangle
	drawRectangle(borderTopRectX, borderTopRectY, borderTopRectWidth, borderTopRectHeight);
	
	// Set color for the top rectangle itself (white)
	setColor(0.870f, 0.741f, 0.521f); // White color for the rectangle
	// Draw the top rectangle (inside the border)
	drawRectangle(topRectX, topRectY, topRectWidth, topRectHeight);
	
	// **New Rectangle in the middle of the first vertical rectangle**
	// Dimensions for the middle rectangle (you can adjust width and height as needed)
	float middleRectWidth = rightSideRectWidth + 10; // Same width as the first rectangle
	float middleRectHeight = 20.0f; // Height of the middle rectangle (adjust as needed)
	
	// Position the new rectangle in the middle of the first vertical rectangle
	float middleRectX = rightSideRectX - 10; // Align horizontally with the first rectangle
	float middleRectY = rightSideRectY + (rightSideRectHeight - middleRectHeight) / 3; // Position it in the middle vertically
	
	// Border for the new middle rectangle (same as the top rectangle border color)
	borderWidth = 3.0f; // Set the border thickness (same as the other borders)
	
	float borderMiddleRectWidth = middleRectWidth + borderWidth * 1;
	float borderMiddleRectHeight = middleRectHeight + borderWidth * 2;
	float borderMiddleRectX = middleRectX - borderWidth;
	float borderMiddleRectY = middleRectY - borderWidth;
	
	// Set color for the border (same as fridge border)
	setColor(0.70f, 0.55f, 0.38f); // Gray color for the border
	// Draw the border for the middle rectangle
	drawRectangle(borderMiddleRectX, borderMiddleRectY, borderMiddleRectWidth, borderMiddleRectHeight);
	
	// Set color for the middle rectangle itself (white)
	setColor(0.870f, 0.741f, 0.521f); // White color for the rectangle
	// Draw the middle rectangle (inside the border)
	drawRectangle(middleRectX, middleRectY, middleRectWidth, middleRectHeight);
	
	
	// **First vertical rectangle (from topRect to middleRect)**
	// Dimensions for the vertical rectangle
	verticalRectWidth = 20.0f; // Width of the vertical rectangle
	verticalRectHeight = middleRectY - topRectY - 30; // Height from topRect to middleRect
	
	// Position of the vertical rectangle
	verticalRectX = topRectX - verticalRectWidth + 20; // Align it to the left of the top rectangle
	verticalRectY = topRectY + 25; // Start from the top rectangle's Y position
	
	// Border for the first vertical rectangle
	borderWidth = 3.0f; // Border thickness
	
	float borderVerticalRectWidth = verticalRectWidth + borderWidth * 2; // Border width (extra border on both sides)
	float borderVerticalRectHeight = verticalRectHeight + borderWidth * 2; // Border height (extra border on top and bottom)
	
	float borderVerticalRectX = verticalRectX - borderWidth; // Position of the border adjusted for border width
	float borderVerticalRectY = verticalRectY - borderWidth; // Position of the border adjusted for border height
	
	// Set color for the border (same as fridge border)
	setColor(0.70f, 0.55f, 0.38f); // Gray color for the border
	// Draw the border for the first vertical rectangle
	drawRectangle(borderVerticalRectX, borderVerticalRectY, borderVerticalRectWidth, borderVerticalRectHeight);
	
	// Set color for the vertical rectangle (white)
	setColor(0.870f, 0.741f, 0.521f); // White color for the rectangle
	// Draw the vertical rectangle (inside the border)
	drawRectangle(verticalRectX, verticalRectY, verticalRectWidth, verticalRectHeight);

	
	// **Second vertical rectangle (from middleRect to newRect)**
	// Dimensions for the second vertical rectangle
	float verticalRect2Width = 20.0f; // Same width as the first vertical rectangle
	float verticalRect2Height = newRectY - middleRectY - 30; // Height from middleRect to newRect
	
	// Position of the second vertical rectangle
	float verticalRect2X = middleRectX - verticalRect2Width + 20; // Align it to the left of the middle rectangle
	float verticalRect2Y = middleRectY + 25; // Start from the middle rectangle's Y position
	
	// Border for the second vertical rectangle
	float borderVerticalRect2Width = verticalRect2Width + borderWidth * 2; // Border width (extra border on both sides)
	float borderVerticalRect2Height = verticalRect2Height + borderWidth * 2; // Border height (extra border on top and bottom)
	
	float borderVerticalRect2X = verticalRect2X - borderWidth; // Position of the border adjusted for border width
	float borderVerticalRect2Y = verticalRect2Y - borderWidth; // Position of the border adjusted for border height
	
	// Set color for the border (same as fridge border)
	setColor(0.70f, 0.55f, 0.38f); // Gray color for the border
	// Draw the border for the second vertical rectangle
	drawRectangle(borderVerticalRect2X, borderVerticalRect2Y, borderVerticalRect2Width, borderVerticalRect2Height);
	
	// Set color for the second vertical rectangle (white)
	setColor(0.870f, 0.741f, 0.521f); // White color for the rectangle
	// Draw the second vertical rectangle (inside the border)
	drawRectangle(verticalRect2X, verticalRect2Y, verticalRect2Width, verticalRect2Height);


}

void drawStudyRoomScene(){
	const int WIDTH = 800;
	const int HEIGHT = 600;
	const int SIDEBAR_WIDTH = 150;
	const float CORNER_RADIUS = 30.0f;
	const float CIRCLE_RADIUS = 35.0f;
	
	// Constants for layout
    float contentWidth = WIDTH - SIDEBAR_WIDTH - 100;
    float startX = SIDEBAR_WIDTH + 60;
    float startY = 65;
    float longRectHeight = HEIGHT - 60 - startY;

    // Main content area
    setColor(1.0f, 1.0f, 1.0f); // White
    drawRoundedRectangle(startX, startY, 2 * ((contentWidth - 30) / 2) + 5, longRectHeight, CORNER_RADIUS);
	
	// Main content area text
	float backTextX = startX + 30;
	float backTextY = startY + 35;  // Keep this the same for "Back" text
	float arrowY = backTextY - 6;  // Move the arrow up by 10 units
	float cctvTextX = startX + (contentWidth / 2) - 50;
	float cctvTextY = startY + 45;	
	
	// Draw back arrow using lines
	setColor(0.5f, 0.5f, 0.5f); // Gray color for arrow and "Back"
	glLineWidth(2.0f);
	glBegin(GL_LINES);
	    // First line of arrow (top)
	    glVertex2f(backTextX, arrowY - 3);
	    glVertex2f(backTextX + 8, arrowY - 7);
	    // Second line of arrow (bottom)
	    glVertex2f(backTextX, arrowY - 3);
	    glVertex2f(backTextX + 8, arrowY + 1);
	glEnd();
	
	// Draw "Back" text
	drawText(backTextX + 15, backTextY - 5, "Back", true);
	
	// Define color (black)
	float color[3] = {0.0f, 0.0f, 0.0f}; // RGB black
	// Define scale for the text (adjust as needed)
	float scale = 0.21f;  // Adjust scale based on the desired size
	
	// Call the drawText function to replace the original text drawing code
	drawText1(cctvTextX, cctvTextY, "CCTV", scale, color);
	
	// Button dimensions and spacing
	float buttonWidth = 115.0f;
	float buttonHeight = 43.0f;
	float buttonSpacing = 10.0f;
	float buttonsStartX = startX + 15;
	float buttonsStartY = startY + 75;
	
	// Draw the four buttons
	const char* buttonLabels[] = {"Living Room", "Bedroom", "Kitchen", "Study Room"};
	for (int i = 0; i < 4; i++) {
	    float currentX = buttonsStartX + i * (buttonWidth + buttonSpacing);
	    
	    setColor(0.851f, 0.851f, 0.851f);
        
        // Calculate button dimensions based on animation state
        float finalWidth = buttonWidth;
        float finalHeight = buttonHeight;
        float finalX = currentX;
        float finalY = buttonsStartY;
        
        // Apply animation if this button is currently pressed
        if (pressedButton == i) {
            // Scale down to 90%
            finalWidth *= 0.9f;
            finalHeight *= 0.9f;
            // Adjust position to keep button centered
            finalX += (buttonWidth - finalWidth) / 2;
            finalY += (buttonHeight - finalHeight) / 2;
        }
        
        if (i == 3) {
            setColor(0.58f, 0.725f, 1.0f); // #94b9ff
        }
        
        // Draw the button
        drawRoundedRectangle(finalX, finalY, finalWidth, finalHeight, 20.0f);
	    
	    // Button text
	    setColor(0.0f, 0.0f, 0.0f); // Black text
	    float textX = finalX + finalWidth/2 - strlen(buttonLabels[i])*3.5f;
        float textY = finalY + finalHeight/2 + 3;
	    
	    if (buttonLabels[i] == "Kitchen") {
	        // Draw "itchen" normally
	        drawText(textX + 7.0f, textY, "itchen", true);
	        // Draw "K" with extra boldness
	        drawText(textX, textY, "K", true);
	        drawText(textX + 0.5f, textY, "K", true);
	        drawText(textX, textY + 0.5f, "K", true);
	    } else {
	        // Draw other buttons normally
	        drawText(textX, textY, buttonLabels[i], true);
	    }
	}
	
    // CCTV footage section
    float smallerWidth = contentWidth - 55;
    float smallerHeight = longRectHeight - 155;
    float smallerStartX = startX + 15;
    float smallerStartY = startY + 135;
    setColor(0.180f, 0.600f, 0.765f); 
    drawRoundedRectangle(smallerStartX, smallerStartY, smallerWidth, smallerHeight, CORNER_RADIUS);

	// Add a rectangle as a table in the middle of the CCTV footage section
	// Table dimensions (adjust based on needs)
	float tableWidth = smallerWidth - 100; // Reduced width to fit within CCTV footage
	float tableHeight = 20; // Reduced height to fit within CCTV footage
	
	// Position to center the table inside the CCTV footage section
	float tableStartX = smallerStartX + (smallerWidth - tableWidth) / 2;
	float tableStartY = smallerStartY + (smallerHeight - tableHeight) / 1.7;
	
	
	// Draw the table rectangle (middle of CCTV footage)
	setColor(0.212, 0.129, 0.106); // Blue for the table
	drawRectangle(tableStartX, tableStartY, tableWidth, tableHeight);
	
	// Add two table legs (using small rectangles) - positioned under the table
	float legWidth = 20.0f; // Width of each table leg
	float legHeight = 123.0f; // Height of each table leg
	
	// Positions for the two table legs (front corners of the table)
	float leg1X = tableStartX + 10; // Left leg, offset by 5 from left
	float leg1Y = tableStartY + tableHeight; // Directly below the table
	
	float leg2X = tableStartX + tableWidth - legWidth - 10; // Right leg, offset by 5 from right
	float leg2Y = tableStartY + tableHeight; // Directly below the table
	
	// Draw the two table legs
	setColor(0.212, 0.129, 0.106); // Black for the table legs
	drawRectangle(leg1X, leg1Y, legWidth, legHeight);
	drawRectangle(leg2X, leg2Y, legWidth, legHeight);
	
	// Add a laptop on top middle of the table
	// Laptop body dimensions
	float laptopWidth = tableWidth - 250; // Slightly narrower than the table
	float laptopHeight = 5; // Height of the laptop body
	
	// Position the laptop at the center of the table
	float laptopStartX = tableStartX + (tableWidth - laptopWidth) / 1.2;
	float laptopStartY = tableStartY - laptopHeight; // Positioned just above the table
	
	// Draw the laptop body (the rectangle)
	setColor(0.5f, 0.5f, 0.5f); // Black for the laptop body
	drawRectangle(laptopStartX, laptopStartY, laptopWidth, laptopHeight);
	
	// Add the laptop screen (a vertical rectangle with the same width as the laptop body)
	float screenHeight = 60.0f; // Height of the vertical screen (taller than the laptop body)
	float screenWidth = laptopWidth - 30; // Same width as the laptop body
	
	// Position the vertical screen at the top middle of the laptop body
	float screenStartX = laptopStartX + 18; // Same x-coordinate as the laptop body
	float screenStartY = laptopStartY - screenHeight - 5; // Positioned above the laptop body
	
	// Draw the black border first (slightly larger than the screen)
	float borderThickness = 5.0f; // Thickness of the border
	setColor(0.0f, 0.0f, 0.0f); // Black for the border
	drawRectangle(screenStartX - borderThickness, screenStartY - borderThickness, 
	              screenWidth + 2 * borderThickness, screenHeight + 2 * borderThickness);
	
	
	// Now, draw the screen itself with the gray color
	setColor(0.247f, 0.255f, 0.271f); // Gray for the screen
	drawRectangle(screenStartX, screenStartY, screenWidth, screenHeight);

	// Add a coffee cup beside the laptop on the table
	// Coffee cup dimensions
	float cupWidth = 25.0f; // Width of the coffee cup
	float cupHeight = 50.0f; // Height of the coffee cup
	
	// Position the coffee cup to the left of the laptop body
	float cupStartX = laptopStartX - cupWidth - 25.0f; // Offset by 30 units from the laptop
	float cupStartY = laptopStartY - cupHeight + 5; // Positioned on the table, standing vertically
	
	// Draw the coffee cup
	setColor(0.83f, 0.82f, 0.82f); // Light brown for the coffee cup
	drawRectangle(cupStartX, cupStartY, cupWidth, cupHeight);

	// Add a rectangle in the middle of the coffee cup as a design
	float detailWidth = cupWidth; // Slightly narrower than the cup
	float detailHeight = 20.0f; // Smaller height for the middle rectangle
	
	// Position the rectangle in the middle of the coffee cup
	float detailStartX = cupStartX + (cupWidth - detailWidth) / 2; // Center horizontally within the cup
	float detailStartY = cupStartY + (cupHeight - detailHeight) / 2; // Center vertically within the cup
	
	// Draw the middle rectangle
	setColor(0.914f, 0.788f, 0.102f); // Darker gray for the detail
	drawRectangle(detailStartX, detailStartY, detailWidth, detailHeight);

	// Add a rounded rectangle on top of the coffee cup (as a lid or opening)
	// Rounded rectangle dimensions
	float lidWidth = cupWidth + 10.0f; // Slightly wider than the cup
	float lidHeight = 5.0f; // Short height to represent the lid
	
	// Position the rounded rectangle at the top of the coffee cup
	float lidStartX = cupStartX - 5.0f; // Center it horizontally over the cup
	float lidStartY = cupStartY - lidHeight; // Positioned directly above the cup
	
	// Draw the rounded rectangle for the lid
	setColor(0.914f, 0.788f, 0.102f); // Darker brown for the lid
	drawRoundedRectangle(lidStartX, lidStartY, lidWidth, lidHeight, 1.0f); // 5.0f is the corner radius

	// Small square dimensions
	float squareSize = 5.0f; // Width and height of the square
	
	// Position the square at the center of the rounded rectangle (lid)
	float squareStartX = lidStartX + (lidWidth - squareSize) / 1.3f;
	float squareStartY = lidStartY - squareSize;
	
	// Draw the small square
	setColor(0.914f, 0.788f, 0.102f); // Same color as the lid
	drawRectangle(squareStartX, squareStartY, squareSize, squareSize);


	// Add a book beside the laptop on the table
	// Book dimensions
	float bookWidth = 70.0f; // Width of the book
	float bookHeight = 10.0f; // Height of the book
	
	// Position the book to the left of the laptop body
	float bookStartX = laptopStartX - bookWidth - 80.0f; // Offset by 10 units from the laptop
	float bookStartY = laptopStartY - bookHeight + 5.0f; // Positioned on the table
	
	// Draw the book
	setColor(0.396f, 0.153f, 0.471f);  // Brownish color for the book
	drawRectangle(bookStartX, bookStartY, bookWidth, bookHeight);

	// Add a second book on top of the first book
	// Second book dimensions (same as the first book)
	float secondBookWidth = 70.0f; // Width of the second book (same as the first)
	float secondBookHeight = 10.0f; // Height of the second book (same as the first)
	
	// Position the second book directly on top of the first book
	float secondBookStartX = bookStartX + 10; // Same x-coordinate as the first book
	float secondBookStartY = bookStartY - secondBookHeight; // Positioned just above the first book with a small gap
	
	// Draw the second book
	setColor(0.969f, 0.588f, 0.514f); // Darker brown color for the second book
	drawRectangle(secondBookStartX, secondBookStartY, secondBookWidth, secondBookHeight);


	
	// Lamp shade dimensions
	float lampShadeWidth = 30.0f; // Width of the lamp shade
	float lampShadeHeight = 10.0f; // Height of the lamp shade
	
	// Position the lamp shade beside the books on the left side
	float lampShadeStartX = bookStartX - lampShadeWidth - 20.0f; // Positioned left of the books
	float lampShadeStartY = bookStartY - lampShadeHeight + 10.0f; // Positioned just above the books
	
	// Draw the lamp shade (a small rectangle or ellipse)
	setColor(0.976f, 0.659f, 0.169f); // Light yellow color for the lamp shade
	drawRectangle(lampShadeStartX, lampShadeStartY, lampShadeWidth, lampShadeHeight);

	// Lamp stand dimensions (centered inside the shade)
	float standWidth = 5.0f;  // Width of the stand
	float standHeight = 90.0f; // Height of the stand (how far it goes down)
	
	float standStartX = lampShadeStartX + (lampShadeWidth / 2) - (standWidth / 2); // Centered horizontally
	float standStartY = lampShadeStartY - standHeight; // Positioned directly below the lamp shade
	
	// Draw the vertical stand (a rectangle in the middle of the lamp shade)
	setColor(0.914f, 0.898f, 0.902f); // Dark color for the stand (black or dark gray)
	drawRectangle(standStartX, standStartY, standWidth, standHeight);

	// Draw the circle (representing the top of the lamp stand)
	float circleRadius = 5.0f; // Radius of the circle
	float circleCenterX = lampShadeStartX + (lampShadeWidth / 2); // Center horizontally over the lamp stand
	float circleCenterY = lampShadeStartY - standHeight; // Center vertically at the top of the stand
	
	// Draw the filled circle (lamp top)
	setColor(0.914f, 0.898f, 0.902f); // Same color as the lamp stand (dark color)
	drawFilledCircle(circleCenterX, circleCenterY, circleRadius, 50); // 50 segments for a smooth circle
	
	// Horizontal rectangle (second lamp stand) to the right of the circle
	float rectWidth = 60.0f;  // Width of the horizontal rectangle
	float rectHeight = 5.0f;  // Height of the rectangle (shorter than the vertical stand)
	
	// Position the horizontal rectangle to the right of the circle
	float rectStartX = circleCenterX;  // Positioned just right of the circle
	float rectStartY = circleCenterY - (rectHeight / 2);  // Center it vertically with the circle
	
	// Draw the horizontal rectangle (second stand)
	setColor(0.914f, 0.898f, 0.902f); // Same color as the lamp stand
	drawRectangle(rectStartX, rectStartY, rectWidth, rectHeight); // Draw the horizontal stand
	
	// New rectangle to be added after the horizontal rectangle
	float newRectWidth = 25.0f;  // Same width as the previous rectangle or different if desired
	float newRectHeight = 30.0f;  // New height (you can adjust this value)
	
	// Position the new rectangle after the horizontal one (offset vertically)
	float newRectStartX = rectStartX + 60;  // Keep the same horizontal position
	float newRectStartY = rectStartY - rectHeight - 5.0f;  // Shift it down by the height of the previous rect plus a gap
	
	// Set color for the new rectangle (you can use a different color if needed)
	setColor(0.914f, 0.898f, 0.902f); // Light gray or another color
	
	// Draw the new rectangle after the horizontal rectangle
	drawRectangle(newRectStartX, newRectStartY, newRectWidth, newRectHeight);


	// Lamp head dimensions
    float headWidth = 20.0f;  // Width of the lamp head
    float headHeight = 15.0f; // Height of the lamp head

    // Position the lamp head at the end of the horizontal rectangle
    float headStartX = rectStartX - (headWidth / 2) + 73;  // Centered at the end of horizontal stand
    float headStartY = rectStartY - headHeight + (rectHeight / 2) + 18;  // Aligned with the top of horizontal stand

    // Draw the lamp head (a rectangle)
    setColor(1.0f, 0.7f, 0.0f); // Warm yellow color for the lamp head
    drawRectangle(headStartX, headStartY, headWidth, headHeight);

    // Draw a small light bulb inside the lamp head
    float bulbRadius = 3.0f;
    float bulbCenterX = headStartX + (headWidth / 2);
    float bulbCenterY = headStartY + (headHeight / 2);

    setColor(1.0f, 1.0f, 0.8f); // Bright yellow-white for the bulb
    drawFilledCircle(bulbCenterX, bulbCenterY, bulbRadius, 20); // 20 segments for the circle

    // Add a simple light effect
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float lightRadius = 30.0f;
    float lightCenterX = bulbCenterX;
    float lightCenterY = bulbCenterY;

    glBegin(GL_TRIANGLE_FAN);
    glColor4f(1.0f, 1.0f, 0.5f, 0.5f); // Yellow with 50% opacity
    glVertex2f(lightCenterX, lightCenterY);
    glColor4f(1.0f, 1.0f, 0.5f, 0.0f); // Fully transparent at the edges
    for (int i = 0; i <= 32; i++) {
        float angle = 2.0f * M_PI * i / 32;
        glVertex2f(lightCenterX + cos(angle) * lightRadius, lightCenterY + sin(angle) * lightRadius);
    }
    glEnd();

    glDisable(GL_BLEND);

    glFlush();
}

void motion(int x, int y) {
    // Map screen coordinates to normalized OpenGL coordinates (-1 to 1)
    float mouseX = (float)x / 400.0f - 1.0f;
    float mouseY = 1.0f - (float)y / 300.0f; // Map the Y-axis too

    if (currentScene == '2') {
        // Slider position and width
        float sliderStartX = -0.35f;  // X position of the sliders (adjust this if needed)
        float sliderWidth = 0.2f;     // Width of the sliders (normalized)

        // Update Living Room slider
        if (isDraggingLivingRoom) {
            // Calculate the slider's value based on mouse position
            sliderLivingRoom = (mouseX - sliderStartX) / sliderWidth;
            // Clamp the slider value between 0 and 1
            if (sliderLivingRoom < 0.0f) sliderLivingRoom = 0.0f;
            if (sliderLivingRoom > 1.0f) sliderLivingRoom = 1.0f;
        }

        // Update Bedroom slider (offset by 0.5 on the X axis)
        else if (isDraggingBedroom) {
			sliderBedroom = (mouseX - sliderStartX - 1.0f) / sliderWidth; // Offset for Bedroom
            if (sliderBedroom < 0.0f) sliderBedroom = 0.0f;
            if (sliderBedroom > 1.0f) sliderBedroom = 1.0f;
        }

        // Update Kitchen slider
        else if (isDraggingKitchen) {
            sliderKitchen = (mouseX - sliderStartX) / sliderWidth;
            if (sliderKitchen < 0.0f) sliderKitchen = 0.0f;
            if (sliderKitchen > 1.0f) sliderKitchen = 1.0f;
        }

        // Update Study Room slider (offset by 0.5 on the X axis)
        else if (isDraggingStudyRoom) {
            sliderStudyRoom = (mouseX - (sliderStartX + 0.5f)) / sliderWidth; // Offset for Study Room
            if (sliderStudyRoom < 0.0f) sliderStudyRoom = 0.0f;
            if (sliderStudyRoom > 1.0f) sliderStudyRoom = 1.0f;
        }

        // Redraw the scene with the updated slider values
        glutPostRedisplay();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Draw the main content area
	setColor(200.0f / 255.0f, 200.0f / 255.0f, 200.0f / 255.0f); // Light grey
	drawRoundedRectangle(50, 50, WIDTH - 100, HEIGHT - 100, CORNER_RADIUS);
	
	// Draw gradient sidebar
	drawGradientRoundedRectangle(50, 50, SIDEBAR_WIDTH, HEIGHT - 100, CORNER_RADIUS,
	                             0.58f, 0.73f, 1.0f,  // #94b9ff
	                             0.80f, 1.0f, 0.85f); // #cdffd8
	
	setColor(1.0f, 1.0f, 1.0f); // White
	drawFilledCircle(50 + SIDEBAR_WIDTH / 2, 120, CIRCLE_RADIUS, 40);
	
	// Draw logo
	drawLogo(50 + SIDEBAR_WIDTH / 2, 120, CIRCLE_RADIUS * 1.5);
	
	// Draw menu items
	setColor(1.0f, 1.0f, 1.0f); // White
	float menuItemSize = 20.0f;
	float menuItemSpacing = 60.0f;
	float menuStartY = 225.0f;
	drawMenuItem(70, menuStartY, menuItemSize, "Home", drawHomeIcon);
	drawMenuItem(70, menuStartY + menuItemSpacing, menuItemSize, "Devices", drawDeviceIcon);
	drawMenuItem(70, menuStartY + 2 * menuItemSpacing, menuItemSize, "Notifications", drawBellIcon);
	drawMenuItem(70, menuStartY + 3 * menuItemSpacing, menuItemSize, "Settings", drawSettingsIcon);

        switch (currentScene) {
        case '1':
            drawScene1();
            break;
        case '2':
            drawScene2();
            break;
        case '3':
            drawScene3();
            break;
        case '4':
            printf("Drawing Living Room Scene\n"); // Debug print
            drawLivingRoomScene();
            break;
        case '5':
            printf("Drawing Bedroom Scene\n"); // Debug print
            drawBedroomScene();
            break;
        case '6':
            printf("Drawing Kitchen Scene\n"); // Debug print
            drawKitchenScene();
            break;
        case '7':
            printf("Drawing Study Room Scene\n"); // Debug print
            drawStudyRoomScene();
            break;
        default:
            printf("Unknown scene: %c\n", currentScene); // Debug print
            break;
    }
    glutSwapBuffers();
}


void mouse(int button, int state, int x, int y) {
	float startX = SIDEBAR_WIDTH + 60;
    float startY = 65;
    float buttonWidth = 115.0f;
    float buttonHeight = 43.0f;
    float buttonSpacing = 10.0f;
    float buttonsStartX = startX + 15;
    float buttonsStartY = startY + 75;
    
    if (state == GLUT_DOWN) {
        // Map screen coordinates to normalized OpenGL coordinates (-1 to 1)
        float mouseX = (float)x / 400.0f - 1.0f;
        float mouseY = 1.0f - (float)y / 300.0f;

        // Debug print for mouse coordinates
        printf("Mouse clicked at (%.2f, %.2f) in Scene %c\n", mouseX, mouseY, currentScene);

        // Handle Scene 1 interactions
        // Handle Scene 1 interactions
        if (currentScene == '1') {
            // Check if 'Lights' button is clicked
            if (mouseX > -0.47f && mouseX < -0.08f && mouseY > 0.31f && mouseY < 0.78f) {
                printf("Lights button clicked!\n");
                currentScene = '2'; // Directly change the scene without transition
                glutPostRedisplay(); // Redraw immediately
            }
            // Check if 'CCTV' button is clicked
            if (mouseX > -0.03f && mouseX < 0.37f && mouseY > 0.31f && mouseY < 0.78f) {
                printf("CCTV button clicked!\n");
                currentScene = '3'; // Directly change the scene without transition
                glutPostRedisplay(); // Redraw immediately
            }
        }

        // Handle Scene 2 interactions
        else if (currentScene == '2') {
            // Back button
            if (mouseX >= -0.41f && mouseX <= -0.35f && mouseY >= 0.74f && mouseY <= 0.76f) {
                printf("Back Button Clicked!\n");
                currentScene = '1'; // Directly change the scene without transition
                glutPostRedisplay(); // Redraw immediately
            }
        		
			// Check each toggle button
            if (mouseX >= -0.01f && mouseX <= 0.14f && mouseY >= 0.52f && mouseY <= 0.61f) {
				toggleLivingRoom = !toggleLivingRoom;
                printf("Living Room toggle state: %s\n", toggleLivingRoom ? "ON" : "OFF");
			} 
			else if (mouseX >= 0.61f && mouseX <= 0.76f && mouseY >= 0.52f && mouseY <= 0.61f) {
                toggleBedroom = !toggleBedroom;
                printf("Bedroom toggle state: %s\n", toggleBedroom ? "ON" : "OFF");
            } 
			else if (mouseX >= -0.01f && mouseX <= 0.14f && mouseY >= -0.20f && mouseY <= -0.10f) {
                toggleKitchen = !toggleKitchen;
                printf("Kitchen toggle state: %s\n", toggleKitchen ? "ON" : "OFF");
            } 
			else if (mouseX >= 0.61f && mouseX <= 0.76f && mouseY >= -0.20f && mouseY <= -0.10f) {
                toggleStudyRoom = !toggleStudyRoom;
                printf("Study Room toggle state: %s\n", toggleStudyRoom ? "ON" : "OFF");
            }
            
            isDraggingLivingRoom = false;
            isDraggingBedroom = false;
            isDraggingKitchen = false;
            isDraggingStudyRoom = false;
            
            if(mouseX > -0.39f && mouseX < -0.09f && mouseY > 0.28f && mouseY < 0.36f) {
                isDraggingLivingRoom = true;
                isSliding = true;
       			transitionProgress = 0.0f; // Reset progress to start from the left
        		glutTimerFunc(16, updateTransition, 0); // Start the transition
            }
            else if (mouseX > 0.25f && mouseX < 0.55f && mouseY > 0.28f && mouseY < 0.36f) {
                isDraggingBedroom = true;
                isSliding = true;
       			transitionProgress = 0.0f; // Reset progress to start from the left
        		glutTimerFunc(16, updateTransition, 0); // Start the transition
            }
            else if (mouseX > -0.39f && mouseX < -0.09f && mouseY > -0.44f && mouseY < -0.35f) {
                isDraggingKitchen = true;
                isSliding = true;
       			transitionProgress = 0.0f; // Reset progress to start from the left
        		glutTimerFunc(16, updateTransition, 0); // Start the transition
            }
            else if (mouseX > 0.24f && mouseX < 0.54f && mouseY > -0.44f && mouseY < -0.35f) {
                isDraggingStudyRoom = true;
                isSliding = true;
       			transitionProgress = 0.0f; // Reset progress to start from the left
        		glutTimerFunc(16, updateTransition, 0); // Start the transition
            }
            else if (state == GLUT_UP) {
        		// Stop dragging
        		isDraggingLivingRoom = false;
        		isDraggingBedroom = false;
        		isDraggingKitchen = false;
        		isDraggingStudyRoom = false;
    		}
    		
    		if (mouseX > -0.35f && mouseX < -0.25f && mouseY > 0.02f && mouseY < 0.15f) {
                selectedLivingRoomColor = 0; // White color selected
                printf("Living Room : White color selected\n");
            } 
            // Check if click is on the second circle (Yellow)
            else if (mouseX > -0.17f && mouseX < -0.08f && mouseY > 0.02f && mouseY < 0.15f) {
                selectedLivingRoomColor = 1; // Yellow color selected
                printf("Living Room : Yellow color selected\n");
            } 
            // Check if click is on the third circle (Blue)
            else if (mouseX > -0.00f && mouseX < 0.09f && mouseY > 0.02f && mouseY < 0.15f) {
                selectedLivingRoomColor = 2; // Blue color selected
                printf("Living Room : Blue color selected\n");
            }

            if (mouseX > 0.27f && mouseX < 0.37f && mouseY > 0.02f && mouseY < 0.15f) {
                selectedBedroomColor = 0; // White color selected
                printf("Bedroom : White color selected\n");
            } 
            // Check if click is on the second circle (Yellow)
            else if (mouseX > 0.45f && mouseX < 0.55f && mouseY > 0.02f && mouseY < 0.15f) {
                selectedBedroomColor = 1; // Yellow color selected
                printf("Bedroom : Yellow color selected\n");
            } 
            // Check if click is on the third circle (Blue)
            else if (mouseX > 0.62f && mouseX < 0.71f && mouseY > 0.02f && mouseY < 0.15f) {
                selectedBedroomColor = 2; // Blue color selected
                printf("Bedroom : Blue color selected\n");
            }
            
            if (mouseX > -0.35f && mouseX < -0.25f && mouseY > -0.69f && mouseY < -0.57f) {
                selectedKitchenColor = 0; // White color selected
                printf("Kitchen : White color selected\n");
            } 
            // Check if click is on the second circle (Yellow)
            else if (mouseX > -0.17f && mouseX < -0.08f && mouseY > -0.69f && mouseY < -0.57f) {
                selectedKitchenColor = 1; // Yellow color selected
                printf("Kitchen : Yellow color selected\n");
            } 
            // Check if click is on the third circle (Blue)
            else if (mouseX > -0.00f && mouseX < 0.09f && mouseY > -0.69f && mouseY < -0.57f) {
                selectedKitchenColor = 2; // Blue color selected
                printf("Kitchen : Blue color selected\n");
            }
            
            if (mouseX > 0.27f && mouseX < 0.37f && mouseY > -0.69f && mouseY < -0.57f) {
                selectedStudyRoomColor = 0; // White color selected
                printf("Study Room : White color selected\n");
            } 
            // Check if click is on the second circle (Yellow)
            else if (mouseX > 0.45f && mouseX < 0.55f && mouseY > -0.69f && mouseY < -0.57f) {
                selectedStudyRoomColor = 1; // Yellow color selected
                printf("Study Room : Yellow color selected\n");
            } 
            // Check if click is on the third circle (Blue)
            else if (mouseX > 0.62f && mouseX < 0.71f && mouseY > -0.69f && mouseY < -0.57f) {
                selectedStudyRoomColor = 2; // Blue color selected
                printf("Study Room : Blue color selected\n");
            }
            

        }
        if (state == GLUT_UP) {
	        // Reset pressed button and restore original dimensions
	        pressedButton = -1;
	        glutPostRedisplay(); 
    	}
    	
        else if (currentScene == '3') {
            // Back button
            if (mouseX >= -0.40f && mouseX <= -0.29f && mouseY >= 0.69f && mouseY <= 0.72f) {
                printf("Back Button Clicked!\n");
                currentScene = '1'; // Directly change the scene without transition
                pressedButton = -1;
                glutPostRedisplay(); // Redraw immediately
            }
            if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
            for (int i = 0; i < 4; i++) {
                float currentX = buttonsStartX + i * (buttonWidth + buttonSpacing);
                if (isClickInsideButton(x, y, currentX, buttonsStartY, buttonWidth, buttonHeight)) {
                    pressedButton = i;
                    switch(i) {
                        case 0: currentScene = '4'; break;
                        case 1: currentScene = '5'; break;
                        case 2: currentScene = '6'; break;
                        case 3: currentScene = '7'; break;
                    }
                    printf("Switching to scene %c\n", currentScene);
                    glutPostRedisplay();
                    break;
                }
            }
        }
    // Handle CCTV scene interactions (Scenes 4, 5, 6, 7)
        }else if (currentScene >= '3' && currentScene <= '7') {
        	if (button == GLUT_LEFT_BUTTON) {
            	if (state == GLUT_DOWN) {
			        // Back button for all CCTV scenes
			        if (mouseX >= -0.40f && mouseX <= -0.29f && mouseY >= 0.69f && mouseY <= 0.72f) {
			            printf("Back to CCTV menu\n");
			            currentScene = '1';
			            pressedButton = -1;
			            glutPostRedisplay();
        }
    }
}
            
            // Check CCTV scene buttons
           for (int i = 0; i < 4; i++) {
            float currentX = buttonsStartX + i * (buttonWidth + buttonSpacing);
            if (isClickInsideButton(x, y, currentX, buttonsStartY, buttonWidth, buttonHeight)) {
                pressedButton = i;
                switch(i) {
                    case 0: currentScene = '4'; break;
                    case 1: currentScene = '5'; break;
                    case 2: currentScene = '6'; break;
                    case 3: currentScene = '7'; break;
                }
                printf("Switching to scene %c\n", currentScene);
                glutPostRedisplay();
                break;
            }
        }
    }
	
    else if (state == GLUT_UP) {
        pressedButton = -1;
        glutPostRedisplay();
    }
}
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0); // White background
    gluOrtho2D(0, WIDTH, HEIGHT, 0);
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Smart Home System");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

	glutMainLoop();
    return 0;
}


