#include "Scene.h"

Scene::Scene() : mGameState{}, mOrigin{} {}

Scene::Scene(Vector2 origin, const char *bgHexCode)
    : mGameState{}, mOrigin{origin}, mBGColourHexCode{bgHexCode}
{}

void Scene::renderImage(Texture2D texture, float width, Vector2 centre)
{
    renderFrame(texture, 0, 1, 1, width, centre);
}

void Scene::renderFrame(Texture2D texture, int index, int rows, int cols, float width, Vector2 centre)
{
    Rectangle textureArea = getUVRectangle(&texture, index, rows, cols);

    float height = width * textureArea.height / textureArea.width;

    Rectangle destinationArea = {centre.x, centre.y, width, height};

    Vector2 originOffset = {width / 2.0f, height / 2.0f};

    DrawTexturePro(texture, textureArea, destinationArea, originOffset, 0.0f, WHITE);
}

void Scene::renderBar(float progress, Vector2 centre, Color colour)
{
    renderImage(mBarBackTexture, 64.0f, centre);

    Rectangle textureArea = {
        0.0f, 0.0f,
        static_cast<float>(mBarFillTexture.width),
        static_cast<float>(mBarFillTexture.height)
    };

    Rectangle destinationArea = {centre.x - 30.0f, centre.y - 3.0f, 60.0f * progress, 6.0f};

    DrawTexturePro(mBarFillTexture, textureArea, destinationArea, {0.0f, 0.0f}, 0.0f, colour);
}

void Scene::renderArrow(Vector2 target)
{
    float bounce = static_cast<int>(mAnimationTime * 4.0f) % 2 * 6.0f; // how long the day has been running amplified by 4, mod 2 to make it go up and down, going between 0 and 6 pixels.

    renderImage(mArrowTexture, 40.0f, {target.x, target.y - 64.0f - bounce});
}

Vector2 Scene::getTilePosition(int col, int row)
{
    return {
        mGameState.map->getLeftBoundary() + col * TILE_DIMENSION + TILE_DIMENSION / 2.0f,
        mGameState.map->getTopBoundary() + row * TILE_DIMENSION + TILE_DIMENSION / 2.0f
    };
}

void Scene::createKitchen(int width, int height, unsigned int *floorData, unsigned int *levelData)
{
    for (int row = 0; row < height; row++)
        for (int col = 0; col < width; col++)
            floorData[row * width + col] = 1 + row % 3;

    mGameState.floor = new Map(
        width, height,
        floorData,
        "assets/game/kitchen_tiles.png",
        TILE_DIMENSION,
        4, 4,
        mOrigin
    );

    mGameState.map = new Map(
        width, height,
        levelData,
        "assets/game/kitchen_tiles.png",
        TILE_DIMENSION,
        4, 4,
        mOrigin
    );

    mStationTextures[MEAT_CRATE] = LoadTexture("assets/game/meat_crate.png");
    mStationTextures[CARROT_CRATE] = LoadTexture("assets/game/carrot_crate.png");
    mStationTextures[PLATE_STACK] = LoadTexture("assets/game/plates.png");
    mStationTextures[CRATE_STACK] = LoadTexture("assets/game/crate_stack.png");
    mStationTextures[STOVE] = LoadTexture("assets/game/stove.png");
    mStationTextures[BOARD] = LoadTexture("assets/game/board.png");
    mStationTextures[TRASH] = LoadTexture("assets/game/trash.png");
    mStationTextures[DOOR] = LoadTexture("assets/game/door.png");

    mFoodTexture = LoadTexture("assets/game/food.png");
    mFireTexture = LoadTexture("assets/game/fire.png");
    mBarBackTexture = LoadTexture("assets/game/bar_back.png");
    mBarFillTexture = LoadTexture("assets/game/bar_fill.png");

    mGameState.sizzleSound = LoadSound("assets/game/sizzle.wav");
    mGameState.chopSound = LoadSound("assets/game/chop.wav");
    mGameState.trashSound = LoadSound("assets/game/trash.wav");
    mGameState.dingSound = LoadSound("assets/game/ding.wav");
    mGameState.buzzerSound = LoadSound("assets/game/buzzer.wav");

    mTicketTexture = LoadTexture("assets/game/ticket.png");
    mHeartsTexture = LoadTexture("assets/game/hearts.png");
    mDigitsTexture = LoadTexture("assets/game/digits.png");
    mArrowTexture = LoadTexture("assets/game/arrow.png");
    mDollarTexture = LoadTexture("assets/game/dollar.png");

    mGameState.heldItem = NO_ITEM;
    mGameState.money = 0;
    mGameState.lives = MAX_LIVES;
    mAnimationTime = 0.0f;

    mGameState.pests = nullptr;
    mGameState.crates = nullptr;
    mGameState.pestCount = 0;
}

void Scene::createChef(Vector2 position)
{
    std::map<Direction, std::vector<int>> chefAnimationAtlas = {
        {RIGHT, {0, 1, 2, 3, 4, 5, 6}},
        {LEFT, {7, 8, 9, 10, 11, 12, 13}}
    };

    mGameState.chef = new Entity(
        position,
        {60.0f, 60.0f},
        "assets/game/chef.png",
        ATLAS,
        {2, 7},
        chefAnimationAtlas,
        PLAYER
    );

    mGameState.chef->setColliderDimensions({36.0f, 48.0f});
    mGameState.chef->setSpeed(250);
    mGameState.chef->setFrameSpeed(12);
}

void Scene::createStations(int count)
{
    mGameState.stationCount = count;
    mGameState.stations = new Station[count];
}

void Scene::addStation(int index, StationType type, int col, int row)
{
    mGameState.stations[index] = {type, getTilePosition(col, row), NO_ITEM, 0.0f};
}

void Scene::createPests(int count)
{
    mGameState.pestCount = count;
    mGameState.pests = new Entity[count];
    mGameState.crates = new Entity[count];

    for (int i = 0; i < count; i++)
    {
        mGameState.crates[i].setColliderDimensions({44.0f, 36.0f});
        mGameState.crates[i].deactivate();
    }
}

void Scene::addPest(int index, AIType type, int col, int row)
{
    Entity *pest = &mGameState.pests[index];

    mPestSpawns[index] = getTilePosition(col, row);

    pest->setPosition(mPestSpawns[index]);
    pest->setEntityType(NPC);
    pest->setAIType(type);
    pest->setTextureType(ATLAS);
    pest->setFrameSpeed(10);

    if (type == LERPER)
    {
        pest->setTexture("assets/game/fly.png");
        pest->setSpriteSheetDimensions({2, 10});
        pest->setAnimationAtlas({
            {RIGHT, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {LEFT, {10, 11, 12, 13, 14, 15, 16, 17, 18, 19}}
        });
        pest->setScale({72.0f, 54.0f});
        pest->setColliderDimensions({28.0f, 22.0f});
        pest->setLerpFactor(0.5f);
        pest->setAIState(FOLLOWING);
        return;
    }

    pest->setTexture(type == WANDERER ? "assets/game/mouse.png" : "assets/game/rat.png");
    pest->setSpriteSheetDimensions({4, 3});
    pest->setAnimationAtlas({
        {UP, {0, 1, 2}},
        {RIGHT, {3, 4, 5}},
        {DOWN, {6, 7, 8}},
        {LEFT, {9, 10, 11}}
    });

    if (type == WANDERER)
    {
        pest->setScale({52.0f, 52.0f});
        pest->setColliderDimensions({24.0f, 24.0f});
        pest->setSpeed(50);
    }
    else
    {
        pest->setScale({56.0f, 56.0f});
        pest->setColliderDimensions({32.0f, 32.0f});
        pest->setSpeed(50);
        pest->setAIState(WALKING);
    }
}

Station *Scene::getNearestStation()
{
    Station *nearest = nullptr;
    float nearestDistance = REACH_DISTANCE; // starts at 90 since anything more than 90px away can't win. checks if it's within reach

    for (int i = 0; i < mGameState.stationCount; i++)
    {
        float distance = Vector2Distance(mGameState.chef->getPosition(), mGameState.stations[i].position);

        if (distance < nearestDistance) // if one station is closer than the station before, set it as the new closest
        {
            nearest = &mGameState.stations[i];
            nearestDistance = distance;
        }
    }

    return nearest;
}

Item Scene::combine(Item first, Item second)
{
    if (first == PLATE && second == COOKED_STEAK) return STEAK_PLATE;
    if (first == PLATE && second == CHOPPED_CARROTS) return CARROT_PLATE;
    if (first == STEAK_PLATE && second == CHOPPED_CARROTS) return DINNER_PLATE;
    if (first == CARROT_PLATE && second == COOKED_STEAK) return DINNER_PLATE;

    bool firstIsPlate = first == PLATE || first == STEAK_PLATE || first == CARROT_PLATE;
    bool secondIsPlate = second == PLATE || second == STEAK_PLATE || second == CARROT_PLATE;

    if (secondIsPlate && !firstIsPlate) return combine(second, first); // is the second item a plate and the first one not? if so, they swap values. recursive call.

    return NO_ITEM; // otherwise, they can't be combined. ex: carrot + steak, plate + burnt steak, plate + plate.
}

void Scene::interact()
{
    if (mEndTimer > 0.0f) return;

    if (mGameState.heldItem == CRATE)
    {
        for (int i = 0; i < mGameState.pestCount; i++)
        {
            Entity *pest = &mGameState.pests[i];

            if (pest->isActive() && Vector2Distance(mGameState.chef->getPosition(), pest->getPosition()) < THROW_DISTANCE)
            {
                pest->deactivate();
                mGameState.crates[i].setPosition(pest->getPosition());
                mGameState.crates[i].activate();
                mGameState.heldItem = NO_ITEM;
                return;
            }
        }
    }

    Station *station = getNearestStation();

    if (station == nullptr) return;

    Item held = mGameState.heldItem;

    switch (station->type)
    {
    case MEAT_CRATE:
        if (held == NO_ITEM) mGameState.heldItem = RAW_STEAK;
        break;

    case CARROT_CRATE:
        if (held == NO_ITEM) mGameState.heldItem = CARROT;
        break;

    case CRATE_STACK:
        if (held == NO_ITEM) mGameState.heldItem = CRATE;
        break;

    case PLATE_STACK:
        if (held == NO_ITEM) mGameState.heldItem = PLATE;
        else if (held == COOKED_STEAK) mGameState.heldItem = STEAK_PLATE;
        else if (held == CHOPPED_CARROTS) mGameState.heldItem = CARROT_PLATE;
        break;

    case STOVE:
        if (held == RAW_STEAK && station->item == NO_ITEM)
        {
            station->item = RAW_STEAK;
            station->timer = 0.0f;
            mGameState.heldItem = NO_ITEM;
            PlaySound(mGameState.sizzleSound);
        }
        else if (held == PLATE && station->item == COOKED_STEAK)
        {
            station->item = NO_ITEM;
            mGameState.heldItem = STEAK_PLATE;
        }
        else if (held == CARROT_PLATE && station->item == COOKED_STEAK)
        {
            station->item = NO_ITEM;
            mGameState.heldItem = DINNER_PLATE;
        }
        else if (held == NO_ITEM && (station->item == COOKED_STEAK || station->item == BURNT_STEAK))
        {
            mGameState.heldItem = station->item;
            station->item = NO_ITEM;
        }
        break;

    case BOARD:
        if (held == CARROT && station->item == NO_ITEM)
        {
            station->item = CARROT;
            station->timer = 0.0f;
            mGameState.heldItem = NO_ITEM;
            PlaySound(mGameState.chopSound);
        }
        else if (held == PLATE && station->item == CHOPPED_CARROTS)
        {
            station->item = NO_ITEM;
            mGameState.heldItem = CARROT_PLATE;
        }
        else if (held == STEAK_PLATE && station->item == CHOPPED_CARROTS)
        {
            station->item = NO_ITEM;
            mGameState.heldItem = DINNER_PLATE;
        }
        else if (held == NO_ITEM && station->item == CHOPPED_CARROTS)
        {
            station->item = NO_ITEM;
            mGameState.heldItem = CHOPPED_CARROTS;
        }
        break;

    case TRASH:
        if (held != NO_ITEM)
        {
            mGameState.heldItem = NO_ITEM;
            station->timer = TRASH_TIME;
            PlaySound(mGameState.trashSound);
        }
        break;

    case COUNTER:
        if (held != NO_ITEM && station->item == NO_ITEM)
        {
            station->item = held;
            mGameState.heldItem = NO_ITEM;
        }
        else if (held == NO_ITEM && station->item != NO_ITEM)
        {
            mGameState.heldItem = station->item;
            station->item = NO_ITEM;
        }
        else if (combine(held, station->item) != NO_ITEM)
        {
            station->item = combine(held, station->item);
            mGameState.heldItem = NO_ITEM;
        }
        break;

    case DOOR:
        if (serve(held))
        {
            mGameState.heldItem = NO_ITEM;
            station->timer = DOOR_TIME;
            PlaySound(mGameState.dingSound);
        }
        break;

    default:
        break;
    }
}

void Scene::updateStation(Station *station, float deltaTime)
{
    if (station->type == STOVE && (station->item == RAW_STEAK || station->item == COOKED_STEAK || station->item == BURNT_STEAK))
    {
        station->timer += deltaTime; // count up at the stove, measures how long things have been cooking for

        if (station->timer >= BURN_TIME) station->item = BURNT_STEAK; // if exceeds burn time, steak is burnt
        else if (station->timer >= COOK_TIME) station->item = COOKED_STEAK; // if exceeds cook time, steak is cooked
    }
    else if (station->type == BOARD && station->item == CARROT)
    {
        station->timer += deltaTime; // count up at the cutting board. measures how long things have been chopped for

        if (station->timer >= CHOP_TIME) station->item = CHOPPED_CARROTS; // if exceeds chop time, carrots are chopped
    }
    else if ((station->type == TRASH || station->type == DOOR) && station->timer > 0.0f)
    {
        station->timer -= deltaTime; // count down at the door or trashcan since they measure how much longer they should stay open.
    }
}

void Scene::renderStation(Station *station)
{
    Vector2 position = station->position;
    Vector2 surface = {position.x, position.y - COUNTER_OFFSET};

    if (station->type != COUNTER)
    {
        Texture2D texture = mStationTextures[station->type];

        switch (station->type)
        {
        case STOVE:
            renderImage(texture, 60.0f, {position.x, position.y - 8.0f});
            break;

        case TRASH:
            renderFrame(texture, station->timer > 0.0f ? 0 : 3, 1, 4, 34.0f, {position.x, position.y - 4.0f});
            break;

        case DOOR:
            renderFrame(texture, station->timer > 0.0f ? 2 : 0, 1, 3, 96.0f, {position.x, position.y + 8.0f});
            break;

        default:
            renderImage(texture, 56.0f, surface);
            break;
        }
    }

    if (station->item == NO_ITEM) return;

    renderFrame(mFoodTexture, station->item, 1, 10, 56.0f, surface);

    if (station->type == COUNTER) return;

    Vector2 barPosition = {position.x, surface.y - 40.0f};

    if (station->item == RAW_STEAK)
        renderBar(station->timer / COOK_TIME, barPosition, GREEN);
    else if (station->item == COOKED_STEAK)
        renderBar(1.0f - (station->timer - COOK_TIME) / (BURN_TIME - COOK_TIME), barPosition, ColorFromHex("#E03C31"));
    else if (station->item == CARROT)
        renderBar(station->timer / CHOP_TIME, barPosition, GREEN);
    else if (station->item == BURNT_STEAK && station->timer < BURN_TIME + FIRE_TIME)
        renderFrame(mFireTexture, static_cast<int>(mAnimationTime * 8.0f) % 3, 1, 3, 40.0f, {position.x, surface.y - 12.0f});
}

void Scene::setUpDay(const char *dayFilepath, const char *goalFilepath, std::vector<Item> orderList, float timeLimit, float interval, int goal, SceneID nextDay)
{
    mDayTexture = LoadTexture(dayFilepath);
    mGoalTexture = LoadTexture(goalFilepath);
    mOrderList = orderList;
    mOrderTimeLimit = timeLimit;
    mOrderInterval = interval;
    mMoneyGoal = goal;
    mNextDay = nextDay;
    mEndTimer = 0.0f;

    mNextOrder = 0;
    mOrderTimer = 0.0f;

    for (int i = 0; i < MAX_ORDERS; i++) mGameState.orders[i].active = false;

    addOrder();
}

int Scene::getPrice(Item dish)
{
    switch (dish)
    {
    case STEAK_PLATE:
        return 10;
    case CARROT_PLATE:
        return 6;
    case DINNER_PLATE:
        return 20;
    default:
        return 0;
    }
}

void Scene::addOrder()
{
    for (int i = 0; i < MAX_ORDERS; i++)
    {
        if (!mGameState.orders[i].active)
        {
            mGameState.orders[i].dish = mOrderList[mNextOrder % mOrderList.size()]; // wraps around to dish 0 after it runs out of dishes in the list.
            mGameState.orders[i].timeLeft = mOrderTimeLimit;
            mGameState.orders[i].active = true;
            mNextOrder++;
            return;
        }
    }
}

bool Scene::serve(Item dish)
{
    Order *match = nullptr;

    for (int i = 0; i < MAX_ORDERS; i++)
    {
        Order *order = &mGameState.orders[i];

        if (order->active && order->dish == dish && (match == nullptr || order->timeLeft < match->timeLeft))
            match = order; // matches order to the most urgent ticket
    }

    if (match == nullptr) return false;

    match->active = false;
    mGameState.money += getPrice(dish);

    if (mGameState.money >= mMoneyGoal) mEndTimer = END_DELAY;

    return true;
}

void Scene::updateOrders(float deltaTime)
{
    int activeCount = 0;

    for (int i = 0; i < MAX_ORDERS; i++)
    {
        Order *order = &mGameState.orders[i];

        if (!order->active) continue;

        order->timeLeft -= deltaTime; // count down by 1/60s

        if (order->timeLeft <= 0.0f) // if ran out of time, order no longer active
        {
            order->active = false;
            mGameState.lives--; // lose one life
            PlaySound(mGameState.buzzerSound); // sound the buzzer

            if (mGameState.lives <= 0) mGameState.nextSceneID = LOSE_SCENE; // if out of lives, game over
        }
        else activeCount++;
    }

    mOrderTimer += deltaTime; // counts time since last order

    if (mOrderTimer >= mOrderInterval || activeCount == 0)
    {
        mOrderTimer = 0.0f; // timer resets to 0
        addOrder(); // new order is added when every ticket is cleared or when enough time has passed. if no slots available, nothing is added
    }
}

void Scene::renderNumber(int number, Vector2 rightEdge, float digitWidth)
{
    float x = rightEdge.x - digitWidth / 2.0f;

    do
    {
        renderFrame(mDigitsTexture, number % 10, 1, 10, digitWidth, {x, rightEdge.y}); // mod by 10 to draw the last digit before expanding leftwards
        x -= digitWidth * 0.8f; // expand leftwards
        number /= 10; // get the next digit
    }
    while (number > 0); // keeps going until no more digits left

    renderImage(mDollarTexture, digitWidth, {x, rightEdge.y});
}

void Scene::renderHUD()
{
    for (int i = 0; i < MAX_LIVES; i++)
        renderFrame(mHeartsTexture, i < mGameState.lives ? 0 : 12, 1, 13, 32.0f, {44.0f + i * 36.0f, 44.0f}); // draws 3 hearts

    for (int i = 0; i < MAX_ORDERS; i++)
    {
        Order order = mGameState.orders[i];

        if (!order.active) continue;

        Vector2 centre = {250.0f + i * 100.0f, 76.0f}; // each tickets spot is 100px away from another
        float progress = order.timeLeft / mOrderTimeLimit; // how much time is left

        renderImage(mTicketTexture, 84.0f, centre);
        renderFrame(mFoodTexture, order.dish, 1, 10, 60.0f, {centre.x, centre.y + 2.0f});
        renderBar(progress, {centre.x, centre.y + 30.0f}, progress > 0.5f ? GREEN : progress > 0.25f ? ColorFromHex("#F28C28") : ColorFromHex("#E03C31")); // timer bar
    }

    renderNumber(mGameState.money, {960.0f, 62.0f}, 40.0f); // money earned
    renderBar(mGameState.money < mMoneyGoal ? static_cast<float>(mGameState.money) / mMoneyGoal : 1.0f, {912.0f, 90.0f}, ColorFromHex("#F5C542")); // money progress bar

    if (mAnimationTime < DAY_LABEL_TIME) // how long the day has been running
    {
        renderImage(mDayTexture, 420.0f, mOrigin);
        renderImage(mGoalTexture, mGoalTexture.width * 0.6f, {mOrigin.x, mOrigin.y + 100.0f});
    }
}

float Scene::getDanger()
{
    float lowest = 1.0f; // current smallest share of time left so far

    for (int i = 0; i < MAX_ORDERS; i++)
    {
        Order order = mGameState.orders[i];

        if (order.active && order.timeLeft / mOrderTimeLimit < lowest) lowest = order.timeLeft / mOrderTimeLimit; // if another order has a more urgent timer than lowest, set as the new lowest
    }

    return 1.0f - lowest; // returns how much time was spent. more time spent = more danger
}

void Scene::updateKitchen(float deltaTime)
{
    if (mEndTimer > 0.0f) // if end timer > 0, everything freezes and moves onto next day
    {
        mEndTimer -= deltaTime;

        if (mEndTimer <= 0.0f) mGameState.nextSceneID = mNextDay;

        return;
    }

    mAnimationTime += deltaTime; // how long the day has been running

    updateOrders(deltaTime); // timers count down, hearts lost, new orders arrive

    mGameState.chef->update(deltaTime, nullptr, mGameState.map, mGameState.crates, mGameState.pestCount);

    for (int i = 0; i < mGameState.stationCount; i++)
        updateStation(&mGameState.stations[i], deltaTime); // steaks cook and burn, carrots chop, trash and door open/close

    for (int i = 0; i < mGameState.pestCount; i++)
    {
        Entity *pest = &mGameState.pests[i];

        if (!pest->isActive()) continue; // means pest is trapped under a crate

        pest->update(deltaTime, mGameState.chef, mGameState.map, mGameState.crates, mGameState.pestCount); // pests wander, follow, or lerp
        
        if (pest->isColliding(mGameState.chef)) // pests collide and make you drop your things
        {
            if (mGameState.heldItem != NO_ITEM && mGameState.heldItem != CRATE)
            {
                mGameState.heldItem = NO_ITEM;
                PlaySound(mGameState.trashSound);
            }

            pest->setPosition(mPestSpawns[i]);
        }
    }
}

void Scene::renderKitchen()
{
    if (mShader != nullptr) // shader enabled
    {
        mShader->setFloat("time", mAnimationTime); // shader needs time
        mShader->setFloat("danger", getDanger()); // shadr needs danger value
        mShader->begin();
    }

    // bottom layers
    mGameState.floor->render();
    mGameState.map->render();

    // each station and what's on it
    for (int i = 0; i < mGameState.stationCount; i++)
        renderStation(&mGameState.stations[i]);

    for (int i = 0; i < mGameState.pestCount; i++)
    {
        if (mGameState.pests[i].isActive()) mGameState.pests[i].render(); // active pests draw themselves
        else renderFrame(mFoodTexture, CRATE, 1, 10, 56.0f, mGameState.crates[i].getPosition()); // otherwise there is a crate over them
    }

    mGameState.chef->render(); // draw chef

    if (mGameState.heldItem != NO_ITEM) // if hands are not empty,
    {
        Vector2 chefPosition = mGameState.chef->getPosition();

        renderFrame(mFoodTexture, mGameState.heldItem, 1, 10, 44.0f, {chefPosition.x, chefPosition.y - 40.0f}); // draw item in hands above the chef's head
    }

    if (mShader != nullptr) mShader->end(); // disable shader

    renderHUD(); // render heads up dislpay last so shader doesn't cover it
}

void Scene::shutdownKitchen()
{
    if (mGameState.map == nullptr) return;

    delete mGameState.chef;
    delete mGameState.floor;
    delete mGameState.map;
    delete[] mGameState.stations;
    delete[] mGameState.pests;
    delete[] mGameState.crates;

    mGameState.chef = nullptr;
    mGameState.floor = nullptr;
    mGameState.map = nullptr;
    mGameState.stations = nullptr;
    mGameState.stationCount = 0;
    mGameState.pests = nullptr;
    mGameState.pestCount = 0;
    mGameState.crates = nullptr;

    for (std::pair<const StationType, Texture2D> &entry : mStationTextures)
        UnloadTexture(entry.second);

    mStationTextures.clear();

    UnloadTexture(mFoodTexture);
    UnloadTexture(mFireTexture);
    UnloadTexture(mBarBackTexture);
    UnloadTexture(mBarFillTexture);
    UnloadTexture(mTicketTexture);
    UnloadTexture(mHeartsTexture);
    UnloadTexture(mDigitsTexture);
    UnloadTexture(mDayTexture);
    UnloadTexture(mArrowTexture);
    UnloadTexture(mDollarTexture);
    UnloadTexture(mGoalTexture);

    UnloadSound(mGameState.sizzleSound);
    UnloadSound(mGameState.chopSound);
    UnloadSound(mGameState.trashSound);
    UnloadSound(mGameState.dingSound);
    UnloadSound(mGameState.buzzerSound);
}