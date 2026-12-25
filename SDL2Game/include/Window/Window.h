#pragma once
#include <SDL.h>

class Window {
	public:
		Window();
		~Window();

		SDL_Window* getWindow() const;

		int getWidth() const;
		int getHeight() const;
	private:
		SDL_Window* window;
};