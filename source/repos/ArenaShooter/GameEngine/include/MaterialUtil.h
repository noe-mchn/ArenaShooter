#pragma once
#include <OgreItem.h>
#include "ofbx.h"

class MaterialHelper
{
public:
    // Create PBS material from FBX material data
    static void applyMaterialFromFBX(Ogre::Item* item, const ofbx::Mesh* mesh, int meshIdx, Ogre::Root* root);

    // Preload all unique textures from FBX scene
    static void preloadTexturesFromFBX(const ofbx::IScene* scene, Ogre::Root* root);

private:
    static std::unordered_set<std::string> loadedTextures;
};