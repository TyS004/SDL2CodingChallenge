#pragma once

#include "Scene/Scene.h"

const int MENU_SPRITE_COUNT = 4;

class MenuScene : public Scene {
public:
	MenuScene(SceneContext* ctx);
	~MenuScene();

	void update(float dt) override;
	void render() override;
	void handleInput() override;

	void activateSelection(); 
private:
	Sprite* sprites[MENU_SPRITE_COUNT];

	int selection;
};