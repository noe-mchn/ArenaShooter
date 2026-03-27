#include "GameMap.h"
#include <OgreSceneManager.h>
#include <OgreItem.h>
#include <OgreRoot.h>
#include "FBXReader.h"
#include "MaterialUtil.h"
#include "ofbx.h"

GameMap::GameMap(Ogre::SceneManager* sceneMgr, Ogre::Root* root)
    : m_sceneMgr(sceneMgr), m_root(root)
{
    loadFromFBX("../../../res/IleFinale(1).fbx");
}

GameMap::~GameMap()
{
    m_items.clear();
    m_sceneNodes.clear();
}

void GameMap::loadFromFBX(const std::string& fbxPath)
{
    // Load FBX scene
    auto fileData = FBXReader::loadFile(fbxPath.c_str());
    ofbx::IScene* scene = ofbx::load(fileData.data(), fileData.size(),
        (ofbx::u64)ofbx::LoadFlags::NONE);

    if (!scene)
        throw std::runtime_error("Failed to parse FBX file");

    // Preload all textures
    MaterialHelper::preloadTexturesFromFBX(scene, m_root);

    // Process all meshes in FBX
    int loadedCount = 0;
    for (int i = 0; i < scene->getMeshCount(); i++)
    {
        const ofbx::Mesh* mesh = scene->getMesh(i);
        Ogre::Item* item = FBXReader::createItemFromFBX(m_sceneMgr, mesh, i);

        if (item)
        {
            // Apply FBX material
            MaterialHelper::applyMaterialFromFBX(item, mesh, i, m_root);

            // Create scene node and apply FBX transform
            Ogre::SceneNode* node = m_sceneMgr->getRootSceneNode(Ogre::SCENE_DYNAMIC)
                ->createChildSceneNode(Ogre::SCENE_DYNAMIC);

            ofbx::DMatrix globalTransform = mesh->getGlobalTransform();

            Ogre::Vector3 position;
            Ogre::Quaternion rotation;
            Ogre::Vector3 scale;

            FBXReader::extractTransform(globalTransform, position, rotation, scale);

            node->setPosition(position);
            node->setOrientation(rotation);
            node->setScale(scale);
            node->attachObject(item);

            m_items.push_back(item);
            m_sceneNodes.push_back(node);

            loadedCount++;
        }
    }
    scene->destroy();

    if (loadedCount == 0)
        throw std::runtime_error("No valid meshes found in FBX");
}

void GameMap::update(float deltaTime)
{
    // Rotate all loaded meshes for testing
    for (size_t i = 0; i < m_sceneNodes.size(); i++)
    {
        //m_sceneNodes[i]->roll(Ogre::Radian(deltaTime * 1), Ogre::Node::TS_LOCAL);
    }
}