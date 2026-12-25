#include "Sprite/Sprite.h"

Sprite::Sprite(const std::string& path, SDL_Renderer* renderer, const Transform2D& transform) {
	surface = nullptr;
	texture = nullptr;

	this->transform = transform;

	surface = SDL_LoadBMP(path.c_str());
	if (!surface) {
		SDL_Log("Failed to create texture: %s", SDL_GetError());
	}

	texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!texture) {
		SDL_Log("Failed to create texture: %s", SDL_GetError());
	}

	SDL_FreeSurface(surface);
	surface = nullptr;
}

Sprite::~Sprite() {
	SDL_DestroyTexture(texture);
}

SDL_Texture* Sprite::getTexture() const {
	return texture;
}

void Sprite::setTransform(Transform2D transform) {
	this->transform = transform;
}

Transform2D Sprite::getTransform() const {
	return transform;
}