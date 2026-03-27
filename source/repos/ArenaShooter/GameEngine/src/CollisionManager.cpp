#include "CollisionManager.h"

std::shared_ptr<Collider> CollisionManager::addCollider(Ogre::SceneNode* node,
    const Ogre::Vector3& size,
    CollisionLayer layer,
    int entityId)
{
    auto collider = std::make_shared<Collider>();
    collider->obb.parentNode = node;
    collider->obb.setSize(size);

    collider->layer = layer;
    collider->entityId = entityId;
    collider->isStatic = (layer == CollisionLayer::WALL);

    collider->collidesWith = { CollisionLayer::DEFAULT, CollisionLayer::PLAYER, CollisionLayer::ENEMY, CollisionLayer::WALL };

    mColliders.push_back(collider);
    return collider;
}

void CollisionManager::removeCollider(std::shared_ptr<Collider> collider)
{

    auto it = std::remove(mColliders.begin(), mColliders.end(), collider);
    if (it != mColliders.end())
    {
        mColliders.erase(it, mColliders.end());
    }
}

void CollisionManager::update()
{
    for (auto& col : mColliders)
    {
        if (!col->isStatic && col->obb.parentNode)
        {
            col->obb.updateFromNode();
        }
    }

    for (size_t i = 0; i < mColliders.size(); ++i)
    {
        for (size_t j = i + 1; j < mColliders.size(); ++j)
        {

            Collider* colA = mColliders[i].get();
            Collider* colB = mColliders[j].get();

            if (colA->isStatic && colB->isStatic)
                continue;

            bool A_hits_B = canCollide(colB->layer, colA->collidesWith);

            bool B_hits_A = canCollide(colA->layer, colB->collidesWith);

            if (!A_hits_B && !B_hits_A)
                continue;

            CollisionResult res = CollisionDetector::CheckOBB(colA->obb, colB->obb);

            if (res.isColliding)
            {
                if (A_hits_B && colA->onCollision)
                {
                    colA->onCollision(res, colB);
                }

                if (B_hits_A && colB->onCollision)
                {
                    CollisionResult resForB = res;
                    resForB.normal = -res.normal;
                    colB->onCollision(resForB, colA);
                }
            }
        }
    }
}