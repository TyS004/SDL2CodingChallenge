#pragma once

#include "Scene/Scene.h"

const int PARALLAX_SPRITE_COUNT = 1;

class ParallaxScene : public Scene {
public:
	ParallaxScene(SceneContext& ctx);
	~ParallaxScene();

	void update() override;
	void render() override;
	void handleInput() override;
private:
	const int SPRITE_COUNT = 1;
	Sprite* sprites[PARALLAX_SPRITE_COUNT];
};