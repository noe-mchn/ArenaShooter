#pragma once
#include "OgreSceneNode.h"

class Projectile
{
	Ogre::SceneNode* m_node;
	Ogre::Vector3 m_direction;
	float m_velocity;
	float m_lifetime;

public:
	Projectile(Ogre::SceneNode* startNode, Ogre::Vector3 shootDirection, const float vel, const float lifeTime);

	float getVelocity() const;
	float getLifetime() const;
	const Ogre::Vector3& getDirection() const;
	Ogre::SceneNode* getNode() const;

	void setLifetime(float lifeTime);

	void updateLifeTime(const float deltaTime);

	bool isDead() const;

};
