#pragma once

#include "Scene/Scene.h"

const int PARALLAX_SPRITE_COUNT = 4;

enum ParallaxSprite {
	ParallaxFG1,
	ParallaxFG2,
	ParallaxBG1,
	ParallaxBG2
};

class ParallaxScene : public Scene {
public:
	ParallaxScene(SceneContext* ctx);
	~ParallaxScene();

	void update(float dt) override;
	void render() override;
	void handleInput() override;

	void wrapSprites(Transform2D& t1, Transform2D& t2);
private:
	Sprite* sprites[PARALLAX_SPRITE_COUNT];
	float scrollVelocity;
	float parallaxFactor;
};