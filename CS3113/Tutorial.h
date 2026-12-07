#ifndef TUTORIAL_H
#define TUTORIAL_H

#include "DayOne.h"

class Tutorial : public DayOne // inherits from DayOne, not Scene
{
private:
    static constexpr int STEP_COUNT = 8;
    static constexpr int BURNT_HINT_COUNT = 3;
    static constexpr int TRASH_INDEX = 8;

    Texture2D mHintTextures[STEP_COUNT] = {};
    Texture2D mBurntHintTextures[BURNT_HINT_COUNT] = {};
    Texture2D mReadyTexture = {};
    Texture2D mPromptTexture = {};
    Texture2D mPanelTexture = {};
    int mStep = 0;

    bool isStepDone();
    Vector2 getStepTarget();
    int getBurntStove();
    bool isSteakGone();
    bool isFinished();

public:
    Tutorial();
    Tutorial(Vector2 origin, const char *bgHexCode);
    ~Tutorial();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif