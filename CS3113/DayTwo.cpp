#include "DayTwo.h"

DayTwo::DayTwo() : Scene{{0.0f, 0.0f}, "#000000"} {}

DayTwo::DayTwo(Vector2 origin, const char *bgHexCode)
    : Scene{origin, bgHexCode}
{}

DayTwo::~DayTwo() {shutdown();}

void DayTwo::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    createKitchen(LEVEL_WIDTH, LEVEL_HEIGHT, mFloorData, mLevelData);
    createChef(getTilePosition(7, 7));

    createStations(15); // make 15 empty slots
    addStation(0, MEAT_CRATE, 1, 2); // ind, type, col, row
    addStation(1, CARROT_CRATE, 2, 2);
    addStation(2, STOVE, 5, 5);
    addStation(3, STOVE, 7, 5);
    addStation(4, PLATE_STACK, 13, 2);
    addStation(5, DOOR, 11, 1);
    addStation(6, BOARD, 7, 2);
    addStation(7, BOARD, 8, 2);
    addStation(8, TRASH, 13, 7);
    addStation(9, COUNTER, 3, 2);
    addStation(10, COUNTER, 6, 2);
    addStation(11, CRATE_STACK, 9, 2);
    addStation(12, COUNTER, 4, 5);
    addStation(13, COUNTER, 6, 5);
    addStation(14, COUNTER, 8, 5);

    createPests(2);
    addPest(0, WANDERER, 2, 4);
    addPest(1, FOLLOWER, 13, 3);

    setUpDay(
        "assets/game/day2.png",
        "assets/game/goal2.png",
        {DINNER_PLATE, STEAK_PLATE, CARROT_PLATE, DINNER_PLATE, STEAK_PLATE, DINNER_PLATE, CARROT_PLATE}, // order list
        45.0f, // 45s order life span
        14.0f, // new order every 14s (faster than day 1)
        80, // $80 goal
        DAY_THREE // next scene after winning
    );
}

void DayTwo::update(float deltaTime)
{
    updateKitchen(deltaTime);
}

void DayTwo::render()
{
    renderKitchen();
}

void DayTwo::shutdown()
{
    shutdownKitchen();
}