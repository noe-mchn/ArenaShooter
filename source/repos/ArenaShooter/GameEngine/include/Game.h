#pragma once
#include "TutorialGameState.h"
#include "Player.h"
#include "AnimatedEntity.h"
#include "GameMap.h"
#include  "Enemy.h"
#include "CollisionManager.h"

class Game : public Demo::TutorialGameState
{
public:
	Game(const Ogre::String& helpDescription) : TutorialGameState(helpDescription) {}

	void createScene01() override;
	void update(float timeSinceLast) override;

	void keyPressed(const SDL_KeyboardEvent& arg) override;
	void keyReleased(const SDL_KeyboardEvent& arg) override;
	void mouseMoved(const SDL_Event& arg) override;
	void mousePressed(const SDL_MouseButtonEvent& arg, Uint8 id) override;
	void mouseReleased(const SDL_MouseButtonEvent& arg, Uint8 id) override;

	Player* m_player = nullptr;
	StateMachine m_playerStateMachine;
	GameMap* m_gameMap = nullptr;
	std::unique_ptr<CollisionManager> mCollisionManager;
	std::vector<Enemy*> m_enemies;

	std::vector<AnimatedEntity*> m_animatedEntities;

};