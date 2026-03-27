#include <iostream>

#include "ProjectileSystem.h"
#include "RaycastSystem.h"
#include "Weapons.h"


//weapons method

Weapon::Weapon(const char* name, const int damage, const int max_ammo, const float reloadDuration, const float firerateBySeconds, const float bulletVelocity, const float lifetime):
	m_name(name),
	m_damage(damage),
	m_max_ammo(max_ammo),
	m_actual_ammo(max_ammo),
	m_reload_duration(reloadDuration),
	m_fire_delay(firerateBySeconds),
	m_bullet_velocity(bulletVelocity),
	m_lifetime(lifetime) {}

void Weapon::reload()
{
		if (m_is_reloading) return;
		if (m_actual_ammo == m_max_ammo) return;

		m_is_reloading = true;

		m_reload_timer = m_reload_duration;
		std::cout << "Reloading " << m_name << "..." << std::endl;

}

void Weapon::update(float deltaTime)
	{
	if (m_fire_timer > 0.f)
	{
		m_fire_timer -= deltaTime;
}

	if (m_is_reloading)
	{
		m_reload_timer -= deltaTime;
		if (m_reload_timer <= 0.f)
		{
			m_actual_ammo = m_max_ammo;
			m_is_reloading = false;
			std::cout << m_name << " reloaded." << std::endl;
}

	}
}

bool Weapon::consumeAmmo()
{
		//if (m_actual_ammo > 0)
		//{
		//	m_actual_ammo--;
		//	// Implement shooting logic
		//	return true;
		//}
		//else
		//{
		//	// clic clic
		//	std::cout << "No ammo in " << m_name << "!" << std::endl;
		//	return false;
		//}

	return true; // infinite ammo
}



//Assault rifle methods

assault_rifle::assault_rifle() : Weapon("Assault Rifle", 30, 30, 2.f, 0.1f, 500.0f, 3.0f) {}

void assault_rifle::shoot(Ogre::SceneManager* scene_manager, Ogre::SceneNode* playerNode, const Ogre::Vector3& forward)
{
	if (m_fire_timer > 0.f || !consumeAmmo())
		return;

	m_fire_timer = m_fire_delay;

	// Create projectile node
	m_projectileNode = scene_manager->getRootSceneNode()->createChildSceneNode();
	Ogre::Vector3 positionOffset(8.0f, -9.0f, -30.0f);
	Ogre::Vector3 rotationOffset = playerNode->getOrientation() * positionOffset;
	Ogre::Vector3 spawnPosition = playerNode->getPosition() + rotationOffset;
	m_projectileNode->setPosition(spawnPosition);

	// Create cube mesh
	m_projectile = scene_manager->createItem("cube_d.mesh",
		Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME,
		Ogre::SCENE_DYNAMIC);

	m_projectileNode->attachObject(m_projectile);
	m_projectileNode->setScale(0.3f, 0.3f, 0.3f);

	// Launch projectile
	ProjectileSystem::getInstance().launchProjectile(
		m_projectileNode,
		forward,
		m_bullet_velocity,
		m_lifetime
	);
}

void assault_rifle::secondary()
	{
		// Implement secondary fire mode logic
}


//Shotgun methods
shotgun::shotgun() : Weapon("Shotgun", 70, 8, 4.f, 1.f, 300.0f, 3.0f) {}

void shotgun::shoot(Ogre::SceneManager* scene_manager, Ogre::SceneNode* playerNode, const Ogre::Vector3& forward)
	{

	if (/*m_is_reloading || */m_fire_timer > 0.f || !consumeAmmo())
		return;

	m_fire_timer = m_fire_delay;

	int number_of_pellets = 8;
	float spread_angle = 20.f; // degrees

	for (int i = 0; i < number_of_pellets; ++i)
	{
		// Calculate random direction within cone
		// This is a placeholder, actual implementation would require vector math
		float spread = Ogre::Degree(10.0f).valueRadians();

		Ogre::Vector3 randomVec(
			Ogre::Math::RangeRandom(-1, 1),
			Ogre::Math::RangeRandom(-1, 1),
			Ogre::Math::RangeRandom(-1, 1)
		);


		randomVec.normalise();

		Ogre::Vector3 pellet_direction = forward + randomVec * Ogre::Math::Tan(spread);
		pellet_direction.normalise();

		m_projectileNode = scene_manager->getRootSceneNode()->createChildSceneNode();
		Ogre::Vector3 positionOffset(8.0f, -9.0f, -30.0f);
		Ogre::Vector3 rotationOffset = playerNode->getOrientation() * positionOffset;
		Ogre::Vector3 spawnPosition = playerNode->getPosition() + rotationOffset;
		m_projectileNode->setPosition(spawnPosition);

		m_projectile = scene_manager->createItem("cube_d.mesh",
			Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME,
			Ogre::SCENE_DYNAMIC);

		m_projectileNode->attachObject(m_projectile);
		m_projectileNode->setScale(0.2f, 0.2f, 0.2f);

		ProjectileSystem::getInstance().launchProjectile(
			m_projectileNode,
			pellet_direction,
			m_bullet_velocity,
			m_lifetime
		);

		std::cout << "Shotgun pellet fired!" << std::endl;
	}


}

void shotgun::reload()
	{
	if (m_is_reloading) return;
	if (m_actual_ammo >= m_max_ammo) return;

	m_is_reloading_shell = true;
	m_shell_timer = m_shell_reload_time;

	std::cout << "Start shotgun reload...\n";
}


void shotgun::secondary()
	{
		// Implement secondary fire mode logic
}

void shotgun::update(float deltatime)
{
	if (m_fire_timer > 0.f)
		m_fire_timer -= deltatime;

	if (m_is_reloading_shell)
	{
		m_shell_timer -= deltatime;

		if (m_shell_timer <= 0.f)
		{
			m_actual_ammo++;

			if (m_actual_ammo >= m_max_ammo)
			{
				m_is_reloading_shell = false;
				std::cout << "Shotgun reloaded.\n";
			}
			else
			{
				m_shell_timer = m_shell_reload_time;
				std::cout << "Loaded one shell. Current ammo: " << m_actual_ammo << "\n";
			}
		}
	}
}

// sniper rifle methods


sniper_rifle::sniper_rifle() :Weapon("Sniper Rifle", 90, 5, 10.f, 5.0f, 100.0f, 10.0f){}

void sniper_rifle::shoot(Ogre::SceneManager* scene_manager, Ogre::SceneNode* playerNode, const Ogre::Vector3& forward)
{
	//if (m_is_reloading) return;
	if (m_fire_timer > 0.f)
	{
		// Still in fire delay
		return;
	}
	if (!consumeAmmo())
	{
		return;
	}
	m_fire_timer = m_fire_delay;
	Ogre::Vector3 origin = playerNode->getPosition();
	auto hits = RaycastSystem::getInstance().fireRay(scene_manager, origin, forward, max_range);

	for (auto& hit : hits)
	{
		std::cout << "Sniper hit at distance: " << hit.m_distance << " The object" << hit.m_object << "\n";
		//inflict damage to the hit object if it has a health component
	}

	m_projectileNode = scene_manager->getRootSceneNode()->createChildSceneNode();
	Ogre::Vector3 positionOffset(8.0f, -9.0f, -30.0f);
	Ogre::Vector3 rotationOffset = playerNode->getOrientation() * positionOffset;
	Ogre::Vector3 spawnPosition = playerNode->getPosition() + rotationOffset;
	m_projectileNode->setPosition(spawnPosition);

	m_projectile = scene_manager->createItem("cube_d.mesh",
		Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME,
		Ogre::SCENE_DYNAMIC);

	m_projectileNode->attachObject(m_projectile);
	m_projectileNode->setScale(0.1f, 0.1f, 300.f);

	ProjectileSystem::getInstance().launchProjectile(playerNode, forward, 0.0f, sniper_lifetime);

}

void sniper_rifle::reload()
	{

	if (m_is_reloading) return;
	if (m_actual_ammo == m_max_ammo) return;
	m_is_reloading = true;
	m_reload_timer = 4.0f;
	std::cout << "Reloading " << m_name << "..." << std::endl;
}

void sniper_rifle::secondary()
{
	// Implement secondary fire mode logic
}
