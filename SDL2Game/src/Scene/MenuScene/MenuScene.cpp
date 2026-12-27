#include "Scene/MenuScene/MenuScene.h"
#include "Scene/ParallaxScene/ParallaxScene.h"
#include "Scene/AnimationScene/AnimationScene.h"
#include "Scene/CollisionScene/CollisionScene.h"

#include "Scene/SceneManager.h"

#include <iostream>

MenuScene::MenuScene(SceneContext* ctx) : Scene(ctx) {
	selection = 0;

	float centerWidth = ctx->window->getWidth() / 2;
	float thirdHeight = ctx->window->getHeight() / 3;

	const float scale = 1.0f;

	float selectionWidth = static_cast<int>(688 * scale);  // 516
	float selectionHeight = static_cast<int>(150 * scale);  // 36

	float selectionX = centerWidth - selectionWidth / 2;

	sprites[0] = new Sprite("assets/menu/parallax_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX, 0}, {selectionWidth, selectionHeight} });
	sprites[1] = new Sprite("assets/menu/animation_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX, thirdHeight}, {selectionWidth, selectionHeight} });
	sprites[2] = new Sprite("assets/menu/collision_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX, thirdHeight * 2}, {selectionWidth, selectionHeight} });
	sprites[3] = new Sprite("assets/menu/arrow_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX - selectionWidth / 2, 0}, {selectionWidth, selectionHeight} });
}

MenuScene::~MenuScene() {
	for (int i = 0; i < 4; i++) {
		delete sprites[i];
	}
}

void MenuScene::handleInput() {
	if (ctx->input->isKeyPressed(SDLK_UP)) {
		selection = (selection + 2) % 3;
	}
	if (ctx->input->isKeyPressed(SDLK_DOWN)) {
		selection = (selection + 1) % 3;
	}
	if (ctx->input->isKeyPressed(SDLK_RETURN)) {
		switch (selection) {
			case 0:
				ctx->sceneManager->changeScene<ParallaxScene>();
				break;
			case 1:
				ctx->sceneManager->changeScene<AnimationScene>();
				break;
			case 2:
				ctx->sceneManager->changeScene<CollisionScene>();
			default:
				break;
		}
	}
}

void MenuScene::update(float dt) {
	sprites[3]->getTransform()->pos.y = selection * ctx->window->getHeight() / 3;
}

void MenuScene::render() {
	for (Sprite* sprite : sprites) {
		ctx->renderer->renderSprite(sprite);
	}
}