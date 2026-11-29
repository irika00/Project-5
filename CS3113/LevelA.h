#ifndef LEVELA_H
#define LEVELA_H

#include "Scene.h"

constexpr int LEVEL_WIDTH  = 18,
              LEVEL_HEIGHT =  11;

class LevelA : public Scene
{
private:
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
        // 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        // 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        // 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
        // 4, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 4,
        // 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 4,
        // 4, 2, 2, 2, 0, 0, 0, 2, 2, 2, 3, 3, 3, 4,
        // 4, 3, 3, 3, 0, 0, 0, 3, 3, 3, 3, 3, 3, 4,
        // 4, 3, 3, 3, 0, 0, 0, 3, 3, 3, 3, 3, 3, 4,
        // 4, 3, 3, 3, 0, 0, 0, 3, 3, 3, 3, 3, 3, 4,
        // 4, 3, 3, 3, 0, 0, 0, 3, 3, 3, 3, 3, 3, 4,
        // 4, 3, 3, 3, 0, 0, 0, 3, 3, 3, 3, 3, 3, 4
        42, 42, 43, 42, 42, 42, 43, 42, 42, 42, 42, 43, 42, 42, 42, 42, 43, 42,
        2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,  
        13, 14, 14, 14, 14, 14, 14, 14, 14, 14, 15, 2, 2, 2, 2, 2, 2, 2,
        25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 2, 2, 2, 2, 2, 2, 2,
        25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 2, 2, 2, 2, 2, 2, 2,
        25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 2, 2, 2, 2, 2, 2, 2,
        25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 2, 2, 2, 2, 2, 2, 2, 
        25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 2, 2, 2, 2, 2, 2, 2, 
        25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 2, 2, 2, 2, 2, 2, 2, 
        25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 2, 2, 2, 2, 2, 2, 2,
        25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 2, 2, 2, 2, 2, 2, 2,

    };

    // struct Card
    // {
    //     Texture2D texture;
    //     Rectangle rect;   
    // };

    // static constexpr int CARD_COUNT = 3;
    // Card mCards[CARD_COUNT] = {};
    // int  mDraggedCard = -1;   // -1 = not dragging
    static constexpr int CARD_COUNT = 3;
    static constexpr int POOL_SIZE  = 12;   // max fruits on the lawn per card

    struct Card
    {
        Texture2D texture;
        Rectangle rect;                // where the card sits on screen
        int       cost;
        Entity   *fruits[POOL_SIZE];   // this card's pre-made entities
    };

    Card mCards[CARD_COUNT] = {};
    int  mDraggedCard = -1;            // -1 = not dragging

    Entity *mGrid[LEVEL_WIDTH * LEVEL_HEIGHT] = {};  // fruit in each cell or nullptr

    int   mYarn      = 5000000;
    float mYarnTimer = 0.0f;

    bool    canPlantAt(int col, int row) const;
    Entity *plantFruit(int card, int col, int row);


public:
    static constexpr float TILE_DIMENSION          = 75.0f,
                           ACCELERATION_OF_GRAVITY = 981.0f,
                           END_GAME_THRESHOLD      = 800.0f;

    LevelA();
    LevelA(Vector2 origin, const char *bgHexCode);
    ~LevelA();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void handleInput() override;
};

#endif // LEVELA_H
