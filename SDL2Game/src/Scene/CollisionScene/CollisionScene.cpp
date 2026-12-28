#include "Scene/CollisionScene/CollisionScene.h"
#include "Scene/MenuScene/MenuScene.h"
#include "Scene/SceneManager.h"

#include <iostream>

CollisionScene::CollisionScene(SceneContext* ctx) : Scene(ctx) {
	player = new Sprite();
	playerSpeed = 500.0f;

	const char* map[ROWS] = {
	"................................",
	"................................",
	"................................",
	"..##########........##########..",
	"..##########........##########..",
	"..##########........##########..",
	"..##########........##########..",
	"..##########........##########..",
	"..############################..",
	"..############################..",
	"..##########........##########..",
	"..##########........##########..",
	"..##########........##########..",
	"..##########........##########..",
	"..##########........##########..",
	"................................",
	"................................",
	"................................"
	};

	Transform2D* t = player->getTransform();
	t->pos.x = (ctx->window->getWidth() / 2);
	t->pos.y = (ctx->window->getHeight() / 2);
	t->scale.x = TILE_SIZE;
	t->scale.y = TILE_SIZE;

	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < COLUMNS; col++) {
			tilemap[row][col] = map[row][col] == '#' ? TileType::Walkable : TileType::Empty;
		}
	}

	for (int r = 0; r < ROWS; r++) {
		for (int c = 0; c < COLUMNS; c++) {
			if (tilemap[r][c] == TileType::Empty) continue;

			if (r > 0 && tilemap[r - 1][c] == TileType::Walkable)           edges[r][c] |= UP;
			if (r < ROWS - 1 && tilemap[r + 1][c] == TileType::Walkable)    edges[r][c] |= DOWN;
			if (c > 0 && tilemap[r][c - 1] == TileType::Walkable)           edges[r][c] |= LEFT;
			if (c < COLUMNS - 1 && tilemap[r][c + 1] == TileType::Walkable) edges[r][c] |= RIGHT;
		}
	}
}

CollisionScene::~CollisionScene() {
	delete player;
}

void CollisionScene::handleInput() {
	//std::cout << "Input handler called\n";

	if (ctx->input->isKeyPressed(SDLK_BACKSPACE)){
		ctx->sceneManager->changeScene<MenuScene>();
		return;
	}

	playerVelocity = { 0.0f, 0.0f };
	if (ctx->input->isKeyDown(SDLK_UP)) {
		playerVelocity.y = -1.0f;
	}
	if (ctx->input->isKeyDown(SDLK_DOWN)) {
		playerVelocity.y = 1.0f;
	}
	if (ctx->input->isKeyDown(SDLK_LEFT)) {
		playerVelocity.x =-1.0f;
	}
	if (ctx->input->isKeyDown(SDLK_RIGHT)) {
		playerVelocity.x = 1.0f;
	}
	playerVelocity.normalize();
}

void CollisionScene::update(float dt) {
	Vector2D displacement = playerVelocity * playerSpeed * std::min(dt, 0.05f);
	Transform2D* t = player->getTransform();

	//Check Individually on X and Y
	t->pos.x += displacement.x;
	if (isColliding()) {
		resolveCollision({ displacement.x, 0.0f });
		//std::cout << "COLLIDING" << std::endl;
	}
	t->pos.y += displacement.y;
	if (isColliding()) {
		resolveCollision({ 0.0f, displacement.y });
		//std::cout << "COLLIDING" << std::endl;
	}

	///std::cout << "Velocity: " << playerVelocity.x << ", " << playerVelocity.y << std::endl;
}

void CollisionScene::render() {
	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < COLUMNS; col++) {
			if(tilemap[row][col] == TileType::Walkable)
				ctx->renderer->renderTile({col * TILE_SIZE, row * TILE_SIZE}, TILE_SIZE);
		}
	}

	ctx->renderer->renderSprite(player);
}

bool CollisionScene::isColliding() {

	Transform2D* t = player->getTransform();
	int left = t->pos.x / TILE_SIZE;
	int right = (t->pos.x + t->scale.x - 1) / TILE_SIZE;

	int top = t->pos.y / TILE_SIZE;
	int bottom = (t->pos.y + t->scale.y - 1) / TILE_SIZE;

	//Out of Bounds
	if (left < 0 || right >= COLUMNS ||
		top < 0 || bottom >= ROWS) {
		return true;
	}
	//Edge Check
	if (right > left && (!(edges[top][left] & RIGHT) || !(edges[bottom][left] & RIGHT)))
		return true;
	if (bottom > top && (!(edges[top][left] & DOWN) || !(edges[top][right] & DOWN)))
		return true;

	//Check If perfectly in Empty Tile (Should Normally Never Happen)
	if (tilemap[top][left] == TileType::Empty ||
		tilemap[top][right] == TileType::Empty ||
		tilemap[bottom][left] == TileType::Empty ||
		tilemap[bottom][right] == TileType::Empty) {
		return true;
	}
	
	return false;
}


void CollisionScene::resolveCollision(Vector2D displacement) {
	Transform2D* playerTransform = player->getTransform();

	//X Dir
	if (displacement.x > 0) {
		int wallCol = (playerTransform->pos.x + playerTransform->scale.x - 1) / TILE_SIZE;
		playerTransform->pos.x = wallCol * TILE_SIZE - playerTransform->scale.x;
	}
	else if (displacement.x < 0) {
		int wallCol = playerTransform->pos.x / TILE_SIZE;
		playerTransform->pos.x = (wallCol + 1) * TILE_SIZE;
	}

	//Y Dir
	if (displacement.y > 0) {
		int wallRow = (playerTransform->pos.y + playerTransform->scale.y - 1) / TILE_SIZE;
		playerTransform->pos.y = wallRow * TILE_SIZE - playerTransform->scale.y;
	}
	else if (displacement.y < 0) {
		int wallRow = playerTransform->pos.y / TILE_SIZE;
		playerTransform->pos.y = (wallRow + 1) * TILE_SIZE;
	}

}