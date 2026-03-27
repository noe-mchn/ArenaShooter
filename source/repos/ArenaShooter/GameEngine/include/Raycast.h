#pragma once

#include "OgreVector3.h"

class Raycast
{
	Ogre::SceneNode* m_node;
	Ogre::Vector3 m_direction;
	float m_range;

public:
	const Ogre::Vector3& getDirection() const;
	Ogre::SceneNode* getNode() const;
	float getRange() const;
	Raycast(Ogre::SceneNode* startNode,
		Ogre::Vector3 shootDirection,
		const float range);
};
