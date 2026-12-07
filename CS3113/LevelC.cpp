#include "LevelC.h"

LevelC::LevelC()                                      : Scene{ {},     nullptr   } {}
LevelC::LevelC(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelC::~LevelC() { shutdown(); }

void LevelC::initialise()
{
    mGameState.gameOver = false;
    // mStarted = false;
    mGameState.won = false;
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgm = LoadMusicStream("assets/game/bgmusic.mp3");
    SetMusicVolume(mGameState.bgm, 0.33f);
    PlayMusicStream(mGameState.bgm);
    mRedShader = LoadShader("shaders/vertex.glsl", "shaders/fragment.glsl");
    mGameState.plantSound = LoadSound("assets/game/plant.wav");
    mGameState.eatSound = LoadSound("assets/game/eat.wav");
    

    /* ----------- MAP ----------- */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/game/tilemap_packed.png",   // texture filepath
        TILE_DIMENSION,              // tile size
        12, 11,                        // texture cols & rows
        mOrigin                      // in-game origin
    );


    const int bites[CARD_COUNT] = { 3,4,5,6, 7,8 };
   
   //CARDS , FRUITS
    const char *cardPaths[CARD_COUNT] = {
        "assets/game/card1.png",
        "assets/game/card2.png",
        "assets/game/card4.png",
        "assets/game/card5.png",
        "assets/game/card3.png",
        "assets/game/card6.png"
    };
    const char *fruitPaths[CARD_COUNT] = {
        "assets/game/mushroom.png",
        "assets/game/beet.png",
        "assets/game/peach.png",
        "assets/game/potato.png",
        "assets/game/pumpkin.png",
        "assets/game/frog.png"
    };
    const int costs[CARD_COUNT] = { 25, 50, 60, 65, 75,90};

    std::map<Direction, std::vector<int>> fruitAtlas = {
    { RIGHT, { 10, 11, 12, 13, 14 } },
    { LEFT,  { 23, 28, 28, 28, 28 } },
    };

    const float cardW = 60.0f, cardH = 60.0f, gap = 10.0f;
    const float startX = 20.0f, cardY = 2.0f;

    for (int c = 0; c < CARD_COUNT; c++)
    {
        mGameState.cards[c].texture = LoadTexture(cardPaths[c]);
        mGameState.cards[c].rect    = { startX + c * (cardW + gap), cardY, cardW, cardH };
        mGameState.cards[c].cost    = costs[c];
        mGameState.cards[c].bites = bites[c];

        for (int p = 0; p < POOL_SIZE; p++)
        {
            Entity *f = new Entity(
                { 0.0f, 0.0f }, { 60.0f, 60.0f },
                fruitPaths[c], SINGLE, { 5, 10 }, fruitAtlas, NPC
            );
            f->setSpeed(0);
            f->deactivate();           // sits until planted
            f->setAIType(FRUIT);
            f->setAIState(IDLE);
            mGameState.cards[c].fruits[p] = f;

        }
    }

    for (int i = 0; i < LEVEL_WIDTH * LEVEL_HEIGHT; i++) mGrid[i] = nullptr;
    mDraggedCard = -1;
    mYarn        = 300;
    mYarnTimer   = 0.0f;


    
    const char *catPaths[CAT_TYPES] = {
        "assets/game/cat1.png", "assets/game/cat2.png", "assets/game/cat3.png"
    };
    const int hunger[CAT_TYPES] = { 3, 5, 8 };
    const int speed[CAT_TYPES]  = { 50, 40, 30 };
    const int reward[CAT_TYPES] = { 30, 50, 80 };

    std::map<Direction, std::vector<int>> catAtlas = {
        { LEFT,  { 57, 58, 59, 60, 61} },
        { RIGHT, { 71, 72, 73, 74, 75} },
        { DOWN, { 29, 30, 31, 32, 33} },
         {UP, { 43, 44, 45, 46, 47} }
    };

    for (int t = 0; t < CAT_TYPES; t++)
    {
        for (int i = 0; i < CATS_PER_TYPE; i++)
        {
            Entity *cat = new Entity(
                { 0.0f, 0.0f }, { 200.0f, 200.0f },
                catPaths[t], ATLAS, { 72, 14 }, catAtlas, NPC
            );
            cat->setAIType(CAT);
            if (t == 2) cat->setAIType(HOPPER); 
            cat->setSpeed(speed[t]);
            cat->setFrameSpeed(8);
            cat->setHunger(hunger[t]);
            cat->setReward(reward[t]);
            cat->deactivate();
            mGameState.cats[t][i] = cat;
        }
    }

    
    // mWaves[0] = {  3.0f, 1 };
    // mWaves[1] = {  20.0f, 2 };
    // mWaves[2] = { 40.0f, 1 };
    // mWaves[3] = { 60.0f, 2 };
    // mWaves[4] = { 70.0f, 3 };
    mWaves[0] = {  3.0f, 2, 0 };  
    mWaves[1] = { 20.0f, 1, 2 };   
    mWaves[2] = { 40.0f, 2, 1 };   
    mWaves[3] = { 60.0f, 2, 0 };   
    mWaves[4] = { 70.0f, 2, 2 };   
    // mWaves[5] = { 80.0f, 2 };
    mWaveCount = 5;
    mNextWave  = 0;
    mLevelTime = 0.0f;
    
}

void LevelC::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
    // if (!mStarted) return;

    // mGameState.xochitl->update(
    //     deltaTime,      // delta time / fixed timestep
    //     nullptr,        // player
    //     mGameState.map, // map
    //     nullptr,        // collidable entities
    //     0               // col. entity count
    // );

    // mGameState.beet->update(
    //     deltaTime,      // delta time / fixed timestep
    //     nullptr,        // player
    //     mGameState.map, // map
    //     nullptr,        // collidable entities
    //     0               // col. entity count
    // );

    mYarnTimer += deltaTime;
    if (mYarnTimer >= 1.0f)
    {
        mYarnTimer -= 1.0f;
        mYarn += 1;
    }

    for (int c = 0; c < CARD_COUNT; c++)
    for (Entity *f : mGameState.cards[c].fruits)
        f->update(deltaTime, nullptr, nullptr, nullptr, 0);

    

    // if (mGameState.cat->isActive())
    // {
    //     mGameState.cat->update(deltaTime, nullptr, nullptr, nullptr, 0);

    //     if (mGameState.cat->getAIState() != WALKING) return;

    //     // Which cell is the cat's nose in?
    //     Vector2 nose = { mGameState.cat->getPosition().x - CAT_FRONT_OFFSET,
    //                     mGameState.cat->getPosition().y };
    //     int col, row;
    //     if (!mGameState.map->pixelToCell(nose, &col, &row)) return;

    //     Entity *fruit = mGrid[row * LEVEL_WIDTH + col];
    //     if (fruit != nullptr && fruit->isActive())
    //     {
    //         mGameState.cat->setAIState(EATING);     // cat stops
    //         fruit->setAIState(EATING);    // fruit starts shaking
    //     }
    // }

    // Entity *cat = mGameState.cat;

    // if (cat->isActive())
    // {
    //     AIState before = cat->getAIState();
    //     cat->update(deltaTime, nullptr, nullptr, nullptr, 0);

    //     if (before == EATING && cat->getAIState() == LEAVING)
    //         mYarn += CAT_REWARD;

    //     float   x     = cat->getPosition().x;
    //     AIState state = cat->getAIState();

    //     if (state == LEAVING && x > mGameState.map->getRightBoundary() + 120.0f)
    //     {
    //         cat->deactivate();    // full cat walked off right
    //         mYarn += CAT_REWARD;
    //     }
    //     else if (state == WALKING && x < mGameState.map->getLeftBoundary() - 120.0f)
    //     {
    //         cat->deactivate();                         // walked off left
    //     }
    //     else if (state == WALKING)
    //     {
    //         // Is there a fruit under the cat's nose?
    //         Vector2 nose = { x - CAT_FRONT_OFFSET, cat->getPosition().y };
    //         int col, row;

    //         if (mGameState.map->pixelToCell(nose, &col, &row))
    //         {
    //             Entity *fruit = mGrid[row * LEVEL_WIDTH + col];
    //             if (fruit != nullptr && fruit->isActive())
    //                 cat->startEating(fruit);
    //         }
    //     }
    // }

    // wave
    mLevelTime += deltaTime;
    while (mNextWave < mWaveCount && mLevelTime >= mWaves[mNextWave].time)
    {
        spawnCats(mWaves[mNextWave].count, mWaves[mNextWave].type);
        mNextWave++;
    }

    // cats
    for (int t = 0; t < CAT_TYPES; t++)
    for (Entity *cat : mGameState.cats[t])
    {
        if (!cat->isActive()) continue;

        AIState before = cat->getAIState();
        cat->update(deltaTime, nullptr, nullptr, nullptr, 0);

        // Just got full: pay out immediately
        if (before == EATING && cat->getAIState() == LEAVING)
            mYarn += cat->getReward();

        float   x     = cat->getPosition().x;
        AIState state = cat->getAIState();

        if (state == LEAVING && x > mGameState.map->getRightBoundary() + 120.0f)
        {
            cat->deactivate();                  // full cat walked off right
        }
        else if (state == WALKING && x < mGameState.map->getLeftBoundary() - 120.0f)
        {
            cat->deactivate();                  // hungry cat walked off left
            mGameState.gameOver = true;
        }
        else if  (state == WALKING && cat->getMovement().y == 0.0f)
        {
            Vector2 nose = { x - CAT_FRONT_OFFSET, cat->getPosition().y };
            int col, row;

            if (mGameState.map->pixelToCell(nose, &col, &row))
            {
                Entity *fruit = mGrid[row * LEVEL_WIDTH + col];
                if (fruit != nullptr && fruit->isActive())
                {
                    PlaySound(mGameState.eatSound);
                    cat->startEating(fruit);
                }
                    
            }
        }

        else if (state == WALKING && x < mGameState.map->getLeftBoundary() - 120.0f)
        {
            cat->deactivate();
            mGameState.gameOver = true;      // a cat made it to the end
        }
    }

    //win
    if (mNextWave >= mWaveCount && !mGameState.gameOver)
    {
        bool anyHungry = false;

        for (int t = 0; t < CAT_TYPES; t++)
            for (Entity *cat : mGameState.cats[t])
                if (cat->isActive() && cat->getAIState() != LEAVING)
                    anyHungry = true;

        if (!anyHungry) mGameState.won = true;
    }

    // Free the grid cell of any fruit that was eaten whole
    for (int i = 0; i < LEVEL_WIDTH * LEVEL_HEIGHT; i++)
        if (mGrid[i] != nullptr && !mGrid[i]->isActive())
            mGrid[i] = nullptr;



    //if (mGameState.xochitl->getPosition().y > END_GAME_THRESHOLD) mGameState.nextSceneID = LEVEL_B;
    if (mGameState.won) mGameState.nextSceneID = WIN;
}

void LevelC::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    mGameState.map->render();

    // hover
    int col, row;
    if (mGameState.map->pixelToCell(GetMousePosition(), &col, &row) &&
        canPlantAt(col, row))
    {
        float     tile   = mGameState.map->getTileSize();
        Vector2   centre = mGameState.map->cellToPixel(col, row);
        Rectangle cell   = { centre.x - tile / 2.0f, centre.y - tile / 2.0f,
                             tile, tile };
        DrawRectangleLinesEx(cell, 3.0f, YELLOW);
    }

    // fruits
    // for (int c = 0; c < CARD_COUNT; c++)
    //     for (Entity *f : mGameState.cards[c].fruits)
    //         f->render();

    for (int c = 0; c < CARD_COUNT; c++)
        for (Entity *f : mGameState.cards[c].fruits)
        {
            bool low = f->isActive() && f->getBitesLeft() <= 2;   // last bite

            if (low) BeginShaderMode(mRedShader);
            f->render();
            if (low) EndShaderMode();
        }

    // mGameState.cat->render();
    for (int t = 0; t < CAT_TYPES; t++)
        for (Entity *cat : mGameState.cats[t])
            cat->render();

    //cards
    for (int i = 0; i < CARD_COUNT; i++)
    {
        Color tint = (i == mDraggedCard)    ? GRAY
                   : (mYarn < mGameState.cards[i].cost) ? DARKGRAY
                                              : WHITE;
        Texture2D &t = mGameState.cards[i].texture;

        DrawTexturePro(
            t,
            { 0.0f, 0.0f, (float) t.width, (float) t.height },
            mGameState.cards[i].rect,
            { 0.0f, 0.0f }, 0.0f, tint
        );
    }

    DrawText(TextFormat("Yarn: %d", mYarn), 260, 15, 30, WHITE);

    // drag card
    if (mDraggedCard != -1)
    {
        Vector2 mouse = GetMousePosition();
        int gc, gr;
        bool valid = mGameState.map->pixelToCell(mouse, &gc, &gr) &&
                     canPlantAt(gc, gr);

        Vector2 pos  = valid ? mGameState.map->cellToPixel(gc, gr) : mouse;
        Color   tint = valid ? Color{ 255, 255, 255, 170 }
                             : Color{ 255, 120, 120, 170 };

        Card &card = mGameState.cards[mDraggedCard];

        
        DrawTexturePro(
            card.texture,
            { 0.0f, 0.0f, (float) card.texture.width, (float) card.texture.height },
            { pos.x - card.rect.width / 2.0f, pos.y - card.rect.height / 2.0f,
              card.rect.width, card.rect.height },
            { 0.0f, 0.0f }, 0.0f, tint
        );
    }
}
void LevelC::handleInput()
{
    // if (!mStarted)
    // {
    //     if (IsKeyPressed(KEY_ENTER)) mStarted = true;
    //     return;
    // }
    Vector2 mouse = GetMousePosition();
    // if (IsKeyPressed(KEY_SPACE)) spawnCats(1);

    // idle
    if (mDraggedCard == -1)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            for (int i = 0; i < CARD_COUNT; i++)
            {
                const Rectangle &r = mGameState.cards[i].rect;

                bool inside = mouse.x >= r.x && mouse.x <= r.x + r.width &&
                            mouse.y >= r.y && mouse.y <= r.y + r.height;

                if (inside && mYarn >= mGameState.cards[i].cost)
                {
                    mDraggedCard = i;
                    break;
                }
            }
        }
        return;
    }

    // drag
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) || IsKeyPressed(KEY_ESCAPE))
    {
        mDraggedCard = -1;
        return;
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    {
        int col, row;
        if (mGameState.map->pixelToCell(mouse, &col, &row) &&
            canPlantAt(col, row) &&
            mYarn >= mGameState.cards[mDraggedCard].cost)
        {
            // Only spend yarn if planting actually succeeded
            if (plantFruit(mDraggedCard, col, row) != nullptr)
            {
                mYarn -= mGameState.cards[mDraggedCard].cost;
                PlaySound(mGameState.plantSound);
            }
                
        }

        mDraggedCard = -1;
    }
}

bool LevelC::canPlantAt(int col, int row) const
{
    return mGameState.map->isPlantable(col, row) &&
           mGrid[row * LEVEL_WIDTH + col] == nullptr;
}

// Returns the planted fruit, or nullptr if this card's stock is used up.
Entity *LevelC::plantFruit(int card, int col, int row)
{
    for (Entity *f : mGameState.cards[card].fruits)
    {
        if (f->isActive()) continue;

        f->setPosition(mGameState.map->cellToPixel(col, row));
        f->activate();
        f->setAIState(IDLE);
        f->setAngle(0.0f);
        f->setBitesLeft(mGameState.cards[card].bites);
        mGrid[row * LEVEL_WIDTH + col] = f;
        return f;
    }
    return nullptr;
}


// void LevelC::spawnCat()
// {
//     int     row = GetRandomValue(FIRST_LANE_ROW, LEVEL_HEIGHT - 1);
//     Vector2 pos = mGameState.map->cellToPixel(LEVEL_WIDTH - 1, row);
//     pos.x = mGameState.map->getRightBoundary() - 40.0f;   // right edge

//     mGameState.cat->setPosition(pos);
//     mGameState.cat->setAIState(WALKING);
//     mGameState.cat->resetEating();
//     mGameState.cat->activate();
// }

void LevelC::spawnCats(int count, int forcedType)
{
    bool rowUsed[LEVEL_HEIGHT] = {};

    for (int n = 0; n < count; n++)
    {
        // Pick a lane not already used in this wave 
        int row = GetRandomValue(FIRST_LANE_ROW, LEVEL_HEIGHT - 1);
        for (int tries = 0; rowUsed[row] && tries < 20; tries++)
            row = GetRandomValue(FIRST_LANE_ROW, LEVEL_HEIGHT - 1);
        rowUsed[row] = true;

        int type = (forcedType >= 0) ? forcedType : GetRandomValue(0, CAT_TYPES - 1);

        // hopper climbs 2 rows, so it needs 2 free rows above its start
        if (type == 2) row = GetRandomValue(FIRST_LANE_ROW + 2, LEVEL_HEIGHT - 2);

        for (Entity *cat : mGameState.cats[type])
        {
            if (cat->isActive()) continue;

            Vector2 pos = mGameState.map->cellToPixel(LEVEL_WIDTH - 1, row);
            pos.x = mGameState.map->getRightBoundary() - 40.0f
                    + GetRandomValue(0, 60);       

            cat->setPosition(pos);
            cat->setAIState(WALKING);
            cat->resetEating();
            cat->resetHop();
            cat->activate();
            break;
        }
    }
}

void LevelC::shutdown()
{


    for (int t = 0; t < CAT_TYPES; t++)
    for (int i = 0; i < CATS_PER_TYPE; i++)
    {
        delete mGameState.cats[t][i];
        mGameState.cats[t][i] = nullptr;
    }



    for (int c = 0; c < CARD_COUNT; c++)
    {
        UnloadTexture(mGameState.cards[c].texture);
        mGameState.cards[c].texture = {};

        for (int p = 0; p < POOL_SIZE; p++)
        {
            delete mGameState.cards[c].fruits[p];
            mGameState.cards[c].fruits[p] = nullptr;
        }
    }

    for (int i = 0; i < LEVEL_WIDTH * LEVEL_HEIGHT; i++) mGrid[i] = nullptr;
    if (mRedShader.id != 0) UnloadShader(mRedShader);
    mRedShader = {};
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadSound(mGameState.eatSound);
    mGameState.eatSound = {};
    UnloadSound(mGameState.plantSound);
    mGameState.plantSound = {};
}