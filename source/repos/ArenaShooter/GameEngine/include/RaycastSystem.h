#pragma once
#include "OgreRay.h"
#include "OgreSceneManager.h"
#include "OgreHlms.h"
#include "OgreManualObject2.h"
#include "Raycast.h"

class RaycastSystem {
	Ogre::Ray m_raycasts;

public:
	static RaycastSystem& getInstance();


	struct HitInfo {
		Ogre::MovableObject* m_object;
		Ogre::Vector3 m_position;
		float m_distance;
	};

	static std::vector<HitInfo> fireRay(
		Ogre::SceneManager* sceneManager,
		const Ogre::Vector3& origin,
		const Ogre::Vector3& direction,
		float maxrange
	);
};