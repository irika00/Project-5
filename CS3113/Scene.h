#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

constexpr int POOL_SIZE = 12;
// constexpr int CARD_COUNT = 6;
constexpr int CAT_TYPES     = 3;
constexpr int CATS_PER_TYPE = 4;


struct SpawnWave { float time; int count; };

struct Card
{
    Texture2D texture;
    Rectangle rect;                // where the card sits on screen
    int       cost;
    Entity   *fruits[POOL_SIZE];   // this card's pre-made entities
    int       bites; //bites per fruit
    

};

struct GameState
{

    //cat for now

    Entity *xochitl;

    // Entity *cat;
    Entity *cats[CAT_TYPES][CATS_PER_TYPE] = {};

    //ignore
    Entity *tree;

    //fruits

    Entity *mushroom;
    Entity *pumpkin;
    Entity *beet;

    //map
    Map    *map;

    Music bgm;

    //ignore sound
    Sound jumpSound;
    Sound deathSound;

    SceneID nextSceneID;
    bool gameOver = false;
    bool won = false;
    // Card    cards[CARD_COUNT] = {}; 

};

class Scene
{
   
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";


public:
    Scene();
    virtual ~Scene() = default;
    Scene(Vector2 origin, const char *bgHexCode);

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;
    virtual void handleInput() {}

    GameState   getState()           const { return mGameState;       }
    Vector2     getOrigin()          const { return mOrigin;          }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif // SCENE_H
