#include "ProjectileSystem.h"
#include <iostream>

ProjectileSystem& ProjectileSystem::getInstance()
{
	static ProjectileSystem PS_instance;
	return PS_instance;
}

void ProjectileSystem::launchProjectile(Ogre::SceneNode* startNode, const Ogre::Vector3& direction, const float velocity, const float lifetime)
{
	Projectile newProjectile(startNode, direction, velocity, lifetime);
	// Initialize projectile position and direction
	m_projectiles.push_back(newProjectile);
	std::cout << "Spawn projectile at: "
		<< startNode->getPosition().x << ", "
		<< startNode->getPosition().y << ", "
		<< startNode->getPosition().z << std::endl;
}

void ProjectileSystem::updateProjectiles(float deltaTime)
{
	for (int i = m_projectiles.size() - 1; i >= 0; --i) {
		Projectile& p = m_projectiles[i];

		Ogre::SceneNode* node = p.getNode();

		node->translate(p.getDirection() * p.getVelocity() * deltaTime);

		p.updateLifeTime(deltaTime);

		if (p.isDead()) {
			Ogre::SceneNode* parent = node->getParentSceneNode();
			if (parent)
				parent->removeAndDestroyChild(node);

			m_projectiles.erase(m_projectiles.begin() + i);
		}
	}
}
