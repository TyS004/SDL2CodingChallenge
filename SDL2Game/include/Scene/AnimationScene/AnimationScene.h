#pragma once

#include "Scene/Scene.h"

const int FRAME_COUNT = 8;

class AnimationScene : public Scene {
public:
	AnimationScene(SceneContext* ctx);
	~AnimationScene();

	void handleInput() override;
	void update(float dt) override;
	void render() override;
private:
	Sprite* sprites[FRAME_COUNT];

	int currentAnimationFrame;
	int currentGameFrame;
	int animationSpeed;

	float rotationSpeed;
	float rotationAngle;

	bool animationPaused;
};
