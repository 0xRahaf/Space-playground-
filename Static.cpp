#include <graphics.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <conio.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
//our method to draw filled ellipse, we use this for our planets and moon
void fEllipse(int c, int x, int y, int rx, int ry) {
    setcolor(c); // sets the color for the outline of the ellipse
    setfillstyle(SOLID_FILL, c); // prepares the internal filling with the same color
    fillellipse(x, y, rx, ry); // graphics.h method to execute the drawing on the screen
}
//this is our polygon method, we need it to draw irregular shapes like continents
void fPoly(int c, int n, int* p) {
    setcolor(c); // sets the color for the lines of the polygon
    setfillstyle(SOLID_FILL, c); // we want a solid color fill for the shape
    fillpoly(n, p); // method in graphics.h that connects all points in the array
}
//we group star variables here like positions and brightness to manage 400 stars easily
struct Star { double x, y, driftSpeed; int baseBrightness; double twinklePhase; };
//drawSkyGlow draws the yellow/white aura around the sun to make it look bright
void drawSkyGlow(int sunX, int sunY, double darkness) {
    //this loop draws circles from radius 400 down to 50 to create the glow layers
    for(int r = 400; r > 50; r -= 50) {
        //we calculate the brightness level based on how far the circle is from sun center
        int c = (int)(40 * ((400.0 - r) / 350.0) * (1.0 - darkness));
        //if color value is positive we draw the ellipse with a slight blue tint (c+10)
        if (c > 0) fEllipse(COLOR(c, c, c + 10), sunX, sunY, r, r);
    }
}
//drawing the background stars for our space scene
void drawStars(Star* s, int count, int frame, double darkness, int screenW) {
    // loop through all 400 stars one by one
    for (int i = 0; i < count; i++) {
        // we use sin math to make the brightness change up and down based on frames
        int t = s[i].baseBrightness + (int)(40 * sin(s[i].twinklePhase + frame * 0.05));
        // t must be between 20 and 255 to avoid illegal color values
        t = t > 255 ? 255 : (t < 20 ? 20 : t);
        // we adjust the brightness if an eclipse is happening (darkness variable)
        int b = t + (int)((255 - t) * darkness);
        // putpixel is the simplest way to draw a single star point on coordinates x and y
        putpixel((int)s[i].x, (int)s[i].y, COLOR(b, b, b));
    }
}
//drawing the main sun and its 12 light rays
void drawSun(int sunX, int sunY, int radius) {
    setcolor(YELLOW); // set the drawing color to yellow for the sun
    circle(sunX, sunY, radius); // draws the outline circle of the sun
    setfillstyle(SOLID_FILL, YELLOW); // we prepare a solid yellow color fill
    floodfill(sunX, sunY, YELLOW); // fills the empty space inside the sun circle
    int sunRay = 12; // we define that we want 12 rays around the sun
    int maxiumRayLength = 30; // the rays will stretch 30 pixels outside the sun
    double angleOfSun = 0.03; // this is the thickness of the ray triangle base
    for (int i = 0; i < sunRay; i++) {
        //calculate the angle in radians for each of the 12 rays
        double angle = i * (2 * M_PI / sunRay);
        for (int j = 0; j < 3; j++) {
            // we draw 3 layers for each ray to make it look sharp and glowing
            double factor = 1.0 - j * 0.3; // each layer is slightly shorter
            int rayLength = maxiumRayLength * factor;
            // x1 and y1 are the points on the sun circle surface
            int x1 = sunX + radius * cos(angle);
            int y1 = sunY + radius * sin(angle);
            // x2, y2, x3, y3 are the two outer points of the ray triangle
            int x2 = sunX + (radius + rayLength) * cos(angle + angleOfSun * factor);
            int y2 = sunY + (radius + rayLength) * sin(angle + angleOfSun * factor);
            int x3 = sunX + (radius + rayLength) * cos(angle - angleOfSun * factor);
            int y3 = sunY + (radius + rayLength) * sin(angle - angleOfSun * factor);
            int poly[6] = {x1, y1, x2, y2, x3, y3}; // we put all 3 points in an array
            setfillstyle(SOLID_FILL, YELLOW); // ensure fill is still yellow
            fillpoly(3, poly); // draw the triangle ray on the screen
        }
    }
}
//draws the moon with a shadow effect and craters for more detail
void drawMoon(int moonX, int moonY, int moonRad ) {
    setcolor(COLOR(60, 60, 60)); // we set color to dark gray for the moon shadow
    setfillstyle(SOLID_FILL, COLOR(60, 60, 60)); // preparing solid filling for the shadow
    fillellipse(moonX + 4, moonY + 4, moonRad, moonRad); // shifted circle to act as a back shadow
    setcolor(LIGHTGRAY); // color for the main moon surface body
    setfillstyle(SOLID_FILL, LIGHTGRAY); // preparing solid light gray fill
    fillellipse(moonX, moonY, moonRad, moonRad); // drawing the main moon circle
    setcolor(DARKGRAY); // setting dark gray for drawing moon craters
    circle(moonX - moonRad/3, moonY - moonRad/4, moonRad/5); // drawing first small crater
    circle(moonX + moonRad/4, moonY + moonRad/3, moonRad/6); // drawing second small crater
}
//drawing earth with blue ocean and multiple green continents
void drawEarth(int eX, int eY, int radius) {
    setcolor(BLUE); // earth is mostly water so base color is blue
    setfillstyle(SOLID_FILL, BLUE); // prepare blue fill
    fillellipse(eX, eY, radius, radius); // draw the blue earth globe
    setcolor(GREEN); // green color for the land and continents
    setfillstyle(SOLID_FILL, GREEN); // prepare green fill
 //here we draw each continent shape using a list of coordinates
    int africa [] = { eX - 15, eY - 40, eX + 10, eY - 50, eX + 35, eY - 35, eX + 45, eY - 15, eX + 40, eY + 10, eX + 25, eY + 25, eX + 5, eY + 20, eX - 10, eY + 5, eX - 20, eY - 10, eX - 15, eY - 40 };
    fillpoly(10, africa ); // draw africa shape using points
    int north_america[] = { eX - 50, eY - 30, eX - 35, eY - 45, eX - 15, eY - 40, eX - 10, eY - 25, eX - 20, eY - 10, eX - 40, eY - 15, eX - 50, eY - 30 };
    fillpoly(7, north_america); // draw north america shape using points
    int south_america[] = { eX - 35, eY + 5, eX - 20, eY + 0, eX - 10, eY + 15, eX - 15, eY + 30, eX - 30, eY + 35, eX - 40, eY + 20, eX - 35, eY + 5 };
    fillpoly(7, south_america); // draw south america shape using points
    int asia[] = { eX + 20, eY - 45, eX + 45, eY - 40, eX + 55, eY - 25, eX + 50, eY - 5, eX + 35, eY + 0, eX + 20, eY - 10, eX + 15, eY - 25, eX + 20, eY - 45 };
    fillpoly(8, asia); // draw asia shape using points
    int australia[] = { eX + 30, eY + 25, eX + 45, eY + 20, eX + 50, eY + 35, eX + 35, eY + 40, eX + 25, eY + 35, eX + 30, eY + 25 };
    fillpoly(6, australia); // draw australia shape using points
    int greenland[] = { eX - 25, eY - 55, eX - 10, eY - 58, eX - 5, eY - 45, eX - 15, eY - 42, eX - 25, eY - 55 };
    fillpoly(5, greenland); // draw greenland shape using points
}
// drawing the rocket ship with the flickering engine fire
void drawRocket(int rX, int rY, int f, float sc = 1.8f) {
    // lambdas allow us to scale the rocket size easily (sx for x, sy for y)
    auto sx = [&](double v) { return rX + (int)(v * sc); };
    auto sy = [&](double v) { return rY + (int)(v * sc); };
    // the fire length changes every frame using sin to look like it is moving
    int len = 15 + (int)(10 * sin(f * 0.8));
    int flame[] = { sx(0), sy(4), sx(-len - 5), sy(10), sx(0), sy(16) };
    // the fire color changes between orange and yellow based on frame number
    fPoly((f % 4 < 2) ? COLOR(255, 140, 0) : COLOR(255, 255, 100), 3, flame);
    // we draw a smaller white core inside the fire to make it look hot
    int core[] = { sx(0), sy(7), sx(-len/2), sy(10), sx(0), sy(13) };
    fPoly(WHITE, 3, core); // white fire core drawing
    // drawing the top and bottom wings/fins of the rocket ship
    int top[] = { sx(5), sy(0), sx(15), sy(-8), sx(25), sy(0) };
    int bot[] = { sx(5), sy(20), sx(15), sy(28), sx(25), sy(20) };
    fPoly(COLOR(150, 150, 150), 3, top); // drawing gray top wing
    fPoly(COLOR(150, 150, 150), 3, bot); // drawing gray bottom wing
    // drawing the main metal body of the rocket as a rectangle bar
    int bCol = COLOR(220, 220, 220); setcolor(bCol); setfillstyle(SOLID_FILL, bCol);
    bar(sx(0), sy(0), sx(60), sy(20)); // draws the light gray body
    // drawing the blue circular window in the middle of the rocket body
    fEllipse(COLOR(60, 120, 220), sx(40), sy(10), (int)(6 * sc), (int)(6 * sc));
    // drawing the red nose cone at the front of the rocket ship
    int n[] = { sx(60), sy(0), sx(85), sy(10), sx(60), sy(20) };
    fPoly(COLOR(200, 30, 30), 3, n); // draws the sharp red triangle nose
}
// main program entry for the static space scene
int main() {
    // we open a window with size 1280x720 and name it Static Space Scene
    initwindow(1280, 720, "Static Space Scene");
    // get the maximum screen width and height to use in calculations
    int w = getmaxx() + 1, h = getmaxy() + 1;
    //   we put th random function and creating 400 stars in random places
    Star stars[400]; srand((unsigned)time(0));
    for (int i = 0; i < 400; i++) {
        // we assign random x and y coordinates for every star in the array
        stars[i] = { (double)(rand()%w), (double)(rand()%h), 0.4, 140, (rand()%100)/10.0 };
    }
    // defining the fixed coordinates for the sun (left side of screen)
    int sX = w * 0.15; int sY = h * 0.4; int sR = 55;
    // defining the fixed coordinates for the earth (right side of screen)
    int eX = w * 0.85; int eY = h * 0.6; int eR = 80;
    // setting moon radius and calculating its position relative to earth
    int mR = 25;
    int mX = eX - 140;
    int mY = eY - 80;
    //here we set the space background color to black and clearing the device
    setbkcolor(BLACK); cleardevice();
    // drawing all space objects in the correct order (background to foreground)
    drawSkyGlow(sX, sY, 0.4); // 1. draw the glowing aura behind the sun
    drawStars(stars, 400, 20, 0.4, w); // 2. draw the background star field
    drawSun(sX, sY, sR); // 3. draw the yellow sun and its rays
    drawEarth(eX, eY, eR); // 4. draw the blue and green earth
    drawMoon(mX, mY, mR); // 5. draw the detailed moon
    drawRocket(w * 0.45, h * 0.2, 20); // 6. draw the rocket in the upper space
   // close our program
    getch(); closegraph();
    return 0;
}
