#include "OBB.h"
#include "OgreSceneNode.h"
#include "OgreMath.h"

void OgreOBB::updateFromNode()
{
    if (!parentNode) return;

    center = parentNode->_getDerivedPositionUpdated();
    Ogre::Quaternion q = parentNode->_getDerivedOrientationUpdated();

    axes[0] = q.xAxis();
    axes[1] = q.yAxis();
    axes[2] = q.zAxis();

    Ogre::Vector3 scale = parentNode->_getDerivedScaleUpdated();

    halfExtents.x = localHalfExtents.x * Ogre::Math::Abs(scale.x);
    halfExtents.y = localHalfExtents.y * Ogre::Math::Abs(scale.y);
    halfExtents.z = localHalfExtents.z * Ogre::Math::Abs(scale.z);
}

Ogre::Vector3 CollisionDetector::GetSupportPoint(const OgreOBB& obb, const Ogre::Vector3& dir)
{
    Ogre::Vector3 result = obb.center;
    result += obb.axes[0] * (dir.dotProduct(obb.axes[0]) > 0 ? obb.halfExtents.x : -obb.halfExtents.x);
    result += obb.axes[1] * (dir.dotProduct(obb.axes[1]) > 0 ? obb.halfExtents.y : -obb.halfExtents.y);
    result += obb.axes[2] * (dir.dotProduct(obb.axes[2]) > 0 ? obb.halfExtents.z : -obb.halfExtents.z);
    return result;
}

bool CollisionDetector::testAxis(const Ogre::Vector3& axis, const Ogre::Vector3& rPos, const OgreOBB& a,
    const OgreOBB& b, float& minOverlap, Ogre::Vector3& bestAxis)
{
    Ogre::Real lenSq = axis.squaredLength();
    if (lenSq < 1e-6f) return false;

    Ogre::Vector3 n = axis.normalisedCopy();

    Ogre::Real rA =
        Ogre::Math::Abs(a.axes[0].dotProduct(n) * a.halfExtents.x) +
        Ogre::Math::Abs(a.axes[1].dotProduct(n) * a.halfExtents.y) +
        Ogre::Math::Abs(a.axes[2].dotProduct(n) * a.halfExtents.z);

    Ogre::Real rB =
        Ogre::Math::Abs(b.axes[0].dotProduct(n) * b.halfExtents.x) +
        Ogre::Math::Abs(b.axes[1].dotProduct(n) * b.halfExtents.y) +
        Ogre::Math::Abs(b.axes[2].dotProduct(n) * b.halfExtents.z);

    Ogre::Real dist = Ogre::Math::Abs(rPos.dotProduct(n));
    Ogre::Real overlap = (rA + rB) - dist;

    if (overlap < 0) return true;

    if (overlap < minOverlap)
    {
        minOverlap = overlap;
        bestAxis = n;
        if (bestAxis.dotProduct(rPos) < 0)
            bestAxis = -bestAxis;
    }
    return false;
}

CollisionResult CollisionDetector::CheckOBB(const OgreOBB& a, const OgreOBB& b)
{
    Ogre::Vector3 rPos = b.center - a.center;

    float distSq = rPos.squaredLength();
    float radiusSum = a.getRadius() + b.getRadius();
    if (distSq > radiusSum * radiusSum) return CollisionResult(false);

    float minOverlap = Ogre::Math::POS_INFINITY;
    Ogre::Vector3 bestAxis = Ogre::Vector3::ZERO;

    for (int i = 0; i < 3; ++i)
    {
        if (testAxis(a.axes[i], rPos, a, b, minOverlap, bestAxis))
            return CollisionResult(false);
    }

    for (int i = 0; i < 3; ++i)
    {
        if (testAxis(b.axes[i], rPos, a, b, minOverlap, bestAxis))
            return CollisionResult(false);
    }

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            Ogre::Vector3 axis = a.axes[i].crossProduct(b.axes[j]);
            if (testAxis(axis, rPos, a, b, minOverlap, bestAxis))
                return CollisionResult(false);
        }
    }

    Ogre::Vector3 contactP = GetSupportPoint(b, -bestAxis);
    return CollisionResult(true, minOverlap, bestAxis, contactP);
}

void CollisionDetector::ResolveOverlap(Ogre::SceneNode* nodeToMove, const CollisionResult& result)
{
    if (!result.isColliding || !nodeToMove)
        return;

    nodeToMove->setPosition(nodeToMove->getPosition() + (-result.normal * result.depth));
}