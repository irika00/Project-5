#include "Entity.h"

Entity::Entity()
    : mPosition{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f },
      mVelocity{ 0.0f, 0.0f }, mAcceleration{ 0.0f, 0.0f },
      mScale{ DEFAULT_SIZE, DEFAULT_SIZE },
      mColliderDimensions{ DEFAULT_SIZE, DEFAULT_SIZE },
      mTexture{}, mTextureType{ SINGLE }, mAngle{ 0.0f },
      mSpriteSheetDimensions{}, mDirection{ RIGHT },
      mAnimationAtlas{ {} }, mAnimationIndices{}, mFrameSpeed{ 0 },
      mEntityType{ EMPTY }
{}

Entity::Entity(
    Vector2     position,
    Vector2     scale,
    const char *textureFilepath,
    EntityType  entityType
)
    : mPosition{ position }, mVelocity{ 0.0f, 0.0f },
      mAcceleration{ 0.0f, 0.0f }, mScale{ scale }, mMovement{ 0.0f, 0.0f },
      mColliderDimensions{ scale }, mTexture{ LoadTexture(textureFilepath) },
      mTextureType{ SINGLE }, mDirection{ RIGHT }, mAnimationAtlas{ {} },
      mAnimationIndices{}, mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED },
      mAngle{ 0.0f }, mEntityType{ entityType }
{}

Entity::Entity(
    Vector2                               position,
    Vector2                               scale,
    const char                           *textureFilepath,
    TextureType                           textureType,
    Vector2                               spriteSheetDimensions,
    std::map<Direction, std::vector<int>> animationAtlas,
    EntityType                            entityType
)
    : mPosition{ position }, mVelocity{ 0.0f, 0.0f },
      mAcceleration{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f }, mScale{ scale },
      mColliderDimensions{ scale }, mTexture{ LoadTexture(textureFilepath) },
      mTextureType{ textureType }, mSpriteSheetDimensions{ spriteSheetDimensions },
      mAnimationAtlas{ animationAtlas }, mDirection{ RIGHT },
      mAnimationIndices{ animationAtlas.at(RIGHT) },
      mFrameSpeed{ DEFAULT_FRAME_SPEED }, mAngle{ 0.0f },
      mSpeed{ DEFAULT_SPEED }, mEntityType{ entityType }
{}

Entity::~Entity()
{
    UnloadTexture(mTexture);
}

void Entity::checkCollisionY(
    Entity *collidableEntities, int collisionCheckCount
)
{
    // for (int i = 0; i < collisionCheckCount; i++)
    // {
    //     Entity *collidableEntity = &collidableEntities[i];

    //     if (isColliding(collidableEntity))
    //     {
    //         float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
    //         float yOverlap  = fabs(
    //             yDistance - (mColliderDimensions.y / 2.0f) -
    //             (collidableEntity->mColliderDimensions.y / 2.0f)
    //         );

    //         // STEP 3: "Unclip" ourselves from the other entity, and zero our
    //         //         vertical velocity.
    //         if (mVelocity.y > 0)
    //         {
    //             mPosition.y        -= yOverlap;
    //             mVelocity.y         = 0;
    //             mIsCollidingBottom  = true;
    //         }
    //         else if (mVelocity.y < 0)
    //         {
    //             mPosition.y     += yOverlap;
    //             mVelocity.y      = 0;
    //             mIsCollidingTop  = true;

    //             if (collidableEntity->mEntityType == BLOCK)
    //                 collidableEntity->deactivate();
    //         }
    //     }
    // }
}

void Entity::checkCollisionX(
    Entity *collidableEntities, int collisionCheckCount
)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        Entity *collidableEntity = &collidableEntities[i];

        if (isColliding(collidableEntity))
        {
            // When standing on a platform, we're always slightly overlapping
            // it vertically due to gravity, which causes false horizontal
            // collision detections. So the solution I found is only resolve X
            // collisions if there's significant Y overlap, preventing the
            // platform we're standing on from acting like a wall.
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(
                yDistance - (mColliderDimensions.y / 2.0f) -
                (collidableEntity->mColliderDimensions.y / 2.0f)
            );

            if (yOverlap < Y_COLLISION_THRESHOLD) continue;

            float xDistance = fabs(mPosition.x - collidableEntity->mPosition.x);
            float xOverlap  = fabs(
                xDistance - (mColliderDimensions.x / 2.0f) -
                (collidableEntity->mColliderDimensions.x / 2.0f)
            );

            if (mVelocity.x > 0)
            {
                mPosition.x       -= xOverlap;
                mVelocity.x        = 0;
                mIsCollidingRight  = true;
            }
            else if (mVelocity.x < 0)
            {
                mPosition.x      += xOverlap;
                mVelocity.x       = 0;
                mIsCollidingLeft  = true;
            }
        }
    }
}

void Entity::checkCollisionY(Map *map)
{
    // if (map == nullptr) return;

    // Vector2 topCentreProbe = { mPosition.x,
    //                            mPosition.y - (mColliderDimensions.y / 2.0f) };
    // Vector2 topLeftProbe   = { mPosition.x - (mColliderDimensions.x / 2.0f),
    //                            mPosition.y - (mColliderDimensions.y / 2.0f) };
    // Vector2 topRightProbe  = { mPosition.x + (mColliderDimensions.x / 2.0f),
    //                            mPosition.y - (mColliderDimensions.y / 2.0f) };

    // Vector2 bottomCentreProbe = {
    //     mPosition.x, mPosition.y + (mColliderDimensions.y / 2.0f)
    // };
    // Vector2 bottomLeftProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
    //                              mPosition.y + (mColliderDimensions.y / 2.0f) };
    // Vector2 bottomRightProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
    //                              mPosition.y + (mColliderDimensions.y / 2.0f) };

    // float xOverlap = 0.0f;
    // float yOverlap = 0.0f;

    // // COLLISION ABOVE (jumping upward)
    // if ((map->isSolidTileAt(topCentreProbe, &xOverlap, &yOverlap) ||
    //      map->isSolidTileAt(topLeftProbe, &xOverlap, &yOverlap) ||
    //      map->isSolidTileAt(topRightProbe, &xOverlap, &yOverlap)) &&
    //     mVelocity.y < 0.0f)
    // {
    //     mPosition.y     += yOverlap; // push down
    //     mVelocity.y      = 0.0f;
    //     mIsCollidingTop  = true;
    // }

    // // COLLISION BELOW (falling downward)
    // if ((map->isSolidTileAt(bottomCentreProbe, &xOverlap, &yOverlap) ||
    //      map->isSolidTileAt(bottomLeftProbe, &xOverlap, &yOverlap) ||
    //      map->isSolidTileAt(bottomRightProbe, &xOverlap, &yOverlap)) &&
    //     mVelocity.y > 0.0f)
    // {
    //     mPosition.y        -= yOverlap; // push up
    //     mVelocity.y         = 0.0f;
    //     mIsCollidingBottom  = true;
    // }
}

void Entity::checkCollisionX(Map *map)
{
    // if (map == nullptr) return;

    // Vector2 leftCentreProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
    //                              mPosition.y };
    // Vector2 rightCentreProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
    //                              mPosition.y };

    // float xOverlap = 0.0f;
    // float yOverlap = 0.0f;

    // // COLLISION ON RIGHT (moving right)
    // if (map->isSolidTileAt(rightCentreProbe, &xOverlap, &yOverlap) &&
    //     mVelocity.x > 0.0f && yOverlap >= 0.5f)
    // {
    //     mPosition.x       -= xOverlap * 1.01f; // push left
    //     mVelocity.x        = 0.0f;
    //     mIsCollidingRight  = true;
    // }

    // // COLLISION ON LEFT (moving left)
    // if (map->isSolidTileAt(leftCentreProbe, &xOverlap, &yOverlap) &&
    //     mVelocity.x < 0.0f && yOverlap >= 0.5f)
    // {
    //     mPosition.x      += xOverlap * 1.01f; // push right
    //     mVelocity.x       = 0.0f;
    //     mIsCollidingLeft  = true;
    // }
}

bool Entity::isColliding(Entity *other) const
{
    if (!other->isActive() || other == this) return false;

    float xDistance =
        fabs(mPosition.x - other->getPosition().x) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance =
        fabs(mPosition.y - other->getPosition().y) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}

void Entity::animate(float deltaTime)
{
    mAnimationIndices = mAnimationAtlas.at(mDirection);

    mAnimationTime        += deltaTime;
    float secondsPerFrame  = 1.0f / mFrameSpeed;

    if (mAnimationTime >= secondsPerFrame)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= mAnimationIndices.size();
    }
}

void Entity::AIWander() 
{ 
    if      (mPosition.x <= mPatrolMinX) moveRight();
    else if (mPosition.x >= mPatrolMaxX) moveLeft();
    else if (mMovement.x == 0.0f)        moveLeft(); 

}

void Entity::AIFollow(Entity *target)
{
    switch (mAIState)
    {
    case IDLE:
        // If the player approaches...
        if (Vector2Distance(mPosition, target->getPosition()) < 250.0f)
            // Switch to walking
                mAIState = WALKING;

        break;
    case WALKING:
        // Depending on where the player is in respect to their x-position
        // change direction of the NPC
        if (mPosition.x > target->getPosition().x) moveLeft();
        else                                       moveRight();

        if (mPosition.x <= mPatrolMinX && mMovement.x < 0.0f) mMovement.x = 0.0f;
        if (mPosition.x >= mPatrolMaxX && mMovement.x > 0.0f) mMovement.x = 0.0f;
        break;
    default:
        break;
    }
}

void Entity::AIActivate(Entity *target)
{
    switch (mAIType)
    {
    case WANDERER:
        AIWander();
        break;

    case FOLLOWER:
        AIFollow(target);
        break;

    case CAT:
        AICat();
        break;

    case HOPPER:
        AICat();                                    
        if (mAIState == WALKING)
        {
            float t = mAITime - mLastHop;

            if (t >= 3.0f)                         
            {
                mLastHop = mAITime;
                mHopUp   = !mHopUp;
                t        = 0.0f;
            }

            if (t < 1.0f)                          
            {
                if (mHopUp) moveUp();
                else        moveDown();
            }

            else mMovement.y = 0.0f;
        }
        else mMovement.y = 0.0f;
        break;

    case FRUIT:
        AIFruit();
        break;
    default:
        break;
    }
}

void Entity::update(
    float   deltaTime,
    Entity *player,
    Map    *map,
    Entity *collidableEntities,
    int     collisionCheckCount
)
{
    if (mEntityStatus == INACTIVE) return;

    mAITime += deltaTime;
    if (mEntityType == NPC) AIActivate(player);

    resetColliderFlags();

    mVelocity.x = mMovement.x * mSpeed;
    if (mAIType == HOPPER) mVelocity.y = mMovement.y * 150.0f;   // hop speed in px/s

    mVelocity.x += mAcceleration.x * deltaTime;
    mVelocity.y += mAcceleration.y * deltaTime;

    // ––––– JUMPING ––––– //
    if (mIsJumping)
    {
        mIsJumping   = false;
        mVelocity.y -= mJumpingPower;
    }

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(collidableEntities, collisionCheckCount);
    checkCollisionY(map);

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(collidableEntities, collisionCheckCount);
    checkCollisionX(map);

    if (mTextureType == ATLAS && GetLength(mMovement) != 0 &&
        ((mIsCollidingBottom || mAIType == CAT || mAIType == HOPPER)))
        animate(deltaTime);

    // mAITime += deltaTime;
    // if (mEntityType == NPC) AIActivate(player);

    if ((mAIType == CAT || mAIType == HOPPER) && mAIState == EATING)
    {
        if (mEatTarget == nullptr || !mEatTarget->isActive())
        {
            mEatTarget = nullptr;
            mAIState   = WALKING;
        }
        else
        {
            mEatTimer += deltaTime;

            if (mEatTimer >= mBiteInterval)
            {
                mEatTimer -= mBiteInterval;

                // One bite
                mEatTarget->mBitesLeft--;
                mFullness++;

                if (mEatTarget->mBitesLeft <= 0)
                    mEatTarget->deactivate();          // fruit eaten whole

                if (mFullness >= mHunger)
                {
                    mEatTarget->mAIState = IDLE;       // stop shaking (if it survived)
                    mEatTarget = nullptr;
                    mAIState   = LEAVING;              // full: head right
                }
                else if (!mEatTarget->isActive())
                {
                    mEatTarget = nullptr;
                    mAIState   = WALKING;              // still hungry: next fruit
                }
            }
        }
    }
}

void Entity::render()
{
    if (mEntityStatus == INACTIVE) return;

    Rectangle textureArea;

    switch (mTextureType)
    {
    case SINGLE:
        textureArea = { // top-left corner
                        0.0f,
                        0.0f,

                        // bottom-right corner (of texture)
                        static_cast<float>(mTexture.width),
                        static_cast<float>(mTexture.height)
        };
        break;
    case ATLAS:
        textureArea = getUVRectangle(
            &mTexture,
            mAnimationIndices[mCurrentFrameIndex],
            mSpriteSheetDimensions.x,
            mSpriteSheetDimensions.y
        );

    default:
        break;
    }

    Rectangle destinationArea = { mPosition.x,
                                  mPosition.y,
                                  static_cast<float>(mScale.x),
                                  static_cast<float>(mScale.y) };

    Vector2 originOffset = { static_cast<float>(mScale.x) / 2.0f,
                             static_cast<float>(mScale.y) / 2.0f };

    DrawTexturePro(
        mTexture, textureArea, destinationArea, originOffset, mAngle, WHITE
    );

    // displayCollider();
}

void Entity::displayCollider()
{
    Rectangle colliderBox = { mPosition.x - mColliderDimensions.x / 2.0f,
                              mPosition.y - mColliderDimensions.y / 2.0f,
                              mColliderDimensions.x,
                              mColliderDimensions.y };

    DrawRectangleLines(
        colliderBox.x,      // Top-left X
        colliderBox.y,      // Top-left Y
        colliderBox.width,  // Width
        colliderBox.height, // Height
        GREEN               // Color
    );
}

void Entity::AICat()
{
    switch (mAIState)
    {
        case WALKING: moveLeft();      break;
        case EATING:  resetMovement(); break;
        case LEAVING: moveRight();     break;
        default: break;
    }
}

void Entity::AIFruit()
{
    // Gentle sway when idle, fast shake when a cat is at it
    bool  eating = (mAIState == EATING);
    float speed  = eating ? 20.0f : 2.0f;
    float amount = eating ?  8.0f : 3.0f;

    mAngle = sinf(mAITime * speed) * amount;
}



