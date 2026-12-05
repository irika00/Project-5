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

Camera2D gCamera = { 0 };
ShaderProgram gShader;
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

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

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
    // if (gCurrentScene->getState().won)
    // {
    //     if (IsKeyPressed(KEY_Q) || WindowShouldClose())
    //         gAppStatus = TERMINATED;
    //     return;
    // }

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
    // if (!gStarted)
    // {
        // BeginDrawing();
        // ClearBackground(BLACK);

        // DrawText("CAT GARDEN",                              400, 200, 60, WHITE);
        // DrawText("Drag cards onto grass to plant fruit.",   400, 300, 28, WHITE);
        // DrawText("Feed cats until full. Don't let one reach the left edge!", 400, 340, 28, WHITE);
        // DrawText("Right-click or ESC cancels a drag.",      400, 380, 28, WHITE);
        // DrawText("Press ENTER to start",                    400, 480, 36, GREEN);

        // EndDrawing();
    //     return;
    // }
    BeginDrawing();
    if (gCurrentScene == gLevels[WELCOME] || gCurrentScene == gLevels[WIN] || gCurrentScene == gLevels[LOSE])
    {
        gCurrentScene->render();          // no camera
    }
    else
    {
        gShader.begin();

        gShader.setVector2("lightPosition", gLightPosition);
        gCurrentScene->render();

        gShader.end();

        // if (gCurrentScene->getState().won)
        // {
            // DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Color{ 0, 0, 0, 150 });

            // const char *win = "YOU WIN!";
            // DrawText(win, (SCREEN_WIDTH - MeasureText(win, 80)) / 2, 300, 80, GOLD);

            // const char *sub = "Press ENTER to quit";
            // DrawText(sub, (SCREEN_WIDTH - MeasureText(sub, 30)) / 2, 420, 30, WHITE);

        //     switchToScene(gLevels[LEVEL_B]);
        // }
        EndMode2D();

    }

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();

    gShader.unload();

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
