#pragma once

#include "Scene/Scene.h"

const int ROWS = 18;
const int COLUMNS = 32;

const float TILE_SIZE = 60.0f;

enum class TileType {
	Empty,
	Walkable
};

class CollisionScene : public Scene {
public:
	CollisionScene(SceneContext* ctx);
	~CollisionScene();

	void handleInput() override;
	void update(float dt) override;
	void render() override;

	bool isColliding();
	void resolveCollision(Vector2D displacement);
private:
	Sprite* player;
	Vector2D playerVelocity{ 0.0f, 0.0f };
	float playerSpeed;
	
	TileType tilemap[ROWS][COLUMNS];
};