#include "Renderer/Renderer.h"
#include <iostream>

Renderer::Renderer(Window* window) {
	renderer = SDL_CreateRenderer(window->getWindow(), -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	if (!renderer) {
		SDL_Log("Failed to Create Renderer! : %s", SDL_GetError());
	}

	SDL_RenderSetLogicalSize(renderer, window->getWidth(), window->getHeight());
}

Renderer::~Renderer() {
	SDL_DestroyRenderer(renderer);
}

void Renderer::clear() const {
	SDL_SetRenderDrawColor(renderer, 0x44, 0x44, 0x44, 0x44);
	SDL_RenderClear(renderer);
}

void Renderer::present() const {
	SDL_RenderPresent(renderer);
}

SDL_Renderer* Renderer::getRenderer() const {
	return renderer;
}

void Renderer::renderSprite(Sprite* sprite) const {
	Transform2D* transform = sprite->getTransform();
	SDL_FRect posRect = {
		transform->pos.x,     // x
		transform->pos.y,     // y
		transform->scale.x,   // width
		transform->scale.y    // height
	};

	SDL_FPoint center = { posRect.w / 2, posRect.h / 2 };
	SDL_RendererFlip flip = SDL_FLIP_NONE;

	if (sprite->getTexture()) {
		SDL_RenderCopyExF(renderer, sprite->getTexture(), nullptr, &posRect, sprite->getTransform()->rotation, &center, flip);
	} 
	else {
		SDL_SetRenderDrawColor(renderer, 0x0, 0x0, 0x0, 0x0);
		SDL_RenderFillRectF(renderer, &posRect);
	}
}

void Renderer::renderTile(Vector2D pos, int tileSize) const {
	SDL_Rect tileRect = {
		(int)pos.x,     // x
		(int)pos.y,     // y
		tileSize,   // width
		tileSize   // height
	};

	SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
	SDL_RenderFillRect(renderer, &tileRect);
}