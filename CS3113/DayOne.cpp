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

    createStations(14);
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
}

void DayOne::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    buildKitchen();

    createPests(1);
    addPest(0, WANDERER, 12, 6);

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
}

void DayOne::shutdown()
{
    shutdownKitchen();
}