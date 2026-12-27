#include "Scene/AnimationScene/AnimationScene.h"
#include "Scene/SceneManager.h"
#include "Scene/MenuScene/MenuScene.h"

AnimationScene::AnimationScene(SceneContext* ctx) : Scene(ctx) {
	currentAnimationFrame = 0;
	currentGameFrame = 0;
	animationSpeed = 15;

	rotationSpeed = 0.5f;
	rotationAngle = 0.0f;

	animationPaused = false;

	for (int i = 0; i < FRAME_COUNT; i++) {
		std::string path = "assets/animation/MONSTER-sheet";
		path += std::to_string(i + 1);
		path += ".bmp";
		sprites[i] = new Sprite(path, ctx->renderer->getRenderer());

		//Put in Middle of Screen
		Transform2D t = sprites[i]->getTransform();
		t.pos.x = (ctx->window->getWidth() / 2) - (t.scale.x / 2);
		t.pos.y = (ctx->window->getHeight() / 2) - (t.scale.y / 2);
		sprites[i]->setTransform(t);
	}
}

AnimationScene::~AnimationScene() {
	/*for (int i = 0; i < FRAME_COUNT; i++) {
		delete sprites[i];
	}*/
}

void AnimationScene::handleInput() {
	if (ctx->input->isKeyPressed(SDLK_BACKSPACE)) {
		ctx->sceneManager->changeScene<MenuScene>();
	}
	
	if(ctx->input->isKeyPressed(SDLK_s)) {
		animationPaused = !animationPaused;
	}
	
	if (ctx->input->isKeyDown(SDLK_a)) {
		rotationAngle += rotationSpeed;
	}
	if (ctx->input->isKeyDown(SDLK_d)) {
		rotationAngle -= rotationSpeed;
	}
}

void AnimationScene::update(float dt) {
	currentGameFrame++;
	currentGameFrame %= animationSpeed;
	if (currentGameFrame == 0 && !animationPaused) {
		currentAnimationFrame = ((currentAnimationFrame + 1) % (FRAME_COUNT - 1));
	}
}

void AnimationScene::render() {
	Transform2D t = sprites[currentAnimationFrame]->getTransform();
	t.rotation = rotationAngle;
	sprites[currentAnimationFrame]->setTransform(t);
	ctx->renderer->renderSprite(sprites[currentAnimationFrame]);
}