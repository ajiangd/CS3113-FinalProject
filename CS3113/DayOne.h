#ifndef DAYONE_H
#define DAYONE_H

#include "Scene.h"

class DayOne : public Scene
{
protected:
    static constexpr float CRATE_HINT_TIME = 15.0f;
    Texture2D mPanelTexture = {};
    Texture2D mCrateHintTexture = {};
    static constexpr int LEVEL_WIDTH = 15;
    static constexpr int LEVEL_HEIGHT = 9;

    unsigned int mFloorData[LEVEL_WIDTH * LEVEL_HEIGHT] = {};

    /*
    0 = empty floor
    4,5 = top wall
    6 = solid corner
    7,8 = side walls
    9 = bottom wall
    10,11,12 = counter (left middl and right)
    13 = individual counter for plate stack
    14 = invisible solid tile under trash can
    */
    
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
        6, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 6,
        6, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 6,
        7, 10, 11, 11, 11, 11, 11, 11, 11, 12, 0, 0, 0, 13, 8,
        7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8,
        7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8,
        7, 0, 0, 0, 0, 10, 11, 11, 11, 12, 0, 0, 0, 0, 8,
        7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8,
        7, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8,
        6, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 6
    };

    void buildKitchen(); // declared here instead of initialise so Tutorial can inherit it

public:
    DayOne();
    DayOne(Vector2 origin, const char *bgHexCode);
    ~DayOne();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif