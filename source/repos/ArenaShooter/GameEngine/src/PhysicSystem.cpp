#include "PhysicSystem.h"
#include "OgreMath.h"

PhysicsBody::PhysicsBody(Ogre::SceneNode* node, const Ogre::Vector3& size, BodyType type, float mass)
    : mNode(node)
    , mVelocity(Ogre::Vector3::ZERO)
    , mForceAccumulator(Ogre::Vector3::ZERO)
    , mType(type)
    , mRestitution(0.0f)
    , mFriction(0.2f)
    , mLinearDamping(0.9f)
{
    mOBB.parentNode = node;
    mOBB.setSize(size);
    mOBB.updateFromNode();

    if (type == BodyType::STATIC)
    {
        mMass = 0.0f;
        mInverseMass = 0.0f;
    }

    else
    {
        mMass = mass;
        mInverseMass = (mass > 0.0f) ? 1.0f / mass : 0.0f;
    }

    if (type == BodyType::HUMAIN)
    {
        mRestitution = 0.0f;
        mLinearDamping = 0.8f;
    }
}

void PhysicsBody::addForce(const Ogre::Vector3& force)
{
    if (mType == BodyType::STATIC) return;
    mForceAccumulator += force;
}

void PhysicsBody::integrate(float dt)
{
    if (mType == BodyType::STATIC)
        return;

    Ogre::Vector3 accel = mForceAccumulator * mInverseMass;

    mVelocity += accel * dt;

    mVelocity *= std::pow(mLinearDamping, dt);

    mNode->translate(mVelocity * dt);

    mForceAccumulator = Ogre::Vector3::ZERO;
    mOBB.updateFromNode();
}

PhysicsWorld::PhysicsWorld()
    : mGravity(Ogre::Vector3(0, -9.81f, 0))
    , mSolverIterations(4)
{
}

std::shared_ptr<PhysicsBody> PhysicsWorld::createBody(Ogre::SceneNode* node, const Ogre::Vector3& size, BodyType type, float mass)
{
    auto body = std::make_shared<PhysicsBody>(node, size, type, mass);
    mBodies.push_back(body);
    return body;
}

void PhysicsWorld::stepSimulation(float dt)
{
    for (auto& body : mBodies)
    {
        if (body->mType != BodyType::STATIC)
        {
            body->addForce(mGravity * body->mMass);
        }
    }

    for (auto& body : mBodies)
    {
        body->integrate(dt);
    }

    for (int it = 0; it < mSolverIterations; ++it)
    {
        bool collisionHappened = false;

        for (size_t i = 0; i < mBodies.size(); ++i)
        {
            for (size_t j = i + 1; j < mBodies.size(); ++j)
            {
                PhysicsBody* A = mBodies[i].get();
                PhysicsBody* B = mBodies[j].get();

                if (A->mType == BodyType::STATIC && B->mType == BodyType::STATIC)
                    continue;

                CollisionResult res = CollisionDetector::CheckOBB(A->mOBB, B->mOBB);

                if (res.isColliding)
                {
                    solveCollision(A, B, res);
                    positionalCorrection(A, B, res);
                    collisionHappened = true;
                }
            }
        }

        if (!collisionHappened)
            break;
    }
}

void PhysicsWorld::solveCollision(PhysicsBody* A, PhysicsBody* B, const CollisionResult& res)
{
    Ogre::Vector3 rv = B->mVelocity - A->mVelocity;

    float velAlongNormal = rv.dotProduct(res.normal);

    if (velAlongNormal > 0)
        return;

    float e = std::min(A->mRestitution, B->mRestitution);

    bool isFPSCharacter = (A->mType == BodyType::HUMAIN || B->mType == BodyType::HUMAIN);

    if (isFPSCharacter)
    {
        if (A->mType == BodyType::HUMAIN)
        {
            float dot = A->mVelocity.dotProduct(res.normal);
            if (dot > 0) A->mVelocity -= res.normal * dot;
        }

        if (B->mType == BodyType::HUMAIN)
        {
            float dot = B->mVelocity.dotProduct(-res.normal);
            if (dot > 0) B->mVelocity -= (-res.normal) * dot;
        }

        return;
    }

    float j = -(1 + e) * velAlongNormal;
    j /= (A->mInverseMass + B->mInverseMass);

    Ogre::Vector3 impulse = res.normal * j;

    if (A->mType != BodyType::STATIC)
        A->mVelocity -= impulse * A->mInverseMass;

    if (B->mType != BodyType::STATIC)
        B->mVelocity += impulse * B->mInverseMass;
}

void PhysicsWorld::positionalCorrection(PhysicsBody* A, PhysicsBody* B, const CollisionResult& res)
{
    const float percent = 0.4f;
    const float slop = 0.01f;

    float depth = std::max(res.depth - slop, 0.0f);
    Ogre::Vector3 correction = res.normal * (depth / (A->mInverseMass + B->mInverseMass)) * percent;

    if (A->mType != BodyType::STATIC)
    {
        A->mNode->translate(-correction * A->mInverseMass);
        A->mOBB.updateFromNode();
    }

    if (B->mType != BodyType::STATIC)
    {
        B->mNode->translate(correction * B->mInverseMass);
        B->mOBB.updateFromNode();
    }
}