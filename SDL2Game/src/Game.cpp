#include "Game.h"

Game::Game() {
	window = new Window();
	renderer = new Renderer(window);
	input = new Input();

	ctx = new SceneContext{ window, renderer, input, nullptr};
	sceneManager = new SceneManager(ctx);
	ctx->sceneManager = sceneManager;
	sceneManager->changeScene<MenuScene>();

	running = true;

	dt = 0;
	fps = 0;
}

Game::~Game() {
	delete sceneManager;
	delete ctx;
	delete input;
	delete renderer;
	delete window;
}

void Game::run() {
	while (running) {
		Uint64 start = SDL_GetPerformanceCounter();

		input->poll();
		if (input->isQuitRequested()) running = false;
		if (input->isFullScreenRequested()) window->toggleFullscreen();
		
		sceneManager->handleInput();
		sceneManager->update(dt);
		sceneManager->render();
		sceneManager->processSceneChange();

		const Uint64 frameTicks = SDL_GetPerformanceFrequency() / 60;
		while (SDL_GetPerformanceCounter() - start < frameTicks) {
			SDL_Delay(1);
		}

		Uint64 end = SDL_GetPerformanceCounter();
		dt = (end - start) / static_cast<float>(SDL_GetPerformanceFrequency());
		fps = 1.0f / dt;
	}
}