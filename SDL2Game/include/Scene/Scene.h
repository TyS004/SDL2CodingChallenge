#pragma once
#include "Input/Input.h"
#include "Renderer/Renderer.h"
#include "Window/Window.h"

struct SceneContext {
	Window* window;
	Renderer* renderer;
	Input* input;
};

class Scene {
protected:
	SceneContext ctx;
public:
	Scene(SceneContext& ctx) : ctx(ctx) {};
	virtual ~Scene() {};

	virtual void handleInput() = 0;
	virtual void update(float dt) = 0;
	virtual void render() = 0;
};