#ifndef DAYTWO_H
#define DAYTWO_H

#include "Scene.h"

class DayTwo : public Scene
{
private:
    static constexpr int LEVEL_WIDTH = 15;
    static constexpr int LEVEL_HEIGHT = 9;

    unsigned int mFloorData[LEVEL_WIDTH * LEVEL_HEIGHT] = {};

    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
        6, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 6,
        6, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 6,
        7, 10, 11, 12, 0, 0, 10, 11, 11, 12, 0, 0, 0, 13, 8,
        7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8,
        7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8,
        7, 0, 0, 0, 10, 11, 11, 11, 12, 0, 0, 0, 0, 0, 8,
        7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8,
        7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 8,
        6, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 6
    };

public:
    DayTwo();
    DayTwo(Vector2 origin, const char *bgHexCode);
    ~DayTwo();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif