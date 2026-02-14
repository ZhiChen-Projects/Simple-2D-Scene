/*
    Author: Zhi Chen 
    Assignment: Simple 2D Scene
    Date due: [02/09/2026]
    I pledge that I have completed this assignment without
    collaborating with anyone else, in conformance with the
    NYU School of Engineering Policies and Procedures on
    Academic Misconduct.
*/

#include "CS3113/cs3113.h"
#include <math.h>
enum bg {sunny, cloudy};

constexpr int   SCREEN_WIDTH  = 2400,
                SCREEN_HEIGHT = 1600,
                FPS           = 60,
                SUN_SIZE      = 1000,
                BEE_SIZE      = 150,
                SUN_AMP       = 300,
                BEE_AMP       = 50;

constexpr char   BG_COLOUR[]  = "#ffffff";
constexpr Vector2 ORIGIN      = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };

// Textures
constexpr char Bees[] = "assets/bee.png";
constexpr char Sun[]  = "assets/sun.png";
constexpr char BgSunny[] = "assets/sunny.jpg";
constexpr char Ground[] = "assets/ground.png";
constexpr char Flower[] = "assets/sunflower.png";
constexpr char Cloudy[] = "assets/cloudy.jpg";

// Global Variables
AppStatus gAppStatus     = RUNNING;
float     gPreviousTicks = 0.0f;
float     gPulseTime     = 0.0f;
Vector2   gSunPos   = {0,0}; 
Vector2   gSunScale = {SUN_SIZE, SUN_SIZE};
float     gSunAngle = 0.0f;
Vector2   gBeePos       = ORIGIN;
Vector2   gBeeScale     = {BEE_SIZE, BEE_SIZE};
Vector2 gFlowerScale = { (float)SCREEN_WIDTH / 4.0f, (float)SCREEN_HEIGHT / 4.0f };
bg gCurrentState = sunny;

Texture2D gTextureSun;
Texture2D gTextureBee;
Texture2D gTextureGround;
Texture2D gTextureSunny;
Texture2D gTextureFlower;
Texture2D gTextureCloudy;


void initialise();
void processInput();
void update();
void render();
void shutdown();

void initialise(){
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Simple 2D Scene");
    gTextureBee = LoadTexture(Bees);
    gTextureSun = LoadTexture(Sun);
    gTextureSunny = LoadTexture(BgSunny);
    gTextureGround = LoadTexture(Ground);
    gTextureFlower = LoadTexture(Flower);
    gTextureCloudy = LoadTexture(Cloudy);
    SetTargetFPS(FPS);
}

void processInput() {
    if (WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() {
    float ticks = (float)GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    gPulseTime += deltaTime;
    
    if (((int)gPulseTime / 2) % 2 == 0) {
        gCurrentState = sunny;
    } else {
        gCurrentState = cloudy;
    }

    float pulse = sin(gPulseTime * 2.0f) * 50.0f;
    gSunPos.x = 100.0f + sin(gPulseTime * 0.5f) * 50.0f;
    gSunPos.y = 100.0f + cos(gPulseTime * 0.5f) * 30.0f;
    gSunAngle += 45.0f * deltaTime; 
    gSunScale = {(float)SUN_SIZE + SUN_AMP * cos(gPulseTime), (float)SUN_SIZE + SUN_AMP * cos(gPulseTime)};

    float flowerMovementX = sin(gPulseTime * 2.0f) * 30.0f;
    float flowerMovementY  = cos(gPulseTime * 1.5f) * 40.0f;

    gBeeScale = {
        (float)BEE_SIZE + BEE_AMP * sin(gPulseTime),
        (float)BEE_SIZE + BEE_AMP * sin(gPulseTime)
    };
    gBeePos.x = (ORIGIN.x + flowerMovementX) + sin(gPulseTime * 2.5f) * 300.0f;
    gBeePos.y = (ORIGIN.y + flowerMovementY) + cos(gPulseTime * 2.5f) * 150.0f;
    
}

void render(){
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));
    Texture2D toDraw;

    if (gCurrentState == sunny) {
        toDraw = gTextureSunny;
    }else {
        toDraw = gTextureCloudy;
    }

    Rectangle bgSource = {0.0f,0.0f,(float)gTextureSunny.width, (float)gTextureSunny.height};
    Rectangle bgDest = {0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT};
    Vector2 bgOrigin = {0.0f, 0.0f};
    DrawTexturePro(toDraw, bgSource, bgDest, bgOrigin, 0.0f, WHITE);

    // Render the ground
    Rectangle GroundSource = {0.0f,0.0f,(float)gTextureGround.width, (float)gTextureGround.height};
    Rectangle GroundDest = {0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT};
    Vector2 GroundOrigin = {0.0f, 0.0f};
    DrawTexturePro(gTextureGround, GroundSource, GroundDest, GroundOrigin, 0.0f, WHITE);

    // Render the sun only if its sunny
    Rectangle sunSource = { 0.0f, 0.0f, (float)gTextureSun.width, (float)gTextureSun.height };
    Rectangle sunDest = { gSunPos.x, gSunPos.y, gSunScale.x, gSunScale.y };
    Vector2 sunOrigin = { gSunScale.x / 2.0f, gSunScale.y/ 2.0f }; 
    if (gCurrentState == sunny) {
        DrawTexturePro(gTextureSun, sunSource, sunDest, sunOrigin, gSunAngle, WHITE);
    }

    // Render the flower
    float flowerMovementX = sin(gPulseTime * 2.0f) * 30.0f;
    float flowerMovementY  = cos(gPulseTime * 1.5f) * 40.0f;
    Rectangle flowerSource = {0.0f, 0.0f, (float)gTextureFlower.width, (float)gTextureFlower.height};
    Rectangle flowerDest   = {ORIGIN.x+flowerMovementX, ORIGIN.y + flowerMovementY, gFlowerScale.x, gFlowerScale.y+200};
    Vector2 flowerOrigin   = {gFlowerScale.x / 2.0f, gFlowerScale.y / 2.0f};
    DrawTexturePro(gTextureFlower, flowerSource, flowerDest, flowerOrigin, 0.0f, WHITE);

    // Render the bee
    Rectangle beeSource = {0.0f, 0.0f, (float)gTextureBee.width, (float)gTextureBee.height-100};
    Rectangle beeDest   = {gBeePos.x, gBeePos.y, gBeeScale.x, gBeeScale.y};
    Vector2 beeOrigin   = {gBeeScale.x / 2.0f, gBeeScale.y / 2.0f};
    DrawTexturePro(gTextureBee, beeSource, beeDest, beeOrigin, 0.0f, WHITE);


    EndDrawing();
}

void shutdown() { CloseWindow(); }

int main(void){
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}