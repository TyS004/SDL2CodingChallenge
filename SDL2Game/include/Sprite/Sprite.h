#pragma once

#include <SDL.h>
#include <string>
#include <cmath>

class Vector2D {
	public:
		float x = 0.0f;
		float y = 0.0f;
	
		Vector2D() = default;
	
		Vector2D(float x, float y)
			: x(x), y(y) {
		}
	
		Vector2D operator+(const Vector2D& other) const {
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
			float length = sqrt(x * x + y * y);
	
			if (length == 0.0f) {
				return;
			}
	
			x /= length;
			y /= length;
		}
};

class Transform2D {
	public:
		Vector2D pos{ 0.0f, 0.0f };
		Vector2D scale{ 500.0f, 500.0f };
		float rotation = 0.0f;
	
		Transform2D() = default;
	
		Transform2D(Vector2D pos, Vector2D scale, float rotation)
			: pos(pos), scale(scale), rotation(rotation) {
		}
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