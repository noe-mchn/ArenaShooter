#pragma once
#include "OgreSceneNode.h"
#include "OgreItem.h"

class Weapon
{
protected:
	const char* m_name;
	int m_damage;
	int m_max_ammo;
	int m_actual_ammo;
	bool m_is_reloading = false;
	float m_reload_timer = 0.f; // seconds
	float m_reload_duration = 2.f; // seconds
	float m_fire_delay = 0.f; // seconds between shots
	float m_fire_timer = 0.f; // seconds
	float m_bullet_velocity = 0.0f; // units per second
	float m_lifetime = 5.0f; // seconds

public:
	Weapon(const char* name, const int damage, const int max_ammo, const float reloadDuration, const float firerateBySeconds, const float bulletVelocity, const float lifetime);
	virtual void reload();

	virtual void update(float deltaTime);

	virtual bool consumeAmmo();

	virtual void shoot(Ogre::SceneManager* sceneMgr, Ogre::SceneNode* playerNode, const Ogre::Vector3& forward) = 0;

};

class assault_rifle : public Weapon
{

public:
	assault_rifle();
	Ogre::Item* m_projectile = nullptr;
	Ogre::SceneNode* m_projectileNode = nullptr;

	void shoot(Ogre::SceneManager* scene_manager, Ogre::SceneNode* playerNode, const Ogre::Vector3& forward) override;

	static void secondary();

};

class shotgun : public Weapon
{

public:
	shotgun();

	Ogre::Item* m_projectile = nullptr;
	Ogre::SceneNode* m_projectileNode = nullptr;
	bool m_is_reloading_shell = false;
	float m_shell_timer = 0.f;
	float m_shell_reload_time = 1.0f; // 1 second per shell

	void shoot(Ogre::SceneManager* scene_manager, Ogre::SceneNode* playerNode, const Ogre::Vector3& forward) override;
	void reload() ;
	void update(float deltatime) override;

	static void secondary();

};

class sniper_rifle : public Weapon
{
private:
	float max_range = 500.0f; // units
	float sniper_lifetime = 0.2f;
	Ogre::Item* m_projectile = nullptr;
	Ogre::SceneNode* m_projectileNode = nullptr;
public:
	sniper_rifle();
	//Weapons specific methods can be added here
	void shoot(Ogre::SceneManager* scene_manager, Ogre::SceneNode* playerNode, const Ogre::Vector3& forward) override;
	void reload() override;

	static void secondary();
		// Implement secondary fire mode logic
};