#include "Tutorial.h"

Tutorial::Tutorial() : DayOne{{0.0f, 0.0f}, "#000000"} {}

Tutorial::Tutorial(Vector2 origin, const char *bgHexCode)
    : DayOne{origin, bgHexCode}
{}

Tutorial::~Tutorial() {shutdown();}

void Tutorial::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    buildKitchen();

    setUpDay("assets/game/tutorial.png", "assets/game/goal_tutorial.png", {DINNER_PLATE}, 999.0f, 999.0f, 1, NO_SCENE);
    
    mReadyTexture = LoadTexture("assets/game/ready.png");
    mPromptTexture = LoadTexture("assets/game/start_day.png");
    mPanelTexture = LoadTexture("assets/game/hint_panel.png");

    mStep = 0; // start at step 0

    for (int i = 0; i < STEP_COUNT; i++) // load all hints in a loop
    {
        std::string filepath = "assets/game/hint" + std::to_string(i) + ".png";
        mHintTextures[i] = LoadTexture(filepath.c_str());
    }

    for (int i = 0; i < BURNT_HINT_COUNT; i++) // in case player burns the steak during tutorial
    {
        std::string filepath = "assets/game/burnt" + std::to_string(i) + ".png";
        mBurntHintTextures[i] = LoadTexture(filepath.c_str());
    }
}

bool Tutorial::isStepDone()
{
    Item held = mGameState.heldItem;
    Station *stations = mGameState.stations;

    switch (mStep) // each step checks what you're holding or what's on station
    {
    case 0:
        return held == RAW_STEAK;
    case 1:
        return stations[2].item != NO_ITEM || stations[3].item != NO_ITEM;
    case 2:
        return held == CARROT;
    case 3:
        return stations[6].item != NO_ITEM || stations[7].item != NO_ITEM;
    case 4:
        return held == PLATE;
    case 5:
        return held == STEAK_PLATE || held == DINNER_PLATE;
    case 6:
        return held == DINNER_PLATE;
    default:
        return false;
    }
}

Vector2 Tutorial::getStepTarget() // where hint arrow should point
{
    Station *stations = mGameState.stations;

    switch (mStep)
    {
    case 0:
        return stations[0].position; // the meat crate
    case 1:
        return stations[2].position; // first stove
    case 2:
        return stations[1].position; // carrot crate
    case 3:
        return stations[6].position; // first cutting board
    case 4:
        return stations[4].position; // plate stack
    case 5:
        for (int i = 0; i < mGameState.stationCount; i++) // if plate is on counter, point to plate
            if (stations[i].type == COUNTER && (stations[i].item == PLATE || stations[i].item == STEAK_PLATE)) return stations[i].position;

        if (mGameState.heldItem == COOKED_STEAK) return stations[4].position; // if holding cooked steak, point at plate stack

        return stations[3].item != NO_ITEM ? stations[3].position : stations[2].position; // else point to whichever stove has the steak
    case 6:
        return stations[7].item != NO_ITEM ? stations[7].position : stations[6].position; // point to whichever board has the carrot
    default:
        return stations[5].position; // door
    }
}

int Tutorial::getBurntStove()
{
    for (int i = 2; i <= 3; i++)
        if (mGameState.stations[i].item == BURNT_STEAK) return i; // returns stove with burnt steak

    return -1;
}

bool Tutorial::isSteakGone() // when the steak is trashed and needs to be redone
{
    Item held = mGameState.heldItem;

    if (mStep != 5 || held == COOKED_STEAK || held == STEAK_PLATE || held == DINNER_PLATE) return false;

    for (int i = 0; i < mGameState.stationCount; i++)
    {
        Item item = mGameState.stations[i].item;

        if (item == RAW_STEAK || item == COOKED_STEAK || item == STEAK_PLATE || item == DINNER_PLATE) return false;
    }

    return true; // steak gone
}

bool Tutorial::isFinished()
{
    return mGameState.money > 0; // earned money, served the steak dinner
}

void Tutorial::update(float deltaTime)
{
    if (isFinished()) return;

    updateKitchen(deltaTime); // kitchen freezes

    if (mStep < STEP_COUNT - 1 && isStepDone()) mStep++;
}

void Tutorial::render()
{
    renderKitchen();

    if (isFinished())
    {
        renderImage(mReadyTexture, 520.0f, {mOrigin.x, mOrigin.y - 40.0f}); // show "You're Ready" text
        renderImage(mPromptTexture, 600.0f, {mOrigin.x, mOrigin.y + 60.0f});
        return;
    }

    Texture2D hint = mHintTextures[mStep];
    int burntStove = getBurntStove();

    if (mGameState.heldItem == BURNT_STEAK) // holding burnt steak
    {
        hint = mBurntHintTextures[1];
        renderArrow(mGameState.stations[TRASH_INDEX].position);
    }
    else if (burntStove != -1) // burnt steak on the stove
    {
        hint = mBurntHintTextures[0];
        renderArrow(mGameState.stations[burntStove].position);
    }
    else if (isSteakGone()) // steak gone
    {
        hint = mBurntHintTextures[2];
        renderArrow(mGameState.heldItem == RAW_STEAK ? mGameState.stations[2].position : mGameState.stations[0].position);
    }
    else
    {
        renderArrow(getStepTarget());
    }

    float width = hint.width * 0.5f;

    if (width > 700.0f) width = 700.0f;

    renderImage(mPanelTexture, 760.0f, {mOrigin.x, 552.0f});
    renderImage(hint, width, {mOrigin.x, 552.0f});
}

void Tutorial::shutdown()
{
    for (int i = 0; i < STEP_COUNT; i++)
    {
        UnloadTexture(mHintTextures[i]);
        mHintTextures[i] = {};
    }

    for (int i = 0; i < BURNT_HINT_COUNT; i++)
    {
        UnloadTexture(mBurntHintTextures[i]);
        mBurntHintTextures[i] = {};
    }

    UnloadTexture(mReadyTexture);
    UnloadTexture(mPromptTexture);
    UnloadTexture(mPanelTexture);

    mReadyTexture = {};
    mPromptTexture = {};
    mPanelTexture = {};
    
    shutdownKitchen();
}