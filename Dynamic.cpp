#include <graphics.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <conio.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
void fEllipse(int c, int x, int y, int rx, int ry) { //graphics.h has a fillEclipse method, but it needs drawing color and fillstyle (its inside this method) in a separate way
    setcolor(c); //sets color, like YELLOW for our sun, its int because in graphics.h there is an enum that has colors as int
    setfillstyle(SOLID_FILL, c); //we want a solid fill for our planets, with the color we set
    fillellipse(x, y, rx, ry); //the graphics.h fillEclipse method, that executes our drawing
}
void fPoly(int c, int n, int* p){  //p is for arrays that has has (x, y) coordinates { //this is our polygon method, again we need it for our graphics.h method fillpoly(also inside this method), and it also needs color and fillstyle
    setcolor(c);//sets color, remember graphic.h can accepts color even tho its int because of the  enum color in graphics
    setfillstyle(SOLID_FILL, c); //type of fill is solid, with the color c
    fillpoly(n, p); //method in graphics.h, takes the coordinates and fills the inside , doesn't care how irregular the shape is
}
//goal of easeInOutSine is to make movement more smooth, it starts slow, increases and then slows again
double easeInOutSine(double t) /*t is either 0 (which is the start) and 1(completion of our animation*/
//in our method, we multiply our progress(which is our t) with cos (3.14..) then subtract one and then we flip it by multiplying a (-)
//then we scale it by dividing 2, this makes it stay in our 0-1 range, this makes a stretched out s curve
//the s curve starts off slow, gets faster then slows
//why do we need this? we used this because linear drawings are unnatrual if they are all in one speed
{ return -(cos(M_PI * t) - 1.0) / 2.0; }
//we made structs for the stars and meteors because we want to group these variables under them, rather then them being separate and messy
struct Star {
double x, y,driftSpeed; //our star positions and speed (our stars move horizontally)
int baseBrightness; //the beginning star brightness
double twinklePhase; //flickering, we added it so that our stars don't twinkle at the same time
};
//we wanted our meteors to be more dynamic, by making its appear and disappear
 struct Meteor {
  double x, y; //starting positions
  bool active; //we added this to tell our program whether to draw our meteor or wait
 int length; //the length of the meteor streak
 double speed; //how fast it travels across our background and
  int trailFrames;//this is is a timer to fade our tail out
   };
//drawSkyGlow is our method that draws the glow (not the rays)of our suns
void drawSkyGlow(int sunX, int sunY, double darkness) {
    //sunX, sunY are the centers of the sun, darkness is how dark the sky is
    //this loop draws the suns glow as circles, from the radius 400 until 50
    for(int r = 400; r > 50; r -= 50) {
        //this is for the intensity or how dark the circles are
        //so if the radius is big then for example 350
        //400-350/350= a number less than 1, so less dark
        //the smaller the radius the darker our loop paints it
        int c = (int)(40 * ((400.0 - r) / 350.0) * (1.0 - darkness));
        //darkness is for the eclipse,
        //if its 1 the glow exists and its not eclipse,
        //if its 0 then the glow disappears
        if (c > 0) fEllipse(COLOR(c, c, c + 10), sunX, sunY, r, r); //draws the circles using our method from earlier
    }
}
void drawStars(Star* s, int count, int frame, double darkness, int screenW) {   //this method moves the stars around,
    // receives list of stars, num of stars, animation time, sky darkness and screen width
    //goes through each star
    for (int i = 0; i < count; i++) {
        //moves each star to the left, and the drift speed we assigned it in main with random
        //why did we do different speed? this is a trick, if it moves faster we think its closer
        //and if its slower we think its far
        //like when your driving in a car, the close trees move faster, while the far away mountain barley or doesnt move
        s[i].x -= s[i].driftSpeed;
        //this is for wrapping if the stars get too close to the left screen and disappears, then we made it reappear on the right
        if (s[i].x < 0) s[i].x += screenW;
        //each star has a base brightness and we add a sin wave to it
        //(sin wave is an up and down wave goes from 0-1), this makes the star fade in and out indvisuially
        int t = s[i].baseBrightness + (int)(40 * sin(s[i].twinklePhase + frame * 0.05));
        //this makes sure our stars don't get too bright or dim too dark
        //we did this by making sure it stays between 20-255
        t = t > 255 ? 255 : (t < 20 ? 20 : t);
        //if the sky gets dark we wanted the stars to glow more because thats what happens in real life
        //(255-t) this calculates the remaining of the stars brightness after taking t (current brightness) from
        //255 (maximum, which is white), darkness which is skies darkness (1=eclipse, 0=no eclipse)
        //if its 1 then its eclipse so the sky is dark, so we need bright stars
        // t+(255-t) and the t cancel each other, this makes the brightness 255
        //however if darkeness is 0, which means no eclipse, then the stars stay the same
        int b = t + (int)((255 - t) * darkness);
        putpixel((int)s[i].x, (int)s[i].y, COLOR(b, b, b));//this actually draws the stars
    }
}
        //this method is for our meteor, and handling them
    void handleMeteors(Meteor* m, int count, int w, int h) {
      //method gets an array of meteors, there amount, the screens width and height
      //checks every meteor one by one
    for(int i = 0; i < count; i++) {
        //checks if meteor is on the screen and is active
        if(m[i].active) {
        //overall this makes the meteor move diagonally before it disappears (we explained it in detail down)
        m[i].x += m[i].speed; /* x moves right, a bit more then y */ m[i].y += m[i].speed * 0.8; /*moves slow and down*/ m[i].trailFrames--;//in every frame the timer gets down, this makes the tail shorter and shorter by -1 until it disappears
        //checks if meteor tailframe is zero or if it off the screen, if it is then its dead
        if(m[i].trailFrames <= 0 || m[i].x > w || m[i].y > h) m[i].active = false;
        else { //if it doesnt disappear do:
        //makes the tail fade slowly, gets dimmer and dimmer like the light goes
        double intensity = m[i].trailFrames / 40.0;
        //makes the color fade slowly from white grey to black
        int c = (int)(255 * (intensity > 1.0 ? 1.0 : intensity));
        setcolor(COLOR(c, c, c));
        //this draws the meteor tail
        line((int)m[i].x, (int)m[i].y, (int)(m[i].x - m[i].length), (int)(m[i].y - m[i].length * 0.8));
            }
        }   //but if our meteor disappears
            //this picks a number between 0-300 and checks if its 0 then we make new meteors
            //why did we do this? because we wanted this to be unpredictable
            else if(rand() % 300 == 0) {
            //spawns the meteor
            m[i].active = true; m[i].x = rand() % (w / 2); m[i].y = -(rand() % 100);
            //gives random speed any meteor
            m[i].speed = 12.0 + (rand() % 15);
            //and also gives different legth
            m[i].length = 25 + (rand() % 30);
            //and how long before it disappears
            m[i].trailFrames = 30 + rand() % 20;
            //overall we tried to make this as random as possible to be exactly like a meteor
        }
    }
}
//our sun object drawing
void drawSun(int sunX, int sunY, int radius, int frame, double darkness) {
    //again sets color and can be int like we discussed earlier
    setcolor(YELLOW);
    //position of the sun and its radius
    circle(sunX, sunY, radius);
    //type of fill and its color
    setfillstyle(SOLID_FILL, YELLOW);\
    //we used flood fill and it pours color until it hits a boundary, this makes our sun more solid
    floodfill(sunX, sunY, YELLOW);
    //we wanted 12 rays around the sun
    int sunRay = 12;
    //with a fixed maximum length and that is 30
    int maxiumRayLength = 30;
    //the angle of the tip, or the width of it
    double angleOfSun = 0.03;
    //in this loop we wanted to draw the 12 rays of the sun from 0-11
    //it adds one in each loop
    for (int i = 0; i < sunRay; i++) {
        //first we wanted to know the of rays in a perfect circle and animates them with frame
        //this evenly puts the rays
        //a circle is 2* pi, and if we calculate
        //we multiply by the current i and then divide it by the amount of rays so that
        //we can put the rays evenly
        double angle = i * (2 * M_PI / sunRay) + frame * 0.01;
        //each ray is drawn three times on top of each other and get smaller each time
        //why did we do this? because we wanted the inside of the suns triangles which by the way are the rays to be bolder
        // and the outside to have a softer edge
        for (int j = 0; j < 3; j++) {
        //rays are triangle
        //we made each ray gets smaller, for softness on the rays edge and boldness or thickness in the middle
            double factor = 1.0 - j * 0.3;
            //we multiply the ray length with the factor to get smaller each loop
            int rayLength = maxiumRayLength * factor;
            //x1 and y1 are the first points, they are the starting points so they sit on the edge of the sun
            // first starts at the suns center sunx and suny,
            //then find the edge by multiplying radius with cos (angle)--the horizontal
            //and radius with sin (angle) for the vertical
            //lets call this dot A
            int x1 = sunX + radius * cos(angle);
            int y1 = sunY + radius * sin(angle);
            //second points, x2, y2, we need this further then the starting point which is at the edge
            //so we multiply sunx and suny with (radius+rayLength) instead of just radius
            //our triangle needs width because if it doesnt it becomes a straight line
            //so we got cos(angle) plus something else, angle of the sun, but we multiply it with factor
            //because as we said each triangle is smaller
            //lets call this dot B
            int x2 = sunX + (radius + rayLength) * cos(angle + angleOfSun * factor);
            int y2 = sunY + (radius + rayLength) * sin(angle + angleOfSun * factor);
            //our third point is  exactly like our second, but instead of adding angleof sun we
            //subtract to go the other way
            //like a triangle
            //lets call this dot C
            int x3 = sunX + (radius + rayLength) * cos(angle - angleOfSun * factor);
            int y3 = sunY + (radius + rayLength) * sin(angle - angleOfSun * factor);
            //then we put them in one array so the computer can find them easily
            int poly[6] = {x1, y1, x2, y2, x3, y3};
            //then we chose our color and fill style
            setfillstyle(SOLID_FILL, YELLOW);
            //this draws it, by connecting our three dots
            //from A to B to C and back to A
            fillpoly(3, poly);
        }}}
        //this method draws our moon
void drawMoon(int moonX, int moonY, int moonSize) {
    //to understand our moon first we got to explain how it is
    //we draw dark circle first (shifted down and right) and the draw a lighter circle (not shifted)
    // this will make our moon look like it has a a shadow
    //after that we drew two craters on top
    //this first thing we choose our moon shadow color
    int shadowColor = COLOR(60, 60, 60);
    //we choose it or set it so we can use it
    setcolor(shadowColor);
    //we chose fill style=solid, and the color
    setfillstyle(SOLID_FILL, shadowColor);
    //then we draw the circle shadow, shifted down and right
    fillellipse(moonX + 4, moonY + 4, moonSize, moonSize); //remember this method is in graphics.h (fillelipse)
    //now for our moon
    //we choose light grey
    setcolor(LIGHTGRAY);
    //same thing, fill type and color
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    //draw the moon over the shadow
    fillellipse(moonX, moonY, moonSize, moonSize);
    //the we drew the two craters in dark grey, two simple circles, divided by a number to be smaller
    setcolor(DARKGRAY);
    circle(moonX - moonSize/3, moonY - moonSize/4, moonSize/5); //upper left crater
    circle(moonX + moonSize/4, moonY + moonSize/3, moonSize/6); //lower right crater
}
//next method is to draw earth
 void drawEarth(int eX, int eY, int radius, double darkness) {
    //this changes the colors when there is an eclipse, color above 0.5
    //if there is we made the ocean darker
    //but if not we use normal blue
    int oceanColor = darkness > 0.5 ? COLOR(0, 0, 80) : BLUE;
    //we choose the color
    setcolor(oceanColor);
    //and we choose the fillstyle, and set it with the oceanColoe
    setfillstyle(SOLID_FILL, oceanColor);
    //then we draw it
    fillellipse(eX, eY, radius, radius);
    //same thing with land color, if darkness >0.5 then its eclipse so darker green, else normal green
    int landColor = darkness > 0.5 ? COLOR(0, 50, 0) : GREEN;
    //we choose the color
    setcolor(landColor);
    //fillstyle we choose solid because thats what we want, with a color
    setfillstyle(SOLID_FILL, landColor);
    //we draw the continents, random by the way, not based on real map
    //we used earth points ex and ey so that when earth moves the continents move with it
    //thats why we didnt choose a fixed number like 100 for example
    int africa[] = {eX-15, eY - 40, eX + 10, eY - 50, eX + 35, eY - 35, eX + 45, eY - 15, eX + 40, eY + 10, eX + 25, eY + 25, eX + 5, eY + 20, eX - 10, eY + 5, eX - 20, eY - 10, eX - 15, eY - 40 };
    //connects the 10 dots
    fillpoly(10, africa);
    //the rest of the continents are the same thing
    int north_america[] = { eX - 50, eY - 30, eX - 35, eY - 45, eX - 15, eY - 40, eX - 10, eY - 25, eX - 20, eY - 10, eX - 40, eY - 15, eX - 50, eY - 30 };
    //connects the seven dots
    fillpoly(7, north_america);
    //same thing
    int south_america[] = { eX - 35, eY + 5, eX - 20, eY + 0, eX - 10, eY + 15, eX - 15, eY + 30, eX - 30, eY + 35, eX - 40, eY + 20, eX - 35, eY + 5 };
    //connects the seven dots
    fillpoly(7, south_america);
    int asia[] = { eX + 20, eY - 45, eX + 45, eY - 40, eX + 55, eY - 25, eX + 50, eY - 5, eX + 35, eY + 0, eX + 20, eY - 10, eX + 15, eY - 25, eX + 20, eY - 45 };
    //connects the eight dots
    fillpoly(8, asia);
    int australia[] = { eX + 30, eY + 25, eX + 45, eY + 20, eX + 50, eY + 35, eX + 35, eY + 40, eX + 25, eY + 35, eX + 30, eY + 25 };
    //connects the six dots
    fillpoly(6, australia);
    int greenland[] = { eX - 25, eY - 55, eX - 10, eY - 58, eX - 5, eY - 45, eX - 15, eY - 42, eX - 25, eY - 55 };
    //connects the five dots
    fillpoly(5, greenland);
    //rememeber this is all random and our earth does not actually look like real life earth
}
//this method draws our rocket
void drawRocket(int rX, int rY, int f, float sc = 1.8f) {
    //these are our rockets lamdas
    //why did we make them?
    //we wanted to update the sx and sy when the rocket moves
    //and instead of updating every single point, we made sx and sy lamdas and they are in charge of updating
    //rx is our anchor, its the front left of the rocket
    //v is our value that we are updating
    //sc is the how big the rocket is
    //rx+(v*sc) updates the coordinents
    //what was the reason for them?
    //so that we didnt have to use "rx+(v*sc)" everytime, we can just used sx() and sy()
    auto sx = [&](double v) { return rX + (int)(v * sc); };
    auto sy = [&](double v) { return rY + (int)(v * sc); };
    //here is for the flame
    //this is its size
    //sin(f * 0.8)) makes the flame grow and shrink over time
    int len = 15 + (int)(10 * sin(f * 0.8));
    //first we wanted to draw the flame:
    //we place the points,the top left, the tip of the flame, and bottom left of the flame
    int flame[] = { sx(0), sy(4), sx(-len - 5), sy(10), sx(0), sy(16) };
    //we draw the flame,
    //(f % 4 < 2) ? COLOR(255, 140, 0) : COLOR(255, 255, 100) this line flickers the flame orange and yellow over time
    //lastly we connects the three points to draw the flame
    fPoly((f % 4 < 2) ? COLOR(255, 140, 0) : COLOR(255, 255, 100), 3, flame);
    //second thing we want to draw is the inside of the flame
    //again we used sx() and sy()
    //choose the three points
    int core[] = { sx(0), sy(7), sx(-len/2), sy(10), sx(0), sy(13) };
    //then we connect the three dots and color them white
    fPoly(WHITE, 3, core);
    //third we draw the top wing and bottom wing of the rocket
    //choose the three points where we want our rocket top wing
    int top[] = { sx(5), sy(0), sx(15), sy(-8), sx(25), sy(0) };
    //choose the three points where we want our rocket bottom wing
    int bot[] = { sx(5), sy(20), sx(15), sy(28), sx(25), sy(20) };
    //we connect the tops point and color it gray
    fPoly(COLOR(150, 150, 150), 3, top);
    //we connect the bottoms point and color it gray
    fPoly(COLOR(150, 150, 150), 3, bot);
    //fourth we draw the rockets body, we chose lighter gray, and set fill solid because we wanted a full color
    int bCol = COLOR(220, 220, 220); setcolor(bCol); setfillstyle(SOLID_FILL, bCol);
    //bar draws a filled rectangle with the color gray we chose before
    bar(sx(0), sy(0), sx(60), sy(20));
    //then we draw the details, two lines that are darker gray for the shadows
    setcolor(COLOR(130, 130, 130)); line(sx(0), sy(19), sx(60), sy(19)); line(sx(0), sy(18), sx(60), sy(18));
    //then we draw the circle window on the rocket using our earlier method
    fEllipse(COLOR(60, 120, 220), sx(40), sy(10), (int)(6 * sc), (int)(6 * sc));
    //the we added two white dots on the window for detail and to make it realistic
    putpixel(sx(41), sy(8), WHITE); putpixel(sx(42), sy(9), WHITE);
    //lastly well make the rocket top, triangle, we put our points in an array (3 points by the way)
    int n[] = { sx(60), sy(0), sx(85), sy(10), sx(60), sy(20) };
    //then we connect then and color them red
    fPoly(COLOR(200, 30, 30), 3, n);
}
int main() {
    //make our window the size 1280x720 called dynamic space
    initwindow(1280, 720, "Dynamic Space");
    //stores our window size in w for horizontal
    //and h for vertical
    //we added 1 because getmaxx and getmaxxy give us less then the size so (1279x719)
    //to explain more getmaxx and getmaxxy start count from 0 to n-1
    //thats why we had to add one
    int w = getmaxx() + 1, h = getmaxy() + 1;
    //we make 400 stars with our star struct
    //we used array
    Star stars[400];
    //this is our randomizor, why do we need this?
    //so we can place the stars and meteor randomly so they dont appear in thew same place
    //we call this before our rand() in the code because in c++ rand() isnt actually random
    //this uses our current laptop time (which changes every time) and this will make every rand()
    //after this actually random
    srand((unsigned)time(0));
    //we starts coding our star,
    //we go through each one 0-399
    for (int i = 0; i < 400; i++) {
        //give them random placement in our screen (h and w, where our screen size remember?)
        stars[i] = {
            //places our star randomly on our screen
            (double)(rand()%w),
            (double)(rand()%h),
            //first 200 stars we wanted our stars to be faster and brighter
            //second 200 we wanted them to be slower and more dim
            //(i < 200 ? 0.4 : 0.1) if our stars is one of the first 200(0-199)
            //give them the starting speed of 0.4 (faster stars look closer as we mentioned earlier)
            //but if our stars are 200-399 then make them slower starting speed (0.1) this makes them look furthur
            //(rand()%10)/(i < 200 ? 10.0 : 30.0)) the second part
            // we choose a random num between 0-9
            //if the stars are 0-199 we add the answer of the divisin rand(0-9) by 10 thats the max speed for our first 200
            //and if they are 200-399 we add the division the rand(0-9) by 30 thats our max speed for our second 200 stars
            //this gives our stars min to max speed for each 200 stars
            //for the first 200 the range is 0.4-1.3
            //the second 200 range is 0.1-0.4
            (i < 200 ? 0.4 : 0.1) + ((rand()%10)/(i < 200 ? 10.0 : 30.0)),
            //this is for our brightness
            //(i < 200 ? 140 : 50)
            //if our star is from 0-199, our base light is 140
            //but if its from 200-399 our base brightness is 50
            //the second part (rand()%(i < 200 ? 60 : 50))
            //for our first batch of 200 stars we add a random number between 0-59
            //second batch of stars we add a random number between 0-49
            (i < 200 ? 140 : 50) + (rand()%(i < 200 ? 60 : 50)),
            //the last part is for the flickering starting points (rand()%100)/10.0
            //so our stars dont flicker at the same time
            //first 200 start at 60
            //the second at 50
            (rand()%100)/10.0
        };}
    //we used our meteor struct to make 5 meteor and have initialize everything to 0
    Meteor meteors[5] = {0};
    //suns positions
    //sx is slightly on the left (width)
    //sy is for its position on the y axis
    //sr is for its radius
    int sX = w * 0.2, sY = h / 2, sR = 50;
    //rBaseY this is for where the rocket stays on the top
    //the starting frame is zero and it will increase throughtout our code
    int rBaseY = 120, frame = 0;
    //earths position
    //ex is for its placement on the x axis
    //ey is for its placement on the y axis
    //and er is for our earths radius
    int eX = w * 0.75, eY = h * 0.6, eR = 60;
    //our moon size
    int moonSize = 30;
    //moonAngle is where our moon starts to orbit
    double moonAngle = 0.0;
    //how fast our moon rotates around earth, 0.1 is reallly fast, we found 0.02 to be a greate amount
    double moonRotationSpeed = 0.02;
    //this is how further away our moon should orbit around the earths radius
    int moonOrbitRadius = eR + 50;
    //our background color is black for space
    setbkcolor(BLACK);
    //we used clear device just incase there is remaining pixels if u reply it
    cleardevice();
    //we draw our objects using our methods and variables we have discussed and added from the beginning of main
    drawSkyGlow(sX, sY, 0.0);
    drawStars(stars, 400, frame, 0.0, w);
    drawSun(sX, sY, sR, frame, 0.0);
    drawMoon(sX + sR + 40, (int)(-sR * 1.5), sR);
    drawEarth(eX, eY, eR, 0.0);
    drawRocket(w - 250, rBaseY, frame);
    //pauses the program so we can see it when its not moving
    getch();
    //this is for when you accidently click on the keyboard, it doesnt close our program
    while(kbhit()) getch();
    //to understand our page first you got to know that there is two pages, 0 and 1
    //we have two pages so that when we animate our animation doesnt show us adding and removing the object
    //thats messy, instead we draw two frames and we flip between them
    //the second page has the next action in our animation
    // the first has the current
    //so when we say page=0 we mean we are programming the current page
    int page = 0;
    // d is the whole duration for our animation cycle and t is the current progress in that cycle
    double d = 1200.0, t = 0.0;
    //sty and eny stores the start and end point to make sure our objcts start out of the screen
    double stY = -sR * 1.5, enY = h + sR * 1.5;
    //our program runs until the user clicks any key
    while (!kbhit()) {
        //this tells our program to start drawing on the hidden page
        setactivepage(page);
        //keep the background black
        setbkcolor(BLACK);
        //incase there is any leftover pixels from the program from before clear the screen
        cleardevice();
        //we use cos and sin to calculate the current position of the moon, thats orbiting earth
        int currentMoonX = eX + (int)(moonOrbitRadius * cos(moonAngle));
        int currentMoonY = eY + (int)(moonOrbitRadius * sin(moonAngle));
        //dx and dy calculate the distance from sun to earth
        double dx = eX - sX;
        double dy = eY - sY;
        //next equation we added it to calculate the point in the dx and dy which are the distant
        //that is closest to the moon
        double tProj = ((currentMoonX - sX)*dx + (currentMoonY - sY)*dy) / (dx*dx + dy*dy);
        //next loop checks if the moon is between earth and the sun
        //to make our eclipse
        double dF = 0;
        //tpoj is the moons position on the distance between the sun and earth (dx and dy)
        //if tproj is between 0 and 1 means the moon is between them
        if (tProj > 0 && tProj < 1) {
             //we calculate the shadow path
            //adding the suns position and the current moons position times the dstance between the sun and earth
            //to find the closest point the moon can be on dx and dy (which are the the distance between earth and the sun)
            double cx = sX + tProj * dx;
            double cy = sY + tProj * dy;
            //we used the pathagorean theorem here to calculate the distance between the moon and the shadow path
            //which measures how many pixels away the Moon is from perfectly blocking the Sun
            double dist = sqrt((currentMoonX - cx)*(currentMoonX - cx) +
                               (currentMoonY - cy)*(currentMoonY - cy));
            //this converts the pixels into percentage
            //we found 80 is pixels is how much radius our shadow has
            dF = 1.0 - dist / 80.0;
            //this just makes sure we dont get a number higher then one or lower than 0
            // so the color function we use later on df doesnt glitch
            if (dF < 0) dF = 0;
            if (dF > 1) dF = 1;
        }
        //we draw again except this time its on the next page, while also staying on the next conditions
        drawSkyGlow(sX, sY, dF);
        drawStars(stars, 400, frame, dF, w);
        handleMeteors(meteors, 5, w, h);
        drawSun(sX, sY, sR, frame, dF);
        drawMoon(currentMoonX, currentMoonY, moonSize);
        drawEarth(eX, eY, eR, dF);
        //we draw our rocket
        //(frame * 2) we move 2 pixels every frame
        //% (w + 240) this is our loop, so that if our rocket goes out of the the window it will start again and go back to the left side of the screen
        // rBaseY + (int)(32.0 * sin(frame * 0.03)), we use sin to make our rocket bob up and down (0.03 is speed and 32 is the highet if bobbing)
        drawRocket(
            ((frame * 2) % (w + 240)) - 120,
            rBaseY + (int)(32.0 * sin(frame * 0.03)),
            //frame is used here to make the rocket engine flame move
            frame
        );
        //for the text on our project
        //we chose the color white
        setcolor(WHITE);
        //set handwriting and size to 2
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        // our text and its posution
        outtextxy(20, 20, (char*)"PHASE 2: DYNAMIC SOLAR ECLIPSE");
        outtextxy(20, 50, (char*)"Press any key to exit.");
        //flips the page to the page we just finished programming
        setvisualpage(page);
        //this switches between 0 and zero
        page = 1 - page;
        //move the moon so that it can orbit our earth
        moonAngle += moonRotationSpeed;
        //add 1 to t
        t++;
        //if its bigger then d put it back to zero
        if (t >= d) t = 0.0;
        //adds one to our frame counter ( we used this in flame, stars and moving rocket
        frame++;
        //this slows the program down so we can see
        //we searched and found out if we didnt use this, our program would run as fast as our cpu!
        delay(16);
    }
    //closes our program
    getch();
    closegraph();
    return 0;
}
