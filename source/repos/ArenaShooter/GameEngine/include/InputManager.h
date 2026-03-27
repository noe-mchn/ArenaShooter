#pragma once

#include <SDL.h>
#include <unordered_map>

class InputManager
{
public:
	InputManager() {};

	bool keyPressed(const SDL_KeyboardEvent& arg);

	bool keyReleased(const SDL_KeyboardEvent& arg);

	bool mouseMoved(const SDL_Event& arg);

	void ProcessEvent(const SDL_Event& arg);

	bool isKeyDown(SDL_Scancode scancode) const;
	
	bool isKeyPressed(SDL_Scancode scancode) const;

	bool isKeyReleased(SDL_Scancode scancode) const;

	bool mouseClicked(const SDL_MouseButtonEvent& arg);

	bool isMouseClickDown(SDL_Scancode& scancode) const;

	bool isMouseClickReleased(SDL_Scancode scancode) const;

protected:
	bool m_moveForward = false; // Z
	bool m_moveBackward = false; // S

	bool m_moveRight = false; //D
	bool m_moveLeft = false; //Q

	bool m_JumpInput = false; //Space

	bool m_mouseMoved = false; //Mouse

	bool m_M1clicked = false; ///Mouse clic 1

private:
	std::unordered_map<SDL_Scancode, bool> currentKeys;
	std::unordered_map<SDL_Scancode, bool> previousKeys;
};