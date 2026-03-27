#pragma once

#include "OBB.h"
#include <OgreSceneNode.h>
#include <OgreVector3.h>

enum class BodyType
{
    STATIC,
    DYNAMIC,
    HUMAIN
};

class PhysicsBody
{
public:
    Ogre::SceneNode* mNode;
    OgreOBB mOBB;

    Ogre::Vector3 mVelocity;
    Ogre::Vector3 mForceAccumulator;

    BodyType mType;
    float mMass;
    float mInverseMass;
    float mRestitution;
    float mFriction;
    float mLinearDamping;

    PhysicsBody(Ogre::SceneNode* node, const Ogre::Vector3& size, BodyType type, float mass = 1.0f);

    void addForce(const Ogre::Vector3& force);

    void setVelocity(const Ogre::Vector3& vel);

    void integrate(float dt);
};