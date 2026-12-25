#include "Scene/MenuScene/MenuScene.h"
#include <iostream>

MenuScene::MenuScene(SceneContext& ctx) : Scene(ctx) {
	selection = 0;

	int centerWidth = ctx.window->getWidth() / 2;
	int thirdHeight = ctx.window->getHeight() / 3;

	const float scale = 1.0f;

	const int selectionWidth = static_cast<int>(688 * scale);  // 516
	const int selectionHeight = static_cast<int>(150 * scale);  // 36

	const int selectionX = centerWidth - selectionWidth / 2;

	sprites[0] = new Sprite("assets/menu/parallax_selection.bmp", ctx.renderer->getRenderer(),
		{ {selectionX, 0}, {selectionWidth, selectionHeight} });
	sprites[1] = new Sprite("assets/menu/animation_selection.bmp", ctx.renderer->getRenderer(),
		{ {selectionX, thirdHeight}, {selectionWidth, selectionHeight} });
	sprites[2] = new Sprite("assets/menu/collision_selection.bmp", ctx.renderer->getRenderer(),
		{ {selectionX, thirdHeight * 2}, {selectionWidth, selectionHeight} });
	sprites[3] = new Sprite("assets/menu/arrow_selection.bmp", ctx.renderer->getRenderer(),
		{ {selectionX - selectionWidth / 2, 0}, {selectionWidth, selectionHeight} });
}

MenuScene::~MenuScene() {
	for (int i = 0; i < 4; i++) {
		delete sprites[i];
	}
}

void MenuScene::handleInput() {
	if (ctx.input->isKeyPressed(SDLK_UP)) {
		selection = (selection + 2) % 3;
	}
	if (ctx.input->isKeyPressed(SDLK_DOWN)) {
		selection = (selection + 1) % 3;
	}
	if (ctx.input->isKeyPressed(SDLK_ESCAPE)) {
		ctx.input->requestQuit();
	}
}

void MenuScene::update() {
	Transform2D arrowTransform = sprites[3]->getTransform();
	arrowTransform.pos.y = selection * ctx.window->getHeight() / 3;
	sprites[3]->setTransform(arrowTransform);
}

void MenuScene::render() {
	ctx.renderer->clear();

	for (Sprite* sprite : sprites) {
		ctx.renderer->renderSprite(sprite);
	}

	ctx.renderer->present();
}