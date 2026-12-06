#include "CS3113/ShaderProgram.h"

#include "CS3113/LevelB.h"
#include "CS3113/LevelA.h"
#include "CS3113/LevelC.h"
#include "CS3113/Welcome.h"
#include "CS3113/Win.h"
#include "CS3113/Lose.h"


/**

* Author: Irika Aggarwal

* Assignment: Student’s Choice

* Date due: Dec 7, 2:00pm

* I pledge that I have completed this assignment without

* collaborating with anyone else, in conformance with the

* NYU School of Engineering Policies and Procedures on

* Academic Misconduct.

**/

// Global Constants
constexpr int SCREEN_WIDTH  = 1300, //1300
              SCREEN_HEIGHT = 800,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

Scene                     *gCurrentScene =  nullptr;
std::map<SceneID, Scene *> gLevels       = {};
Vector2 pPosition = { 0.0f, 0.0f };


Camera2D gCamera = { 0 };
// ShaderProgram gShader;
Vector2 gLightPosition = { 0.0f, 0.0f };

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();
// bool gStarted = false;

void switchToScene(Scene *scene)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();
    // gCamera.target = ORIGIN;
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Shaders");
    InitAudioDevice();

    // gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gLevels[WELCOME] = new Welcome(ORIGIN, "#FFFFFF");

    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#C0897E");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#011627");
    //gLevels[LEVEL_C] = new LevelC(ORIGIN, "#FFFFFF");
    gLevels[WIN] = new Win(ORIGIN, "#FFFFFF");
    gLevels[LOSE] = new Lose(ORIGIN, "#FFFFFF");

    switchToScene(gLevels[WELCOME]);

    // gCamera.offset   = ORIGIN;
    // gCamera.rotation = 0.0f;
    // gCamera.zoom     = 1.0f;

    SetTargetFPS(FPS);
}

void processInput()
{
    // gCurrentScene->getState().xochitl->resetMovement();
    // if (!gStarted)
    // {
    //     if (IsKeyPressed(KEY_ENTER)) gStarted = true;
    //     if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
    //     return;
    // }

    if (IsKeyPressed(KEY_ENTER) && gCurrentScene == gLevels[WELCOME])
    {
        switchToScene(gLevels[LEVEL_A]);
    }
    else if (IsKeyPressed(KEY_ENTER)) 
    {
        switchToScene(gLevels[WELCOME]);
    
    }

    //for debugging

    if (IsKeyPressed(KEY_ONE)) switchToScene(gLevels[LEVEL_A]);

    
    if (IsKeyPressed(KEY_TWO)) switchToScene(gLevels[LEVEL_B]);
    if (IsKeyPressed(KEY_THREE)) switchToScene(gLevels[LEVEL_C]);
    if (IsKeyPressed(KEY_FOUR)) switchToScene(gLevels[WELCOME]);
    if (IsKeyPressed(KEY_FIVE)) switchToScene(gLevels[WIN]);
    if (IsKeyPressed(KEY_SIX)) switchToScene(gLevels[LOSE]);



    gCurrentScene->handleInput();
    // if      (IsKeyDown(KEY_A)) gCurrentScene->getState().xochitl->moveLeft();
    // else if (IsKeyDown(KEY_D)) gCurrentScene->getState().xochitl->moveRight();

    // if (IsKeyPressed(KEY_W) && 
    //     gCurrentScene->getState().xochitl->isCollidingBottom())
    // {
    //     gCurrentScene->getState().xochitl->jump();
    //     PlaySound(gCurrentScene->getState().jumpSound);
    // }

    // if (GetLength(gCurrentScene->getState().xochitl->getMovement()) > 1.0f) 
    //     gCurrentScene->getState().xochitl->normaliseMovement();

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update()
{
    // if (!gStarted)
    // {
    // gPreviousTicks = (float) GetTime();   
    //     return;
    // }

    if (gCurrentScene->getState().won) return;
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);

        // Vector2 cameraTarget = { gCurrentScene->getState().xochitl->getPosition().x, ORIGIN.y };
        // panCamera(&gCamera, &cameraTarget);

        
        // gLightPosition = gCurrentScene->getState().xochitl->getPosition();

        deltaTime -= FIXED_TIMESTEP;
    }
}

void render()
{
    BeginDrawing();
    gCurrentScene->render();
    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();

    // gShader.unload();

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        if (gCurrentScene->getState().gameOver) 
        {
            switchToScene(gLevels[LOSE]);

        }

        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
        {
            SceneID id = gCurrentScene->getState().nextSceneID;
            switchToScene(gLevels[id]);
        }

        render();
    }

    shutdown();

    return 0;
}
