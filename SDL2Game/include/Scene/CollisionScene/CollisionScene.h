#pragma once

#include "Scene/Scene.h"

const int WIDTH = 10;
const int HEIGHT = 10;

class CollisionScene : public Scene {
public:
	CollisionScene(SceneContext* ctx);
	~CollisionScene();

	void handleInput() override;
	void update(float dt) override;
	void render() override;
private:
	Sprite* player;
	
	int tilemap[WIDTH][HEIGHT];
};