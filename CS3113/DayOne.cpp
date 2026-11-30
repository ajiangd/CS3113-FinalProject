#include "DayOne.h"

DayOne::DayOne() : Scene{{0.0f, 0.0f}, "#000000"} {}

DayOne::DayOne(Vector2 origin, const char *bgHexCode)
    : Scene{origin, bgHexCode}
{}

DayOne::~DayOne() {shutdown();}

void DayOne::buildKitchen()
{
    createKitchen(LEVEL_WIDTH, LEVEL_HEIGHT, mFloorData, mLevelData);
    createChef(getTilePosition(7, 7));

    createStations(17);
    addStation(0, MEAT_CRATE, 2, 2);
    addStation(1, CARROT_CRATE, 3, 2);
    addStation(2, STOVE, 5, 2);
    addStation(3, STOVE, 6, 2);
    addStation(4, PLATE_STACK, 13, 2);
    addStation(5, DOOR, 11, 1);
    addStation(6, BOARD, 6, 5);
    addStation(7, BOARD, 8, 5);
    addStation(8, TRASH, 1, 7);
    addStation(9, COUNTER, 4, 2);
    addStation(10, COUNTER, 7, 2);
    addStation(11, COUNTER, 5, 5);
    addStation(12, COUNTER, 7, 5);
    addStation(13, CRATE_STACK, 9, 5);
    addStation(14, COUNTER, 1, 2);
    addStation(15, COUNTER, 8, 2);
    addStation(16, COUNTER, 9, 2);
}

void DayOne::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    buildKitchen();

    createPests(1);
    addPest(0, WANDERER, 12, 6);

    mPanelTexture = LoadTexture("assets/game/hint_panel.png");
    mCrateHintTexture = LoadTexture("assets/game/crate_hint.png");

    setUpDay(
        "assets/game/day1.png",
        "assets/game/goal1.png",
        {STEAK_PLATE, CARROT_PLATE, CARROT_PLATE, STEAK_PLATE, STEAK_PLATE, CARROT_PLATE},
        45.0f,
        15.0f,
        50,
        DAY_TWO
    );
}

void DayOne::update(float deltaTime)
{
    updateKitchen(deltaTime);
}

void DayOne::render()
{
    renderKitchen();

    if (mAnimationTime > CRATE_HINT_TIME || !mGameState.pests[0].isActive()) return;

    if (mGameState.heldItem == CRATE) renderArrow(mGameState.pests[0].getPosition());
    else renderArrow(mGameState.stations[13].position);

    float width = mCrateHintTexture.width * 0.5f;

    if (width > 700.0f) width = 700.0f;

    renderImage(mPanelTexture, 760.0f, {mOrigin.x, 552.0f});
    renderImage(mCrateHintTexture, width, {mOrigin.x, 552.0f});
}

void DayOne::shutdown()
{
    UnloadTexture(mPanelTexture);
    UnloadTexture(mCrateHintTexture);

    mPanelTexture = {};
    mCrateHintTexture = {};

    shutdownKitchen();
}