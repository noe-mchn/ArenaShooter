#include "Physic.h"
#include <OgreMath.h>
#include <algorithm>

PhysicsBody::PhysicsBody(Ogre::SceneNode* node, const Ogre::Vector3& size, BodyType type, float mass)
    : mNode(node)
    , mVelocity(Ogre::Vector3::ZERO)
    , mForceAccumulator(Ogre::Vector3::ZERO)
    , mType(type)
    , mRestitution(0.0f)
    , mFriction(0.5f)
    , mLinearDamping(0.1f)
{
    mOBB.parentNode = node;
    mOBB.setSize(size);
    mOBB.updateFromNode();

    if (mType == BodyType::STATIC)
    {
        mMass = 0.0f;
        mInverseMass = 0.0f;
    }

    else
    {
        mMass = mass;
        mInverseMass = (mass > 0.0001f) ? 1.0f / mass : 0.0f;
    }

    if (mType == BodyType::HUMAIN)
    {
        mLinearDamping = 5.0f;
        mRestitution = 0.0f;
    }
}

void PhysicsBody::addForce(const Ogre::Vector3& force)
{
    if (mType == BodyType::STATIC) return;

    mForceAccumulator += force;
}

void PhysicsBody::setVelocity(const Ogre::Vector3& vel)
{
    if (mType == BodyType::STATIC) return;
    mVelocity = vel;
}

void PhysicsBody::integrate(float dt)
{
    if (mType == BodyType::STATIC) return;

    Ogre::Vector3 acceleration = mForceAccumulator * mInverseMass;

    mVelocity += acceleration * dt;

    float dampingFactor = std::pow(1.0f / (1.0f + mLinearDamping), dt);
    mVelocity *= dampingFactor;

    mNode->translate(mVelocity * dt);

    mForceAccumulator = Ogre::Vector3::ZERO;

    mOBB.updateFromNode();
}