#include "Game.h"

#include <OgreCamera.h>
#include <OgreRoot.h>
#include <fstream>

#include "GraphicsSystem.h"
#include "OgreSceneManager.h"
#include "ProjectileSystem.h"

void Game::createScene01()
{
	TutorialGameState::createScene01();

	// Add resource locations for textures and models
	Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
		"../../../res/textures", "FileSystem",
		Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
		"../../../res/models", "FileSystem",
		Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

    Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
        "../../../res/models/Player", "FileSystem",
        Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

    Ogre::ResourceGroupManager::getSingleton().addResourceLocation(
        "../../../res/models/Enemy", "FileSystem",
        Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	Ogre::SceneManager* sceneMgr = mGraphicsSystem->getSceneManager();
	Ogre::Camera* camera = mGraphicsSystem->getCamera();

	// Setup directional light
	Ogre::Light* light = sceneMgr->createLight();
	Ogre::SceneNode* lightNode = sceneMgr->getRootSceneNode()
		->createChildSceneNode();
	light->setType(Ogre::Light::LT_DIRECTIONAL);
	light->setPowerScale(2.5f);
	light->setDiffuseColour(1.0f, 1.0f, 1.0f);
	lightNode->setDirection(Ogre::Vector3(-0.3f, -1.0f, -0.2f).normalisedCopy());
	lightNode->attachObject(light);

	// Setup camera for large scenes
	camera->setNearClipDistance(1.0f);
	camera->setFarClipDistance(100000.0f);
	camera->setPosition(Ogre::Vector3(0, 0, 0));

	// Create player with FPS arms
	m_player = new Player(sceneMgr, camera, m_playerStateMachine);

    Enemy* bn = new BN(sceneMgr, Ogre::Vector3(-100, 0.5f, 100));
	m_enemies.push_back(bn);

	// Create and load game map
	m_gameMap = new GameMap(sceneMgr, mGraphicsSystem->getRoot());

	// Enable clustered forward rendering
	sceneMgr->setForwardClustered(true, 16, 8,
		24, 96, 0, 0,
		5, 500);
}

void Game::update(float timeSinceLast)
{
    TutorialGameState::update(timeSinceLast);

    // Update Player
    if (m_player) 
        m_player->update(timeSinceLast);

    // Update Map
    if (m_gameMap) 
        m_gameMap->update(timeSinceLast);

    Ogre::Vector3 playerPos = Ogre::Vector3::ZERO;
    if (m_player) playerPos = m_player->getPosition();

    for (auto it = m_enemies.begin(); it != m_enemies.end(); )
    {
        Enemy* e = *it;
        if (e)
        {
            e->update(timeSinceLast, playerPos);

            if (e->isDead())
            {
                delete e;
                it = m_enemies.erase(it);
                continue;
            }
        }
        ++it;
    }

    ProjectileSystem::getInstance().updateProjectiles(timeSinceLast);

    auto& projectiles = ProjectileSystem::getInstance().getProjectiles();

    std::ofstream logFile("debug. txt", std::ios::app);
    logFile << "=== FRAME ===\n";
    logFile << "Projectiles: " << projectiles.size() << "\n";

    for (auto& proj : projectiles)
    {
        if (proj.isDead()) continue;
        Ogre::SceneNode* pNode = proj.getNode();
        if (!pNode) continue;

        Ogre::Vector3 projPos = pNode->_getDerivedPositionUpdated();
        logFile << "Balle: " << projPos << "\n";

        for (Enemy* e : m_enemies)
        {
            if (e->isDead()) continue;
            Ogre::Vector3 enemyPos = e->getSceneNode()->_getDerivedPositionUpdated();
            float dist = projPos.distance(enemyPos);
            logFile << "  Ennemi: " << enemyPos << " Distance: " << dist << "\n";

            if (dist < 100.0f)
            {
                e->takeDamage(30.0f);
                pNode->setVisible(false);
                pNode->setPosition(0, -5000, 0);
                break;
            }
        }
    }
    logFile.close();

    for (AnimatedEntity* entity : m_animatedEntities)
    {
        if (entity) entity->update(timeSinceLast);
    }
}

void Game::keyPressed(const SDL_KeyboardEvent& arg)
{
	// Forward key press to player
	if (m_player)
		m_player->handleKeyPress(arg);

	TutorialGameState::keyPressed(arg);
}

void Game::keyReleased(const SDL_KeyboardEvent& arg)
{
	// Forward key release to player
	if (m_player)
		m_player->handleKeyRelease(arg);

	TutorialGameState::keyReleased(arg);
}

void Game::mouseMoved(const SDL_Event& arg)
{
	// Forward mouse movement to player
	if (m_player)
		m_player->handleMouseMove(arg);

	TutorialGameState::mouseMoved(arg);
}

void Game::mousePressed(const SDL_MouseButtonEvent& arg, Uint8 id)
{
	if (m_player)
		m_player->handleMousePress(arg);

	TutorialGameState::mousePressed(arg, id);
}

void Game::mouseReleased(const SDL_MouseButtonEvent& arg, Uint8 id)
{
	if (m_player)
		m_player->handleMouseRelease(arg);

	TutorialGameState::mouseReleased(arg, id);
}