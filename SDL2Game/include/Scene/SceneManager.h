#pragma once

#include "Scene/Scene.h"
#include <iostream>

const int SCENE_COUNT = 4;

class SceneManager {
public:
	SceneManager(SceneContext* ctx);
	~SceneManager();

	void handleInput();
	void update(float dt);
	void render();
	
	template <typename T>
	void changeScene() { 
		// If theres no active scene allocate mem there else allocate to the pending scene
		// Pass ctx which includes ref to this obj in memory so scenes can swap between eachother
		if (!activeScene)  activeScene  = new T(ctx);
		else			   pendingScene = new T(ctx);
	}
	void processSceneChange();

private:
	SceneContext* ctx;

	Scene* activeScene;
	Scene* pendingScene;
};