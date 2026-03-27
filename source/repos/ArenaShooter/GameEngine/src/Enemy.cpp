#include "Enemy.h"

#include <OgreHlmsPbs.h>
#include <OgreSceneManager.h>
#include <OgreItem.h>
#include <OgreMeshManager.h>
#include <OgreMesh2.h>

#include "AnimatedEntity.h"
#include <OgreCamera.h>
#include <OgreMath.h>
#include <OgreQuaternion.h>
#include <OgreSceneNode.h>
#include <OgreRoot.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>

#include "ofbx.h"


Enemy::Enemy(Ogre::SceneManager* sceneMgr, Ogre::Vector3 startPos, EnemyType type)
    : m_sceneMgr(sceneMgr)
    , m_type(type)
    , m_health(100)
    , m_maxHealth(100)
    , m_speed(5.0f)
    , m_damage(10.0f)
    , m_attackRange(2.0f)
    , m_attackCooldown(1.0f)
    , m_currentCooldown(0.0f)
    , m_animation(nullptr)
{
    m_sceneNode = m_sceneMgr->getRootSceneNode(Ogre::SCENE_DYNAMIC)->createChildSceneNode(Ogre::SCENE_DYNAMIC);
    m_sceneNode->setPosition(startPos);
    Ogre::Item* item = nullptr;
}

Enemy::~Enemy()
{
    if (m_animation)
        delete m_animation;

    if (m_sceneNode)
        m_sceneMgr->destroySceneNode(m_sceneNode);
}

void Enemy::update(float dt, Ogre::Vector3 targetPos)
{
    if (m_currentCooldown > 0)
        m_currentCooldown -= dt;

    // if (m_animation)
    //      m_animation->update(dt);
}

void Enemy::takeDamage(float amount)
{
    m_health -= amount;
    if (m_health <= 0)
    {
        m_sceneNode->setVisible(false);
    }
}

Theophile::Theophile(Ogre::SceneManager* sceneMgr, Ogre::Vector3 startPos)
    : Enemy(sceneMgr, startPos, EnemyType::THEOPHILE)
{
    m_health = 50;
    m_speed = 15.0f;
    m_damage = 5.0f;
    m_attackRange = 1.5f;

    loadMats();
}

void Theophile::update(float dt, Ogre::Vector3 targetPos)
{
    Enemy::update(dt, targetPos);
    if (isDead()) return;

    Ogre::Vector3 direction = targetPos - m_sceneNode->getPosition();
    direction.y = 0;
    float dist = direction.length();
    direction.normalise();

    Ogre::Vector3 src = m_sceneNode->getOrientation() * Ogre::Vector3::UNIT_Z;
    Ogre::Quaternion quat = src.getRotationTo(direction);
    m_sceneNode->rotate(quat);

    if (dist > m_attackRange)
    {
        m_sceneNode->translate(direction * m_speed * dt, Ogre::Node::TS_WORLD);
        // if(m_animation)
        //      m_animation->play("Run");
    }

    else
    {
        if (m_currentCooldown <= 0)
        {
            m_currentCooldown = 1.0f;
            // if(m_animation)
            //      m_animation->play("Attack");
        }
    }
}

void Theophile::applyMats(const std::string& filename)
{
    if (!m_animation || !m_animation->getItem())
        return;

    Ogre::HlmsManager* hlmsMgr = Ogre::Root::getSingleton().getHlmsManager();
    Ogre::HlmsPbs* hlmsPbs = static_cast<Ogre::HlmsPbs*>(hlmsMgr->getHlms(Ogre::HLMS_PBS));

    // Material for main mesh
    Ogre::String datablockName = "EnemyMat_0";
    Ogre::HlmsPbsDatablock* datablock = static_cast<Ogre::HlmsPbsDatablock*>(
        hlmsPbs->createDatablock(datablockName, datablockName,
            Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec()));

    datablock->setWorkflow(Ogre::HlmsPbsDatablock::MetallicWorkflow);

    try
    {
        datablock->setTexture(Ogre::PBSM_DIFFUSE, filename);
    }
    catch (...)
    {
        datablock->setDiffuse(Ogre::Vector3(0.8f, 0.8f, 0.8f));
    }

    datablock->setRoughness(0.55f);
    datablock->setMetalness(0.0f);
    m_animation->getItem()->setDatablock(datablock);
}

void Theophile::loadMats()
{
    m_animation = new AnimatedEntity(m_sceneMgr);

    // Load mesh from Enemy subdirectory
    if (!m_animation->load("Enemy.mesh"))
    {
        delete m_animation;
        m_animation = nullptr;
        return;
    }

    // Play first available animation
    auto animations = m_animation->getAnimationNames();
    if (!animations.empty())
        m_animation->playAnimation(animations[0], true);

    // Scale down arms for FPS view
    m_animation->getSceneNode()->setScale(0.5f, 0.5f, 0.5f);

    // Apply materials from Enemy subdirectory
    applyMats("lambert1_Base_color.png");
}


BN::BN(Ogre::SceneManager* sceneMgr, Ogre::Vector3 startPos)
    : Enemy(sceneMgr, startPos, EnemyType::BN)
{
    m_health = 100;
    m_speed = 40.0f;
    m_attackRange = 15.0f;

    loadMats();
}

void BN::update(float dt, Ogre::Vector3 targetPos)
{
    Enemy::update(dt, targetPos);
    if (isDead())
        return;

    Ogre::Vector3 direction = targetPos - m_sceneNode->getPosition();
    direction.y = 0;
    float dist = direction.length();
    direction.normalise();

    // Force update transform before lookAt
    m_sceneNode->_getFullTransformUpdated();
    m_sceneNode->lookAt(targetPos, Ogre::Node::TS_WORLD);

    if (dist > m_attackRange)
    {
        m_sceneNode->translate(direction * m_speed * dt, Ogre::Node::TS_WORLD);
    }
    else if (dist < 5.0f)
    {
        m_sceneNode->translate(-direction * (m_speed * 0.5f) * dt, Ogre::Node::TS_WORLD);
    }
    else
    {
        if (m_currentCooldown <= 0)
        {
            m_currentCooldown = 2.0f;
        }
    }

    if (m_animation)
    {
        m_animation->update(dt);
        Ogre::SceneNode* armsNode = m_animation->getSceneNode();
    }

}

void BN::applyMats(const std::string& filename)
{
    if (!m_animation || !m_animation->getItem())
        return;

    Ogre::HlmsManager* hlmsMgr = Ogre::Root::getSingleton().getHlmsManager();
    Ogre::HlmsPbs* hlmsPbs = static_cast<Ogre::HlmsPbs*>(hlmsMgr->getHlms(Ogre::HLMS_PBS));

    // Material for main mesh
    Ogre::String datablockName = "EnemyMat_0";
    Ogre::HlmsPbsDatablock* datablock = static_cast<Ogre::HlmsPbsDatablock*>(
        hlmsPbs->createDatablock(datablockName, datablockName,
            Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec()));

    datablock->setWorkflow(Ogre::HlmsPbsDatablock::MetallicWorkflow);

    try
    {
        datablock->setTexture(Ogre::PBSM_DIFFUSE, filename);
    }
    catch (...)
    {
        datablock->setDiffuse(Ogre::Vector3(0.8f, 0.8f, 0.8f));
    }

    datablock->setRoughness(0.55f);
    datablock->setMetalness(0.0f);
    m_animation->getItem()->setDatablock(datablock);
}

void BN::loadMats()
{
    m_animation = new AnimatedEntity(m_sceneMgr);

    if (!m_animation->load("Enemy.mesh"))
    {
        delete m_animation;
        m_animation = nullptr;
        return;
    }

    Ogre::SceneNode* animNode = m_animation->getSceneNode();

    if (animNode->getParentSceneNode())
        animNode->getParentSceneNode()->removeChild(animNode);

    m_sceneNode->addChild(animNode);

    animNode->setPosition(Ogre::Vector3(0, -30.0f, 0));
    animNode->setOrientation(Ogre::Quaternion(Ogre::Degree(180), Ogre::Vector3::UNIT_Y));
	auto animations = m_animation->getAnimationNames();
    if (!animations.empty())
        m_animation->playAnimation(animations[0], true);

    animNode->setScale(0.2f, 0.2f, 0.2f);

    applyMats("lambert1_Base_color.png");
}

Volant::Volant(Ogre::SceneManager* sceneMgr, Ogre::Vector3 startPos)
    : Enemy(sceneMgr, startPos, EnemyType::VOLANT)
{
    m_health = 500;
    m_speed = 3.0f;
    m_damage = 50.0f;
    m_attackRange = 3.0f;
}

void Volant::update(float dt, Ogre::Vector3 targetPos)
{
    Enemy::update(dt, targetPos);
    if (isDead())
        return;

    Ogre::Vector3 direction = targetPos - m_sceneNode->getPosition();
    direction.y = 0;
    float dist = direction.length();
    direction.normalise();

    // Force update transform before lookAt
    m_sceneNode->_getFullTransformUpdated();
    m_sceneNode->lookAt(targetPos, Ogre::Node::TS_WORLD);

    if (dist > m_attackRange)
    {
        m_sceneNode->translate(direction * m_speed * dt, Ogre::Node::TS_WORLD);
    }
    else
    {
        if (m_currentCooldown <= 0)
        {
            m_currentCooldown = 3.0f;
        }
    }
}