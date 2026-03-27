#include "Raycast.h"

Raycast::Raycast(Ogre::SceneNode* startNode, Ogre::Vector3 shootDirection, const float range) :
	m_node(startNode),
	m_direction(shootDirection),
	m_range(range) {}

const Ogre::Vector3& Raycast::getDirection() const { return m_direction; }

Ogre::SceneNode* Raycast::getNode() const  { return m_node; }

float Raycast::getRange() const { return m_range; }
