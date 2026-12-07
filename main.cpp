/**
* Author: Ashley Jiang
* Assignment: Order Up!
* Date due: 12/7/26, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/MenuScene.h"
#include "CS3113/Tutorial.h"
#include "CS3113/DayTwo.h"
#include "CS3113/DayThree.h"
#include "CS3113/WinScene.h"
#include "CS3113/LoseScene.h"

constexpr int SCREEN_WIDTH = 1000;
constexpr int SCREEN_HEIGHT = 600;
constexpr int FPS = 120;

constexpr Vector2 ORIGIN = {SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

AppStatus gAppStatus = RUNNING;
float gPreviousTicks = 0.0f;
float gTimeAccumulator = 0.0f;

Scene *gCurrentScene = nullptr;
SceneID gCurrentSceneID = NO_SCENE;
std::map<SceneID, Scene *> gLevels = {};

Music gBackgroundMusic;
int gCurrentTrack = -1;

const char *MUSIC_FILEPATHS[] = {"assets/game/bgm.ogg", "assets/game/cooking.ogg", "assets/game/umami.ogg"};

ShaderProgram gShader;

int getTrack(SceneID id);
void switchToScene(SceneID id);
void initialise();
void processInput();
void update();
void render();
void shutdown();

int getTrack(SceneID id)
{
    if (id == MENU_SCENE || id == TUTORIAL || id == DAY_ONE) return 1; 
    if (id == DAY_THREE) return 2;

    return 0; // original track
}

void switchToScene(SceneID id)
{
    if (gCurrentScene) gCurrentScene->shutdown();

    int track = getTrack(id);

    if (track != gCurrentTrack)
    {
        if (gCurrentTrack != -1) UnloadMusicStream(gBackgroundMusic);

        gBackgroundMusic = LoadMusicStream(MUSIC_FILEPATHS[track]);
        SetMusicVolume(gBackgroundMusic, 0.5f); // play new track at half volume
        PlayMusicStream(gBackgroundMusic);
        gCurrentTrack = track;
    }

    gCurrentScene = gLevels[id]; // point to new scene
    gCurrentSceneID = id;
    gCurrentScene->initialise();
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Order Up!");
    InitAudioDevice();

    gLevels[MENU_SCENE] = new MenuScene(ORIGIN, "#F3E3C3");
    gLevels[TUTORIAL] = new Tutorial(ORIGIN, "#2B1A12");
    gLevels[DAY_ONE] = new DayOne(ORIGIN, "#2B1A12");
    gLevels[DAY_TWO] = new DayTwo(ORIGIN, "#2B1A12");
    gLevels[DAY_THREE] = new DayThree(ORIGIN, "#2B1A12");
    gLevels[WIN_SCENE] = new WinScene(ORIGIN, "#F3E3C3");
    gLevels[LOSE_SCENE] = new LoseScene(ORIGIN, "#F3E3C3");

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        entry.second->setShader(&gShader); // give every scene a pointer to shader

    switchToScene(MENU_SCENE);

    SetTargetFPS(FPS);
}

void processInput()
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;

    if (IsKeyPressed(KEY_ENTER))
    {
        if (gCurrentSceneID == MENU_SCENE) switchToScene(TUTORIAL);
        else if (gCurrentSceneID == TUTORIAL && gCurrentScene->getState().money > 0) switchToScene(DAY_ONE); // switch to day one only after serving the dinner
        else if (gCurrentSceneID == WIN_SCENE || gCurrentSceneID == LOSE_SCENE) switchToScene(MENU_SCENE);
    }

    if (IsKeyPressed(KEY_ONE)) switchToScene(DAY_ONE);
    if (IsKeyPressed(KEY_TWO)) switchToScene(DAY_TWO);
    if (IsKeyPressed(KEY_THREE)) switchToScene(DAY_THREE);

    Entity *chef = gCurrentScene->getState().chef;

    if (chef == nullptr) return; // if the scene has no chef, stop

    if (IsKeyPressed(KEY_SPACE)) gCurrentScene->interact();

    Direction facing = chef->getDirection(); // note where chef is facing

    chef->resetMovement();

    if (IsKeyDown(KEY_W)) chef->moveUp();
    else if (IsKeyDown(KEY_S)) chef->moveDown();

    if (IsKeyDown(KEY_A)) chef->moveLeft();
    else if (IsKeyDown(KEY_D)) chef->moveRight();

    if (chef->getDirection() == UP || chef->getDirection() == DOWN)
        chef->setDirection(facing); // if facing up/down, put original left/right facing

    if (GetLength(chef->getMovement()) > 1.0f) chef->normaliseMovement(); // prevents diagonal movement from being faster
}

void update()
{
    float ticks = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        UpdateMusicStream(gBackgroundMusic);

        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;
    }

    gTimeAccumulator = deltaTime;
}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(gCurrentScene->getBGColourHexCode()));

    gCurrentScene->render();

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;

    gLevels.clear();

    UnloadMusicStream(gBackgroundMusic);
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

        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
            switchToScene(gCurrentScene->getState().nextSceneID);

        render();
    }

    shutdown();

    return 0;
}