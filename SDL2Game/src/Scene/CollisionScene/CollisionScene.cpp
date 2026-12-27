#include "Scene/CollisionScene/CollisionScene.h"
#include "Scene/MenuScene/MenuScene.h"
#include "Scene/SceneManager.h"

CollisionScene::CollisionScene(SceneContext* ctx) : Scene(ctx) {
	player = new Sprite();

	Transform2D* t = player->getTransform();
	t->pos.x = (ctx->window->getWidth() / 2) - (t->scale.x / 2);
	t->pos.x = (ctx->window->getHeight() / 2) - (t->scale.y / 2);
}

CollisionScene::~CollisionScene() {
	delete player;
}

void CollisionScene::handleInput() {
	if (ctx->input->isKeyPressed(SDLK_BACKSPACE)){
		ctx->sceneManager->changeScene<MenuScene>();
	}
}

void CollisionScene::update(float dt) {
	if (ctx->input->isKeyDown(SDLK_w)) {
		player->getTransform()->pos.x += 0.5 * dt;
	}
}

void CollisionScene::render() {
	ctx->renderer->renderSprite(player);
}