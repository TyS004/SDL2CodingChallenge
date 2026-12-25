#include "Renderer/Renderer.h"
#include <iostream>

Renderer::Renderer(Window* window) {
	renderer = SDL_CreateRenderer(window->getWindow(), -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	if (!renderer) {
		SDL_Log("Failed to Create Renderer! : %s", SDL_GetError());
	}

	SDL_SetRenderDrawColor(renderer, 0x44, 0x44, 0x44, 0x44);
}

Renderer::~Renderer() {
	SDL_DestroyRenderer(renderer);
}

void Renderer::clear() const {
	SDL_RenderClear(renderer);
}

void Renderer::present() const {
	SDL_RenderPresent(renderer);
}

SDL_Renderer* Renderer::getRenderer() const {
	return renderer;
}

void Renderer::renderSprite(Sprite* sprite) const {
	Transform2D transform = sprite->getTransform();
	SDL_FRect posRect = {
		transform.pos.x,     // x
		transform.pos.y,     // y
		transform.scale.x,   // width
		transform.scale.y    // height
	};

	SDL_RenderCopyF(renderer, sprite->getTexture(), nullptr, &posRect); 
}