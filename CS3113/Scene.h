#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"
#include "Shader.h"

enum Item {NO_ITEM = -1, RAW_STEAK, COOKED_STEAK, BURNT_STEAK, CARROT, CHOPPED_CARROTS, PLATE, STEAK_PLATE, CARROT_PLATE, DINNER_PLATE, CRATE};
enum StationType {MEAT_CRATE, CARROT_CRATE, PLATE_STACK, STOVE, BOARD, TRASH, DOOR, COUNTER, CRATE_STACK};

constexpr int MAX_ORDERS = 3;
constexpr int MAX_PESTS = 3;

struct Order
{
    Item dish;
    float timeLeft;
    bool active;
};

struct Station
{
    StationType type;
    Vector2 position;
    Item item;
    float timer;
};

struct GameState
{
    Entity *chef;
    Map *floor;
    Map *map;

    Station *stations;
    int stationCount;

    Entity *pests;
    Entity *crates;
    int pestCount;

    Item heldItem;

    Order orders[MAX_ORDERS];
    int money;
    int lives;

    Sound sizzleSound;
    Sound chopSound;
    Sound trashSound;
    Sound dingSound;
    Sound buzzerSound;

    SceneID nextSceneID;
};

class Scene
{
protected:
    GameState mGameState;
    Vector2 mOrigin;
    const char *mBGColourHexCode = "#000000";
    ShaderProgram *mShader = nullptr;

    std::map<StationType, Texture2D> mStationTextures;
    Texture2D mFoodTexture = {};
    Texture2D mFireTexture = {};
    Texture2D mBarBackTexture = {};
    Texture2D mBarFillTexture = {};
    Texture2D mTicketTexture = {};
    Texture2D mHeartsTexture = {};
    Texture2D mDigitsTexture = {};
    Texture2D mDayTexture = {};
    Texture2D mArrowTexture = {};
    Texture2D mDollarTexture = {};
    Texture2D mGoalTexture = {};

    float mAnimationTime = 0.0f;

    std::vector<Item> mOrderList;
    int mNextOrder = 0;
    float mOrderTimer = 0.0f;
    float mOrderTimeLimit = 0.0f;
    float mOrderInterval = 0.0f;
    int mMoneyGoal = 0;
    SceneID mNextDay = NO_SCENE;
    float mEndTimer = 0.0f;
    Vector2 mPestSpawns[MAX_PESTS] = {};

    void renderImage(Texture2D texture, float width, Vector2 centre);
    void renderFrame(Texture2D texture, int index, int rows, int cols, float width, Vector2 centre);
    void renderBar(float progress, Vector2 centre, Color colour);
    void renderArrow(Vector2 target);
    Vector2 getTilePosition(int col, int row);

    void createKitchen(int width, int height, unsigned int *floorData, unsigned int *levelData);
    void createChef(Vector2 position);
    void createStations(int count);
    void addStation(int index, StationType type, int col, int row);
    void createPests(int count);
    void addPest(int index, AIType type, int col, int row);

    Station *getNearestStation();
    Item combine(Item first, Item second);
    void updateStation(Station *station, float deltaTime);
    void renderStation(Station *station);

    void setUpDay(const char *dayFilepath, const char *goalFilepath, std::vector<Item> orderList, float timeLimit, float interval, int goal, SceneID nextDay);
    int getPrice(Item dish);
    void addOrder();
    bool serve(Item dish);
    void updateOrders(float deltaTime);
    void renderNumber(int number, Vector2 rightEdge, float digitWidth);
    void renderHUD();

    void updateKitchen(float deltaTime);
    void renderKitchen();
    void shutdownKitchen();

public:
    static constexpr float TILE_DIMENSION = 64.0f;
    static constexpr float COUNTER_OFFSET = 12.0f;
    static constexpr float REACH_DISTANCE = 90.0f;
    static constexpr float THROW_DISTANCE = 160.0f;
    static constexpr float COOK_TIME = 4.0f;
    static constexpr float BURN_TIME = 15.0f;
    static constexpr float FIRE_TIME = 3.0f;
    static constexpr float CHOP_TIME = 2.0f;
    static constexpr float DOOR_TIME = 0.6f;
    static constexpr float TRASH_TIME = 0.3f;
    static constexpr float DAY_LABEL_TIME = 2.0f;
    static constexpr float END_DELAY = 0.5f;
    static constexpr int MAX_LIVES = 3;

    Scene();
    Scene(Vector2 origin, const char *bgHexCode);
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;

    void interact();
    float getDanger();
    void setShader(ShaderProgram *shader) {mShader = shader;}

    GameState getState() const {return mGameState;}
    Vector2 getOrigin() const {return mOrigin;}
    const char *getBGColourHexCode() const {return mBGColourHexCode;}
};

#endif