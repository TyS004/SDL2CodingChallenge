#include "Scene/SceneManager.h"

SceneManager::SceneManager(SceneContext* ctx) {
	this->ctx = ctx;
	activeScene = nullptr;
	pendingScene = nullptr;
}

SceneManager::~SceneManager() {
	if (activeScene) delete activeScene;
	if (pendingScene) delete pendingScene;
}

void SceneManager::handleInput() {
	activeScene->handleInput();
}
 
void SceneManager::update(float dt) {
	activeScene->update(dt);
}

void SceneManager::render() {
	ctx->renderer->clear();
	activeScene->render();
	ctx->renderer->present();
}

void SceneManager::processSceneChange() {
	// If there is a pending scene change, then delete old active scene and make it point to new allocation
	// Then set the pending ptr to nullptr so pending and active dont both point to the current scene

	// Now pendingScene is always nullptr unless we request a change, 
	// and active scene always points to the current scene in play

	if (pendingScene) {
		if (activeScene) delete activeScene;
		activeScene = pendingScene;
		pendingScene = nullptr;
	}
}
