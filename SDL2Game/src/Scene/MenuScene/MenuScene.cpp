#include "Scene/MenuScene/MenuScene.h"
#include "Scene/ParallaxScene/ParallaxScene.h"
#include "Scene/AnimationScene/AnimationScene.h"
#include "Scene/CollisionScene/CollisionScene.h"

#include "Scene/SceneManager.h"

#include <iostream>

MenuScene::MenuScene(SceneContext* ctx) : Scene(ctx) {
	selection = 0;

	float centerWidth = ctx->window->getWidth() / 2;
	float fourthHeight = ctx->window->getHeight() / MENU_OPTION_COUNT;

	float selectionWidth = 688.0f; 
	float selectionHeight = 150.0f; 

	float selectionX = centerWidth - selectionWidth / 2;

	sprites[0] = new Sprite("assets/menu/parallax_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX, 0}, {selectionWidth, selectionHeight} });
	sprites[1] = new Sprite("assets/menu/animation_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX, fourthHeight}, {selectionWidth, selectionHeight} });
	sprites[2] = new Sprite("assets/menu/collision_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX, fourthHeight * 2}, {selectionWidth, selectionHeight} });
	sprites[3] = new Sprite("assets/menu/quit_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX, fourthHeight * 3}, {selectionWidth, selectionHeight} });

	sprites[4] = new Sprite("assets/menu/arrow_selection.bmp", ctx->renderer->getRenderer(),
		{ {selectionX - selectionWidth / 2, 0}, {selectionWidth, selectionHeight} });
}

MenuScene::~MenuScene() {
	for (int i = 0; i < MENU_SPRITE_COUNT; i++) {
		delete sprites[i];
	}
}

void MenuScene::handleInput() {
	if (ctx->input->isKeyPressed(SDLK_UP)) {
		selection = (selection + MENU_OPTION_COUNT - 1) % MENU_OPTION_COUNT;
	}
	if (ctx->input->isKeyPressed(SDLK_DOWN)) {
		selection = (selection + 1) % MENU_OPTION_COUNT;
	}

	int mouseX, mouseY;
	ctx->input->getMousePosition(mouseX, mouseY);

	float logicalX, logicalY;
	SDL_RenderWindowToLogical(ctx->renderer->getRenderer(), mouseX, mouseY, &logicalX, &logicalY);
	mouseX = static_cast<int>(logicalX);
	mouseY = static_cast<int>(logicalY);

	const int windowWidth = ctx->window->getWidth();
	const int windowHeight = ctx->window->getHeight();

	const int rowHeight = windowHeight / MENU_OPTION_COUNT;

	const int menuLeft = sprites[0]->getTransform()->pos.x;
	const int menuRight = menuLeft + sprites[0]->getTransform()->scale.x;

	if (mouseX >= menuLeft && mouseX < menuRight && mouseY >= 0 && mouseY < windowHeight) {
		const int hoveredSelection = mouseY / rowHeight;
		if (hoveredSelection >= 0 && hoveredSelection < MENU_OPTION_COUNT) {
			selection = hoveredSelection;
			if (ctx->input->isMouseButtonPressed(SDL_BUTTON_LEFT)) {
				activateSelection();
				return;
			}
		}
	}

	if (ctx->input->isKeyPressed(SDLK_RETURN) || ctx->input->isKeyPressed(SDLK_KP_ENTER)) {
		activateSelection();
	}
}

void MenuScene::update(float dt) {
	sprites[4]->getTransform()->pos.y = selection * ctx->window->getHeight() / MENU_OPTION_COUNT;
}

void MenuScene::render() {
	for (Sprite* sprite : sprites) {
		ctx->renderer->renderSprite(sprite);
	}
}

void MenuScene::activateSelection() {
	switch (selection) {
	case 0:
		ctx->sceneManager->changeScene<ParallaxScene>();
		break;
	case 1:
		ctx->sceneManager->changeScene<AnimationScene>();
		break;
	case 2:
		ctx->sceneManager->changeScene<CollisionScene>();
		break;
	case 3:
		ctx->input->requestQuit();
	default:
		break;
	}
}