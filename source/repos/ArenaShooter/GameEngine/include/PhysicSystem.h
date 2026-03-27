#pragma once

#include "CollisionManager.h"
#include "OgreSceneNode.h"
#include <vector>
#include <memory>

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

    float mMass;
    float mInverseMass;
    float mRestitution;
    float mFriction;
    float mLinearDamping;

    BodyType mType;

    PhysicsBody(Ogre::SceneNode* node, const Ogre::Vector3& size, BodyType type, float mass = 1.0f);

    void addForce(const Ogre::Vector3& force);

    void setVelocity(const Ogre::Vector3& vel) { mVelocity = vel; }

    void integrate(float dt);
};

class PhysicsWorld
{
private:
    std::vector<std::shared_ptr<PhysicsBody>> mBodies;
    Ogre::Vector3 mGravity;
    int mSolverIterations;

public:
    PhysicsWorld();

    std::shared_ptr<PhysicsBody> createBody(Ogre::SceneNode* node, const Ogre::Vector3& size, BodyType type, float mass = 70.0f);

    void stepSimulation(float dt);

private:
    void solveCollision(PhysicsBody* A, PhysicsBody* B, const CollisionResult& res);

    void positionalCorrection(PhysicsBody* A, PhysicsBody* B, const CollisionResult& res);
};