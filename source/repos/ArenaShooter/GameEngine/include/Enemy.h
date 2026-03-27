#pragma once
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreVector3.h>
#include "AnimatedEntity.h" 

enum class EnemyType
{
    THEOPHILE,
    BN,
    VOLANT
};

class Enemy
{
public:
    Enemy(Ogre::SceneManager* sceneMgr, Ogre::Vector3 startPos, EnemyType type);
    virtual ~Enemy();

    virtual void update(float dt, Ogre::Vector3 targetPos);

    // Gameplay
    void takeDamage(float amount);
    bool isDead() const { return m_health <= 0; }

    // Getters
    Ogre::SceneNode* getSceneNode() { return m_sceneNode; }
    Ogre::Vector3 getPosition() const { return m_sceneNode->getPosition(); }
    EnemyType getType() const { return m_type; }

protected:
    Ogre::SceneManager* m_sceneMgr;
    Ogre::SceneNode* m_sceneNode;
    AnimatedEntity* m_animation;

    // Stats
    float m_health;
    float m_maxHealth;
    float m_speed;
    float m_damage;
    float m_attackRange;
    float m_attackCooldown;
    float m_currentCooldown;

    EnemyType m_type;
};

class Theophile : public Enemy
{
public:
    Theophile(Ogre::SceneManager* sceneMgr, Ogre::Vector3 startPos);
    void update(float dt, Ogre::Vector3 targetPos) override;
    void applyMats(const std::string& filename);
    void loadMats();
};

class BN : public Enemy
{
public:
    BN(Ogre::SceneManager* sceneMgr, Ogre::Vector3 startPos);
    void update(float dt, Ogre::Vector3 targetPos) override;
    void applyMats(const std::string& filename);
    void loadMats();
};

class Volant : public Enemy
{
public:
    Volant(Ogre::SceneManager* sceneMgr, Ogre::Vector3 startPos);
    void update(float dt, Ogre::Vector3 targetPos) override;
};