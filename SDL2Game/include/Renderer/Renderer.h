#pragma once
#include <SDL.h>

#include "Sprite/Sprite.h"
#include "Window/Window.h"

class Renderer {
public:
	Renderer(Window* window);
	~Renderer();

	void clear() const;
	void present() const;

	SDL_Renderer* getRenderer() const;

	void renderSprite(Sprite* sprite) const;
	void renderTile(Vector2D pos, int tileSize) const;
private:
	SDL_Renderer* renderer;
};