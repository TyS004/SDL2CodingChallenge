#pragma once

#include "Scene/Scene.h"

const int MENU_OPTION_COUNT = 4;
const int MENU_SPRITE_COUNT = MENU_OPTION_COUNT + 1;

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