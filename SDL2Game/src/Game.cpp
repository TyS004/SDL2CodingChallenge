#include "Game.h"

Game::Game() {
	window = new Window();
	renderer = new Renderer(window);
	input = new Input();

	ctx = { window, renderer, input };
	activeScene = new ParallaxScene(ctx);

	running = true;

	dt = 0;
	fps = 0;
}

Game::~Game() {
	delete window;
	delete renderer;
	delete input;
	delete activeScene;
}

void Game::run() {
	while (running) {
		Uint64 start = SDL_GetPerformanceCounter();

		input->poll();
		if (input->isQuitRequested()) running = false;
		
		activeScene->handleInput();
		activeScene->update(dt);
		activeScene->render();

		Uint64 end = SDL_GetPerformanceCounter();
		dt = (end - start) / static_cast<float>(SDL_GetPerformanceFrequency());
		fps = 1.0f / dt;
	}
}