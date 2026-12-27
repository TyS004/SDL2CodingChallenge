#include "Sprite/Sprite.h"

Sprite::Sprite() {
	surface = nullptr;
	texture = nullptr;

	transform = new Transform2D{ {0, 0}, {100, 100} };
}

//HAVE THIS DONE IN RENDERER NOT HERE
Sprite::Sprite(const std::string& path, SDL_Renderer* renderer, const Transform2D& transform) {
	surface = nullptr;
	texture = nullptr;

	this->transform = new Transform2D{ transform };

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
	delete transform;
} 

SDL_Texture* Sprite::getTexture() const {
	return texture;
}

Transform2D* Sprite::getTransform() const {
	return transform;
}