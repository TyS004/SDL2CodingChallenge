#pragma once
#include <SDL.h>
#include <unordered_map>

class Input {
public:
	Input();
	~Input();

	void poll();

	bool isQuitRequested();
	bool isFullScreenRequested();
	void requestQuit();

	bool isKeyDown(SDL_Keycode key) const;
	bool isKeyPressed(SDL_Keycode key) const;
	bool isKeyReleased(SDL_Keycode key) const;
private:
	SDL_Event e;

	bool quitRequested = false;
	bool fullscreenRequested = false;
	bool hasFocus = true;
 
	std::unordered_map<SDL_Keycode, bool> keysDown;
	std::unordered_map<SDL_Keycode, bool> keysPressed;
	std::unordered_map<SDL_Keycode, bool> keysReleased;
};