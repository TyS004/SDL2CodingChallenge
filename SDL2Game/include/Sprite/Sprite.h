#pragma once

#include <SDL.h>
#include <string>

struct Vector2D {
	float x = 0, y = 0;
};

struct Transform2D {
	Vector2D pos      { 0.0f, 0.0f};
	Vector2D scale    { 500.0f, 500.0f};
	float rotation = 0.0f;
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