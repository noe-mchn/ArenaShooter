#pragma once
#include "OgreSceneNode.h"
#include "Projectiles.h"

class ProjectileSystem
{
	std::vector<Projectile> m_projectiles;

public:

	static ProjectileSystem& getInstance();

	void launchProjectile(Ogre::SceneNode* startNode, const Ogre::Vector3& direction, const float velocity, const float lifetime);

			
	void updateProjectiles(float deltaTime);

	std::vector<Projectile>& getProjectiles() { return m_projectiles; }
};
