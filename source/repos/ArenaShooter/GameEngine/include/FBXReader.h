#pragma once
#include "ofbx.h"
#include "TutorialGameState.h"

class FBXReader
{
public:
	FBXReader() = default;
	~FBXReader() = default;

	// Load FBX file into memory
	static std::vector<uint8_t> loadFile(const char* path);

	// Extract position, rotation and scale from FBX matrix
	static void extractTransform(const ofbx::DMatrix& matrix, Ogre::Vector3& position,
		Ogre::Quaternion& rotation, Ogre::Vector3& scale);

	// Convert FBX mesh to Ogre Item
	static Ogre::Item* createItemFromFBX(Ogre::SceneManager* sceneMgr, const ofbx::Mesh* mesh, int meshIdx);
};