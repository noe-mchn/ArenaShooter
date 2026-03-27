#include  "Projectiles.h"

Projectile::Projectile(Ogre::SceneNode* startNode, Ogre::Vector3 shootDirection, const float vel, const float lifeTime) :
	m_node(startNode),
	m_direction(shootDirection),
	m_velocity(vel),
	m_lifetime(lifeTime) {
}

float Projectile::getVelocity() const { return m_velocity; }

float Projectile::getLifetime()  const { return m_lifetime; }

const Ogre::Vector3& Projectile::getDirection() const { return m_direction; }

Ogre::SceneNode* Projectile::getNode() const { return m_node; }

void Projectile::setLifetime(float lifeTime) { m_lifetime = lifeTime; }

void Projectile::updateLifeTime(const float deltaTime) { m_lifetime -= deltaTime; }

bool Projectile::isDead() const { return m_lifetime <= 0.0f; }