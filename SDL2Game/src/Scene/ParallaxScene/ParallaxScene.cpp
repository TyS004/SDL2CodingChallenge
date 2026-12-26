#include "Scene/ParallaxScene/ParallaxScene.h"
#include "Scene/MenuScene/MenuScene.h"
#include "Scene/SceneManager.h"

#include <iostream>

ParallaxScene::ParallaxScene(SceneContext* ctx) : Scene(ctx) {
	scrollVelocity = 0;
	parallaxFactor = 0.5;

	Renderer* renderer = ctx->renderer;

	sprites[ParallaxFG1] = new Sprite("assets/parallax/parallax_bg2.bmp", renderer->getRenderer());
	sprites[ParallaxFG2] = new Sprite("assets/parallax/parallax_bg2.bmp", renderer->getRenderer());

	sprites[ParallaxBG1] = new Sprite("assets/parallax/parallax_bg1.bmp", renderer->getRenderer());
	sprites[ParallaxBG2] = new Sprite("assets/parallax/parallax_bg1.bmp", renderer->getRenderer());

	Transform2D fgTransform = sprites[ParallaxFG1]->getTransform();
	fgTransform.scale.x = ctx->window->getWidth();
	fgTransform.scale.y = ctx->window->getHeight() / 3;
	fgTransform.pos.y = 2 * (ctx->window->getHeight() / 3);
	sprites[ParallaxFG1]->setTransform(fgTransform);
	fgTransform.pos.x += ctx->window->getWidth();
	sprites[ParallaxFG2]->setTransform(fgTransform);

	Transform2D bgTransform = sprites[ParallaxBG1]->getTransform();
	bgTransform.scale.x = ctx->window->getWidth();
	bgTransform.scale.y = ctx->window->getHeight() / 2;
	bgTransform.pos.y = (ctx->window->getHeight() / 2) - fgTransform.scale.y / 3.5;
	sprites[ParallaxBG1]->setTransform(bgTransform);
	bgTransform.pos.x += ctx->window->getWidth();
	sprites[ParallaxBG2]->setTransform(bgTransform);

	std::cout << sprites[ParallaxFG1]->getTransform().pos.x << ", " << sprites[ParallaxFG2]->getTransform().pos.x << std::endl;
}

ParallaxScene::~ParallaxScene() {
	for (Sprite* sprite : sprites){
		delete sprite;
	}
}

void ParallaxScene::handleInput() {
	Input* input = ctx->input;
	if (input->isKeyDown(SDLK_RIGHT)) {
		scrollVelocity = 1000;
	}
	else if (input->isKeyDown(SDLK_LEFT)) {
		scrollVelocity = -1000;
	}
	else if (input->isKeyReleased(SDLK_RIGHT)) {
		scrollVelocity = 0;
	}
	else if (input->isKeyReleased(SDLK_LEFT)) {
		scrollVelocity = 0;
	}

	if (input->isKeyPressed(SDLK_BACKSPACE)) {
		ctx->sceneManager->changeScene<MenuScene>();
	}
}

void ParallaxScene::update(float dt) {
	Transform2D fg1 = sprites[ParallaxFG1]->getTransform();
	Transform2D fg2 = sprites[ParallaxFG2]->getTransform();
	Transform2D bg1 = sprites[ParallaxBG1]->getTransform();
	Transform2D bg2 = sprites[ParallaxBG2]->getTransform();

	//Wrap Around Logic
	wrapSprites(fg1, fg2);
	wrapSprites(bg1, bg2);
	
	fg1.pos.x += scrollVelocity * dt;
	fg2.pos.x += scrollVelocity * dt;
	bg1.pos.x += scrollVelocity * parallaxFactor * dt;
	bg2.pos.x += scrollVelocity * parallaxFactor * dt;

	sprites[ParallaxFG1]->setTransform(fg1);
	sprites[ParallaxFG2]->setTransform(fg2);
	sprites[ParallaxBG1]->setTransform(bg1);
	sprites[ParallaxBG2]->setTransform(bg2);
}

void ParallaxScene::render() {
	ctx->renderer->clear();

	//Render BG then FG for overlap
	ctx->renderer->renderSprite(sprites[ParallaxBG1]);
	ctx->renderer->renderSprite(sprites[ParallaxBG2]);

	ctx->renderer->renderSprite(sprites[ParallaxFG1]);
	ctx->renderer->renderSprite(sprites[ParallaxFG2]);

	ctx->renderer->present();
}

void ParallaxScene::wrapSprites(Transform2D& t1, Transform2D& t2) {
	if (std::abs(t1.pos.x) > ctx->window->getWidth()) {
		if (t1.pos.x > 0) {
			t1.pos.x = t2.pos.x - t2.scale.x;
		}
		else {
			t1.pos.x = t2.pos.x + t2.scale.x;
		}
	}
	if (std::abs(t2.pos.x) > ctx->window->getWidth()) {
		if (t2.pos.x > 0) {
			t2.pos.x = t1.pos.x - t1.scale.x;
		}
		else {
			t2.pos.x = t1.pos.x + t1.scale.x;
		}
	}
}