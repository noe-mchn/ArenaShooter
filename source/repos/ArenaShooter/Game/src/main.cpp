#include "Game.h"
#include "GraphicsSystem.h"
#include "MainEntryPointHelper.h"
#include "MainEntryPoints.h"

void Demo::MainEntryPoints::createSystems(GameState** outGraphicsGameState,
                                          GraphicsSystem** outGraphicsSystem,
                                          GameState** outLogicGameState,
                                          LogicSystem** outLogicSystem)
{
	Game* gameState = new Game("My Game");
	GraphicsSystem* graphicsSystem = new GraphicsSystem(gameState);

	gameState->_notifyGraphicsSystem(graphicsSystem);

	*outGraphicsGameState = gameState;
	*outGraphicsSystem = graphicsSystem;
}

void Demo::MainEntryPoints::destroySystems(GameState* graphicsGameState,
                                               GraphicsSystem* graphicsSystem,
                                               GameState* logicGameState,
                                               LogicSystem* logicSystem)
{
	delete graphicsSystem;
	delete graphicsGameState;
}

const char* Demo::MainEntryPoints::getWindowTitle()
{
	return "My Game Window";
}

#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32
INT WINAPI WinMainApp(HINSTANCE hInst, HINSTANCE hPrevInstance, LPSTR strCmdLine, INT nCmdShow)
#else
int mainApp(int argc, const char* argv[])
#endif
{
    return Demo::MainEntryPoints::mainAppSingleThreaded(DEMO_MAIN_ENTRY_PARAMS);
}