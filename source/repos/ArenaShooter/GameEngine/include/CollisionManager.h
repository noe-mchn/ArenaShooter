#pragma once

#include "OBB.h"
#include <vector>
#include <functional>
#include <memory>
#include <algorithm>

enum class CollisionLayer
{
    DEFAULT,
    PLAYER,
    ENEMY,
    WALL,
    ITEM
};

struct Collider
{
    OgreOBB obb;

    CollisionLayer layer;

    std::vector<CollisionLayer> collidesWith;

    int entityId;
    bool isStatic;

    using OnCollisionCallback = std::function<void(const CollisionResult&, Collider*)>;
    OnCollisionCallback onCollision;

    Collider() : layer(CollisionLayer::DEFAULT), entityId(-1), isStatic(false)
    {
    }
};

class CollisionManager
{
private:
    std::vector<std::shared_ptr<Collider>> mColliders;

public:
    CollisionManager() = default;

    std::shared_ptr<Collider> addCollider(Ogre::SceneNode* node,
        const Ogre::Vector3& size,
        CollisionLayer layer = CollisionLayer::DEFAULT,
        int entityId = -1);

    void removeCollider(std::shared_ptr<Collider> collider);
    void update();

private:
    bool canCollide(CollisionLayer targetLayer, const std::vector<CollisionLayer>& allowedList)
    {
        for (const auto& allowed : allowedList)
        {
            if (allowed == targetLayer)
                return true;
        }
        return false;
    }
};