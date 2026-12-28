#pragma once

#include <SDL.h>
#include <string>

struct Vector2D {
	float x = 0, y = 0;

	Vector2D operator+(Vector2D other) const {
		return {
			x + other.x,
			y + other.y
		};
	}

	Vector2D operator*(float scalar) const {
		return {
			x * scalar,
			y * scalar
		};
	}

	void normalize() {
		float length = sqrt(pow(x, 2) + pow(y, 2));
		if (length == 0.0f) {
			return;
		}

		x /= length;
		y /= length;
	}

};

struct Transform2D {
	Vector2D pos      { 0.0f, 0.0f};
	Vector2D scale    { 500.0f, 500.0f};
	float rotation = 0.0f;
};

class Sprite {
public:
	Sprite();
	Sprite(const std::string& path, SDL_Renderer* renderer, const Transform2D& transform = Transform2D{});

	~Sprite();

	SDL_Texture* getTexture() const;

	Transform2D* getTransform() const;
	
private:
	SDL_Surface* surface;
	SDL_Texture* texture;

	Transform2D* transform;
};