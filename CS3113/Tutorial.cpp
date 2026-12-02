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

    mStep = 0;

    for (int i = 0; i < STEP_COUNT; i++)
    {
        std::string filepath = "assets/game/hint" + std::to_string(i) + ".png";
        mHintTextures[i] = LoadTexture(filepath.c_str());
    }

    for (int i = 0; i < BURNT_HINT_COUNT; i++)
    {
        std::string filepath = "assets/game/burnt" + std::to_string(i) + ".png";
        mBurntHintTextures[i] = LoadTexture(filepath.c_str());
    }
}

bool Tutorial::isStepDone()
{
    Item held = mGameState.heldItem;
    Station *stations = mGameState.stations;

    switch (mStep)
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

Vector2 Tutorial::getStepTarget()
{
    Station *stations = mGameState.stations;

    switch (mStep)
    {
    case 0:
        return stations[0].position;
    case 1:
        return stations[2].position;
    case 2:
        return stations[1].position;
    case 3:
        return stations[6].position;
    case 4:
        return stations[4].position;
    case 5:
        for (int i = 0; i < mGameState.stationCount; i++)
            if (stations[i].type == COUNTER && (stations[i].item == PLATE || stations[i].item == STEAK_PLATE)) return stations[i].position;

        if (mGameState.heldItem == COOKED_STEAK) return stations[4].position;

        return stations[3].item != NO_ITEM ? stations[3].position : stations[2].position;
    case 6:
        return stations[7].item != NO_ITEM ? stations[7].position : stations[6].position;
    default:
        return stations[5].position;
    }
}

int Tutorial::getBurntStove()
{
    for (int i = 2; i <= 3; i++)
        if (mGameState.stations[i].item == BURNT_STEAK) return i;

    return -1;
}

bool Tutorial::isSteakGone()
{
    Item held = mGameState.heldItem;

    if (mStep != 5 || held == COOKED_STEAK || held == STEAK_PLATE || held == DINNER_PLATE) return false;

    for (int i = 0; i < mGameState.stationCount; i++)
    {
        Item item = mGameState.stations[i].item;

        if (item == RAW_STEAK || item == COOKED_STEAK || item == STEAK_PLATE || item == DINNER_PLATE) return false;
    }

    return true;
}

bool Tutorial::isFinished()
{
    return mGameState.money > 0;
}

void Tutorial::update(float deltaTime)
{
    if (isFinished()) return;

    updateKitchen(deltaTime);

    if (mStep < STEP_COUNT - 1 && isStepDone()) mStep++;
}

void Tutorial::render()
{
    renderKitchen();

    if (isFinished())
    {
        renderImage(mReadyTexture, 520.0f, {mOrigin.x, mOrigin.y - 40.0f});
        renderImage(mPromptTexture, 600.0f, {mOrigin.x, mOrigin.y + 60.0f});
        return;
    }

    Texture2D hint = mHintTextures[mStep];
    int burntStove = getBurntStove();

    if (mGameState.heldItem == BURNT_STEAK)
    {
        hint = mBurntHintTextures[1];
        renderArrow(mGameState.stations[TRASH_INDEX].position);
    }
    else if (burntStove != -1)
    {
        hint = mBurntHintTextures[0];
        renderArrow(mGameState.stations[burntStove].position);
    }
    else if (isSteakGone())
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