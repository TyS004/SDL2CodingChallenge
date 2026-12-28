#pragma once

#include "Scene/Scene.h"

const int ROWS = 18;
const int COLUMNS = 32;

enum Edge : std::uint8_t {
	UP    =  1 << 0,
	DOWN  =  1 << 1,
	LEFT  =  1 << 2,
	RIGHT =  1 << 3 
};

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

	std::uint8_t edges[ROWS][COLUMNS] = {};
	
	TileType tilemap[ROWS][COLUMNS];
};