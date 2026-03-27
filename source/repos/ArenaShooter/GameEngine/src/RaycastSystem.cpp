#include "RaycastSystem.h"


RaycastSystem& RaycastSystem::getInstance()
{
	static RaycastSystem RS_instance;
	return RS_instance;
}


std::vector<RaycastSystem::HitInfo> RaycastSystem::fireRay(Ogre::SceneManager* sceneManager, const Ogre::Vector3& origin, const Ogre::Vector3& direction, float maxrange)
{
	std::vector<HitInfo> detectedHits;

	Ogre::Ray ray(origin, direction);
	Ogre::RaySceneQuery* query = sceneManager->createRayQuery(ray);
	query->setSortByDistance(true);

	Ogre::RaySceneQueryResult& result = query->execute();

	for (auto& entry : result) {

		if (!entry.movable) break;

		if (entry.distance > maxrange) break;

		HitInfo validHit;
		validHit.m_object = entry.movable;
		validHit.m_distance = entry.distance;
		validHit.m_position = origin + direction * entry.distance;

		detectedHits.push_back(validHit);

	}

	sceneManager->destroyQuery(query);
	return detectedHits;
}
