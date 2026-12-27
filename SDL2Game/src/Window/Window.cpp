#include "Window/Window.h"
#include <iostream>

Window::Window() {
	width = 1920;
	height = 1080;

	window = nullptr;
	window = SDL_CreateWindow("SDLCodingChallenge", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
		width, height, SDL_WINDOW_SHOWN);
	if (!window) {
		SDL_Log("Could Not Create Window : %s", SDL_GetError());
	}

	isFullscreen = false;
}

Window::~Window() {
	SDL_DestroyWindow(this->window);
}

void Window::toggleFullscreen() {
	SDL_SetWindowFullscreen(window, isFullscreen ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
	isFullscreen = !isFullscreen;
}

SDL_Window* Window::getWindow() const {
	return window;
}

int Window::getHeight() const {
	return height;
}

int Window::getWidth() const {
	return width;
}