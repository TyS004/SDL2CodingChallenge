#include "Window/Window.h"
#include <iostream>

const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;

Window::Window() {
	window = nullptr;
	window = SDL_CreateWindow("SDLCodingChallenge", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
		SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
	if (!window) {
		SDL_Log("Could Not Create Window : %s", SDL_GetError());
	}
}

Window::~Window() {
	SDL_DestroyWindow(this->window);
}

SDL_Window* Window::getWindow() const {
	return window;
}

int Window::getHeight() const {
	return SCREEN_HEIGHT;
}

int Window::getWidth() const {
	return SCREEN_WIDTH;
}