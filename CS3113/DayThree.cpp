#include "DayThree.h"

DayThree::DayThree() : Scene{{0.0f, 0.0f}, "#000000"} {}

DayThree::DayThree(Vector2 origin, const char *bgHexCode)
    : Scene{origin, bgHexCode}
{}

DayThree::~DayThree() {shutdown();}

void DayThree::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    createKitchen(LEVEL_WIDTH, LEVEL_HEIGHT, mFloorData, mLevelData);
    createChef(getTilePosition(7, 7));

    createStations(16); // create 16 empty slots
    addStation(0, MEAT_CRATE, 12, 2); // ind, type, col, row
    addStation(1, CARROT_CRATE, 13, 2);
    addStation(2, STOVE, 8, 5);
    addStation(3, STOVE, 9, 5);
    addStation(4, PLATE_STACK, 1, 2);
    addStation(5, DOOR, 5, 1);
    addStation(6, BOARD, 8, 2);
    addStation(7, BOARD, 10, 2);
    addStation(8, TRASH, 1, 7);
    addStation(9, COUNTER, 2, 2);
    addStation(10, COUNTER, 3, 2);
    addStation(11, COUNTER, 7, 2);
    addStation(12, COUNTER, 9, 2);
    addStation(13, CRATE_STACK, 11, 2);
    addStation(14, COUNTER, 7, 5);
    addStation(15, COUNTER, 10, 5);

    createPests(3);
    addPest(0, WANDERER, 3, 4); // mouse wanderer
    addPest(1, FOLLOWER, 1, 3); // rat follower
    addPest(2, LERPER, 13, 4); // fly lerper

    setUpDay(
        "assets/game/day3.png",
        "assets/game/goal3.png",
        {DINNER_PLATE, DINNER_PLATE, STEAK_PLATE, DINNER_PLATE, CARROT_PLATE, DINNER_PLATE}, // order list
        40.0f, // 40s order life span
        12.0f, // new order very 12s (even faster)
        100, // $100 goal
        WIN_SCENE // next scene after winning
    );
}

void DayThree::update(float deltaTime)
{
    updateKitchen(deltaTime);
}

void DayThree::render()
{
    renderKitchen();
}

void DayThree::shutdown()
{
    shutdownKitchen();
}