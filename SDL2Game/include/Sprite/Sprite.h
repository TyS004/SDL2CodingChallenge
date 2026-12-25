#pragma once

#include <SDL.h>
#include <string>

struct Vector2D {
	int x = 0, y = 0;
};

struct Transform2D {
	Vector2D pos   {0 ,0};
	Vector2D scale {500, 500};
};

class Sprite {
public:
	Sprite(const std::string& path, SDL_Renderer* renderer, const Transform2D& transform = Transform2D{});

	~Sprite();

	SDL_Texture* getTexture() const;

	Transform2D getTransform() const;
	void setTransform(Transform2D);
	
private:
	SDL_Surface* surface;
	SDL_Texture* texture;

	Transform2D transform;
};