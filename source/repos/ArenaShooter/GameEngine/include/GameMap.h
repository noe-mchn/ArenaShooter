#pragma once
#include <OgreSceneManager.h>
#include <vector>
#include <string>

class GameMap
{
public:
    GameMap(Ogre::SceneManager* sceneMgr, Ogre::Root* root);
    ~GameMap();

    void loadFromFBX(const std::string& fbxPath);
    void update(float deltaTime);

private:
    Ogre::SceneManager* m_sceneMgr;
    Ogre::Root* m_root;

    std::vector<Ogre::SceneNode*> m_sceneNodes;
    std::vector<Ogre::Item*> m_items;
};