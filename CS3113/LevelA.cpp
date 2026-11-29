#include "LevelA.h"

LevelA::LevelA()                                      : Scene{ {},     nullptr   } {}
LevelA::LevelA(Vector2 origin, const char *bgHexCode) : Scene{ origin, bgHexCode } {}

LevelA::~LevelA() { shutdown(); }

void LevelA::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mGameState.bgm = LoadMusicStream("assets/game/04 - Silent Forest.wav");
    SetMusicVolume(mGameState.bgm, 0.33f);
    PlayMusicStream(mGameState.bgm);

    mGameState.jumpSound = LoadSound("assets/game/Dirt Jump.wav");

    /* ----------- MAP ----------- */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/game/tilemap_packed.png",   // texture filepath
        TILE_DIMENSION,              // tile size
        12, 11,                        // texture cols & rows
        mOrigin                      // in-game origin
    );

    /* ----------- PROTAGONIST ----------- */
    std::map<Direction, std::vector<int>> xochitlAnimationAtlas = {
        { DOWN,  {  3,  3,  3,  3,  3,  3,   }},
        { LEFT,  {  57,  58, 59, 60, 61, 62 }},
        { UP,    { 3,  3,  3,  3,  3,  3,  }},
        { RIGHT, { 71, 72, 73, 74, 75, 76}},
        // { RIGHT,    { 3,  3,  3,  3,  3,  3,  }},
        // { LEFT,    { 3,  3,  3,  3,  3,  3,  }},
        // { RIGHT_RUN, { 71, 41, 42, 43, 44, 45, 46, 47 }},
    };

    float sizeRatio = 48.0f / 64.0f; //48.0f / 64.0f;

    mGameState.xochitl = new Entity(
        { mOrigin.x - 300.0f, mOrigin.y - 200.0f }, // position
        { 250.0f * sizeRatio, 250.0f * sizeRatio},              // scale
        "assets/game/cat1.png",                      // texture file address
        ATLAS,                                       // single image or atlas?
        { 72, 14}  ,                              // atlas dimensions
        xochitlAnimationAtlas,                       // actual atlas
        PLAYER                                       // entity type
    );

    // mGameState.xochitl->setJumpingPower(550.0f);
    mGameState.xochitl->setColliderDimensions({
        mGameState.xochitl->getScale().x / 3.5f,
        mGameState.xochitl->getScale().y / 3.0f
    });
    // mGameState.xochitl->setAcceleration({ 0.0f, ACCELERATION_OF_GRAVITY });

    std::map<Direction, std::vector<int>> treeAnimationAtlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 0, 1, 2, 3 } },
    };

    // mGameState.tree = new Entity(
    //     {  mOrigin.x - 900.0f, mOrigin.y + 200.0f }, // position
    //     { 120.0f, 120.0f },             // scale
    //     "assets/game/tree.png",                     // texture file address
    //     SINGLE,                                      // single image or atlas?
    //     { 1, 4},                                   // atlas dimensions
    //     treeAnimationAtlas,                      // actual atlas
    //     NPC                                      // entity type
    // );


    // mGameState.tree->setAIType(WANDERER);
    // mGameState.tree->setAIState(IDLE);
    // mGameState.tree->setSpeed(Entity::DEFAULT_SPEED * 0.50f);
    // mGameState.tree->setColliderDimensions({
    //     mGameState.tree->getScale().x / 2.0f,
    //     mGameState.tree->getScale().y / 2.0f
    // });

    std::map<Direction, std::vector<int>> mAnimationAtlas = {
        { RIGHT, { 10, 11, 12, 13, 14 } },
        { LEFT,  { 23, 28, 28, 28, 28} },
    };


    mGameState.mushroom = new Entity(
        { mOrigin.x - 100.0f, mOrigin.y - 200.0f }, // position
        { 50.0f, 50.0f },             // scale
        "assets/game/mushroom.png",                     // texture file address
        SINGLE,                                      // single image or atlas?
        { 5, 10},                                   // atlas dimensions
        mAnimationAtlas,                      // actual atlas
        NPC                                      // entity type
    );

    mGameState.mushroom->setColliderDimensions({
        mGameState.mushroom->getScale().x / 2.0f,
        mGameState.mushroom->getScale().y / 2.0f
    });

    mGameState.mushroom->setSpeed(0.0f);

    std::map<Direction, std::vector<int>> bAnimationAtlas = {
        { RIGHT, { 10, 11, 12, 13, 14 } },
        { LEFT,  { 23, 28, 28, 28, 28} },
    };


    mGameState.beet = new Entity(
        { mOrigin.x - 300.0f, mOrigin.y - 200.0f }, // position
        { 50.0f, 50.0f },             // scale
        "assets/game/beet.png",                     // texture file address
        SINGLE,                                      // single image or atlas?
        { 5, 10},                                   // atlas dimensions
        bAnimationAtlas,                      // actual atlas
        NPC                                      // entity type
    );

    mGameState.beet->setColliderDimensions({
        mGameState.beet->getScale().x / 2.0f,
        mGameState.beet->getScale().y / 2.0f
    });

    mGameState.beet->setSpeed(0.0f);


    std::map<Direction, std::vector<int>> pAnimationAtlas = {
        { RIGHT, { 10, 11, 12, 13, 14 } },
        { LEFT,  { 23, 28, 28, 28, 28} },
    };


    mGameState.pumpkin = new Entity(
        { mOrigin.x - 500.0f, mOrigin.y - 200.0f }, // position
        { 50.0f, 50.0f },             // scale
        "assets/game/pumpkin.png",                     // texture file address
        SINGLE,                                      // single image or atlas?
        { 5, 10},                                   // atlas dimensions
        pAnimationAtlas,                      // actual atlas
        NPC                                      // entity type
    );

    mGameState.pumpkin->setColliderDimensions({
        mGameState.pumpkin->getScale().x / 2.0f,
        mGameState.pumpkin->getScale().y / 2.0f
    });

    mGameState.pumpkin->setSpeed(0.0f);

    //cards
    const char *cardPaths[CARD_COUNT] = {
        "assets/game/card1.png",
        "assets/game/card2.png",
        "assets/game/card3.png"
    };

    const float cardW = 60.0f, cardH = 60.0f, gap = 10.0f;
    const float startX = 20.0f, cardY = 2.0f;

    for (int i = 0; i < CARD_COUNT; i++)
    {
        mCards[i].texture = LoadTexture(cardPaths[i]);
        mCards[i].rect    = { startX + i * (cardW + gap), cardY, cardW, cardH };
    }
    

    
}

void LevelA::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    mGameState.xochitl->update(
        deltaTime,      // delta time / fixed timestep
        nullptr,        // player
        mGameState.map, // map
        nullptr,        // collidable entities
        0               // col. entity count
    );

    // mGameState.beet->update(
    //     deltaTime,      // delta time / fixed timestep
    //     nullptr,        // player
    //     mGameState.map, // map
    //     nullptr,        // collidable entities
    //     0               // col. entity count
    // );

    if (mGameState.xochitl->getPosition().y > END_GAME_THRESHOLD) mGameState.nextSceneID = LEVEL_B;
}

void LevelA::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    
    mGameState.map->render();

    int col, row;
    if (mGameState.map->pixelToCell(GetMousePosition(), &col, &row) &&
        mGameState.map->isPlantable(col, row))
    {
        float     tile   = mGameState.map->getTileSize();
        Vector2   centre = mGameState.map->cellToPixel(col, row);
        Rectangle cell   = { centre.x - tile / 2.0f, centre.y - tile / 2.0f,
                            tile, tile };

        DrawRectangleLinesEx(cell, 3.0f, YELLOW);
    }

    //  Cards 
    for (int i = 0; i < CARD_COUNT; i++)
    {
        Color tint = (i == mDraggedCard) ? GRAY : WHITE; // dim the one being dragged
        Texture2D &t = mCards[i].texture;

        DrawTexturePro(
            t,
            { 0.0f, 0.0f, (float) t.width, (float) t.height },
            mCards[i].rect,
            { 0.0f, 0.0f }, 0.0f, tint
        );
    }

    if (mDraggedCard != -1)
    {
        Vector2 mouse = GetMousePosition();
        int col, row;
        bool valid = mGameState.map->pixelToCell(mouse, &col, &row) &&
                    mGameState.map->isPlantable(col, row);

        // Snap to the cell centre when valid, otherwise follow the mouse
        Vector2 pos = valid ? mGameState.map->cellToPixel(col, row) : mouse;
        Color  tint = valid ? Color{ 255, 255, 255, 170 }
                            : Color{ 255, 120, 120, 170 };

        Texture2D &t = mCards[mDraggedCard].texture;
        float w = mCards[mDraggedCard].rect.width;
        float h = mCards[mDraggedCard].rect.height;

        DrawTexturePro(
            t,
            { 0.0f, 0.0f, (float) t.width, (float) t.height },
            { pos.x - w / 2.0f, pos.y - h / 2.0f, w, h },
            { 0.0f, 0.0f }, 0.0f, tint
        );
    }


    mGameState.xochitl->render();
    mGameState.beet->render();
    mGameState.mushroom->render();
    mGameState.pumpkin->render();
    // mGameState.tree->render();
}

void LevelA::handleInput()
{
    Vector2 mouse = GetMousePosition();

    // idle
    if (mDraggedCard == -1)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            for (int i = 0; i < CARD_COUNT; i++)
            {
                const Rectangle &r = mCards[i].rect;

                if (mouse.x >= r.x && mouse.x <= r.x + r.width &&
                    mouse.y >= r.y && mouse.y <= r.y + r.height)
                {
                    mDraggedCard = i;
                    break;
                }
            }
        }
        return;
    }

    // Cancel
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) || IsKeyPressed(KEY_ESCAPE))
    {
        mDraggedCard = -1;
        return;
    }

    // Drop
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    {
        int col, row;
        if (mGameState.map->pixelToCell(mouse, &col, &row) &&
            mGameState.map->isPlantable(col, row))
        {
            // plant fruit mDraggedCard at (col, row)
        }

        mDraggedCard = -1;
    }
}

void LevelA::shutdown()
{
    delete mGameState.xochitl;
    mGameState.xochitl = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;
    delete mGameState.beet;
    mGameState.beet = nullptr;
    delete mGameState.mushroom;
    mGameState.mushroom = nullptr;
    delete mGameState.pumpkin;
    mGameState.pumpkin= nullptr;
    for (int i = 0; i < CARD_COUNT; i++)
    {
        UnloadTexture(mCards[i].texture);
        mCards[i].texture = {};
    }

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadSound(mGameState.jumpSound);
    mGameState.jumpSound = {};
}
