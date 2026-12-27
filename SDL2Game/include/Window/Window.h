#pragma once
#include <SDL.h>

class Window {
public:
	Window();
	~Window();

	void toggleFullscreen();

	SDL_Window* getWindow() const;

	int getWidth() const;
	int getHeight() const;
private:
	SDL_Window* window;

	int width;
	int height;

	bool isFullscreen;
};