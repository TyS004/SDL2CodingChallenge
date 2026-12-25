#include "Input/Input.h"

Input::Input() {
    
}

Input::~Input() {

}

void Input::poll() {
    keysPressed.clear();
    keysReleased.clear();

    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_KEYDOWN && e.key.repeat == 0) {
            keysDown[e.key.keysym.sym] = true;
            keysPressed[e.key.keysym.sym] = true;
        }
        if (e.type == SDL_KEYUP) {
            keysDown[e.key.keysym.sym] = false;
            keysReleased[e.key.keysym.sym] = true;
        }
        if (e.type == SDL_QUIT || isKeyPressed(SDLK_ESCAPE)) {
            quitRequested = true;
        }
    }
}

bool Input::isKeyDown(SDL_Keycode key) const {
    auto it = keysDown.find(key);
    return it != keysDown.end() && it->second;
}

bool Input::isKeyPressed(SDL_Keycode key) const {
    auto it = keysPressed.find(key);
    return it != keysPressed.end() && it->second;
}

bool Input::isKeyReleased(SDL_Keycode key) const {
    auto it = keysReleased.find(key);
    return it != keysReleased.end() && it->second;
}

bool Input::isQuitRequested() {
    return quitRequested;
}

void Input::requestQuit() {
    quitRequested = true;
}