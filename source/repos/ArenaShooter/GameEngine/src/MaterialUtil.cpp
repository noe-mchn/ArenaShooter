#include "MaterialUtil.h"
#include <OgreItem.h>
#include <OgreRoot.h>
#include <OgreHlmsManager.h>
#include <OgreHlmsPbs.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreRenderSystem.h>

std::unordered_set<std::string> MaterialHelper::loadedTextures;

void MaterialHelper::preloadTexturesFromFBX(const ofbx::IScene* scene, Ogre::Root* root)
{
    loadedTextures.clear();

    Ogre::HlmsManager* hlmsManager = root->getHlmsManager();
    Ogre::HlmsPbs* hlmsPbs = static_cast<Ogre::HlmsPbs*>(hlmsManager->getHlms(Ogre::HLMS_PBS));

    int meshCount = scene->getMeshCount();
    for (int i = 0; i < meshCount; i++)
    {
        const ofbx::Mesh* mesh = scene->getMesh(i);
        const ofbx::Material* material = mesh->getMaterial(0);

        if (!material) 
            continue;

        Ogre::String datablockName = "FBXMat_" + Ogre::StringConverter::toString(i);

        // Skip if datablock already exists
        if (hlmsPbs->getDatablock(datablockName))
            continue;

        // Create datablock with textures
        Ogre::HlmsPbsDatablock* datablock = static_cast<Ogre::HlmsPbsDatablock*>(
            hlmsPbs->createDatablock(datablockName, datablockName,
                Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec()));

        // Set diffuse color
        ofbx::Color diffuseColor = material->getDiffuseColor();
        datablock->setDiffuse(Ogre::Vector3(diffuseColor.r, diffuseColor.g, diffuseColor.b));

        // Set roughness
        auto shininess = material->getShininess();
        auto roughness = 1.0f - (shininess / 100.0f);
        datablock->setRoughness(roughness);

        // Load textures
        const ofbx::Texture* diffuseTex = material->getTexture(ofbx::Texture::DIFFUSE);
        if (diffuseTex)
        {
            ofbx::DataView pathView = diffuseTex->getRelativeFileName();
            if (pathView.begin && pathView.end > pathView.begin)
            {
                std::string fullPath(pathView.begin, pathView.end);
                size_t lastSlash = fullPath.find_last_of("/\\");
                std::string texFilename = (lastSlash != std::string::npos) ? fullPath.substr(lastSlash + 1) : fullPath;

                try 
                {
                    datablock->setTexture(Ogre::PBSM_DIFFUSE, texFilename);
                }
                catch (...) {}
            }
        }

        const ofbx::Texture* normalTex = material->getTexture(ofbx::Texture::NORMAL);
        if (normalTex)
        {
            ofbx::DataView pathView = normalTex->getRelativeFileName();
            if (pathView.begin && pathView.end > pathView.begin)
            {
                std::string fullPath(pathView.begin, pathView.end);
                size_t lastSlash = fullPath.find_last_of("/\\");
                std::string texFilename = (lastSlash != std::string::npos) ? fullPath.substr(lastSlash + 1) : fullPath;

                try
                {
                    datablock->setTexture(Ogre::PBSM_NORMAL, texFilename);
                }
                catch (...) {}
            }
        }

        const ofbx::Texture* emissiveTex = material->getTexture(ofbx::Texture::EMISSIVE);
        if (emissiveTex)
        {
            ofbx::DataView pathView = emissiveTex->getRelativeFileName();
            if (pathView.begin && pathView.end > pathView.begin)
            {
                std::string fullPath(pathView.begin, pathView.end);
                size_t lastSlash = fullPath.find_last_of("/\\");
                std::string texFilename = (lastSlash != std::string::npos) ? fullPath.substr(lastSlash + 1) : fullPath;

                try 
                {
                    datablock->setTexture(Ogre::PBSM_EMISSIVE, texFilename);
                }
                catch (...) {}
            }
        }
    }
}

void MaterialHelper::applyMaterialFromFBX(Ogre::Item* item, const ofbx::Mesh* mesh, int meshIdx, Ogre::Root* root)
{
    Ogre::HlmsManager* hlmsManager = root->getHlmsManager();
    Ogre::HlmsPbs* hlmsPbs = static_cast<Ogre::HlmsPbs*>(hlmsManager->getHlms(Ogre::HLMS_PBS));

    Ogre::String datablockName = "FBXMat_" + Ogre::StringConverter::toString(meshIdx);

    // Get existing datablock created during preload
    Ogre::HlmsDatablock* datablock = hlmsPbs->getDatablock(datablockName);

    if (datablock)
        item->setDatablock(datablock);
}