#pragma once

#include "OgreVector3.h"
#include "OgreQuaternion.h"
#include "OgreSceneNode.h"

struct OgreOBB
{
    Ogre::Vector3 center;
    Ogre::Vector3 axes[3];

    Ogre::Vector3 halfExtents;
    Ogre::Vector3 localHalfExtents;

    Ogre::SceneNode* parentNode;

    OgreOBB()
        : center(Ogre::Vector3::ZERO)
        , halfExtents(Ogre::Vector3::UNIT_SCALE)
        , localHalfExtents(Ogre::Vector3::UNIT_SCALE)
        , parentNode(nullptr)
    {
        axes[0] = Ogre::Vector3::UNIT_X;
        axes[1] = Ogre::Vector3::UNIT_Y;
        axes[2] = Ogre::Vector3::UNIT_Z;
    }

    void setSize(const Ogre::Vector3& halfSize)
    {
        localHalfExtents = halfSize;
        halfExtents = halfSize;
    }

    void updateFromNode();

    float getRadius() const
    {
        return halfExtents.length();
    }
};

struct CollisionResult
{
    bool isColliding;
    float depth;
    Ogre::Vector3 normal;
    Ogre::Vector3 contactPoint;

    CollisionResult(bool col = false, float d = 0.0f, const Ogre::Vector3& n = Ogre::Vector3::ZERO, const Ogre::Vector3& cp = Ogre::Vector3::ZERO)
        : isColliding(col), depth(d), normal(n), contactPoint(cp)
    {
    }
};

class CollisionDetector
{
public:
    static CollisionResult CheckOBB(const OgreOBB& a, const OgreOBB& b);

    static void ResolveOverlap(Ogre::SceneNode* nodeToMove, const CollisionResult& result);

private:
    static Ogre::Vector3 GetSupportPoint(const OgreOBB& obb, const Ogre::Vector3& dir);
    static bool testAxis(const Ogre::Vector3& axis, const Ogre::Vector3& rPos, const OgreOBB& a,
        const OgreOBB& b, float& minOverlap, Ogre::Vector3& bestAxis);
};