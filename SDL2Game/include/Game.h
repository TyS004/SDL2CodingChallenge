#pragma once

#include "Renderer/Renderer.h"
#include "Window/Window.h"

#include "Scene/Scene.h"
#include "Scene/SceneManager.h"
#include "Scene/MenuScene/MenuScene.h"
#include "Scene/ParallaxScene/ParallaxScene.h"

#include "Input/Input.h"

#include <iostream>

class Game {
	public:
		Game();
		~Game();

		void run();
	private:
		Window* window;
		Renderer* renderer;
		Input* input;

		SceneManager* sceneManager;
		SceneContext* ctx;

		bool running;

		float dt;
		float fps;
};