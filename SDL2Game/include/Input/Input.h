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

	bool isMouseButtonPressed(Uint8 button) const;
	void getMousePosition(int& x, int& y) const;
private:
	SDL_Event e;

	bool quitRequested = false;
	bool fullscreenRequested = false;
	bool hasFocus = true;
 
	std::unordered_map<SDL_Keycode, bool> keysDown;
	std::unordered_map<SDL_Keycode, bool> keysPressed;
	std::unordered_map<SDL_Keycode, bool> keysReleased;

	std::unordered_map<Uint8, bool> mouseButtonsPressed;

	int mouseX = 0;
	int mouseY = 0;
};