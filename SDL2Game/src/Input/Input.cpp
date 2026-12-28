#include "Input/Input.h"

Input::Input() {
    
}

Input::~Input() {

}

void Input::poll() {
    keysPressed.clear();
    keysReleased.clear();
    
    fullscreenRequested = false;

    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_KEYDOWN && e.key.repeat == 0) {
            keysDown[e.key.keysym.sym] = true;
            keysPressed[e.key.keysym.sym] = true;
            SDL_Log("Key Pressed");
        }
        if (e.type == SDL_KEYUP) {
            keysDown[e.key.keysym.sym] = false;
            keysReleased[e.key.keysym.sym] = true;
        }

        if (e.type == SDL_QUIT || isKeyPressed(SDLK_ESCAPE)) {
            quitRequested = true;
        }
        
        if (e.type == SDL_WINDOWEVENT) {
            if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
                hasFocus = false;
                keysDown.clear();
                SDL_Log("Keys Cleared");
            }
            else if (e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {
                hasFocus = true;
                keysDown.clear();
                SDL_Log("Keys Cleared");
            }
        }

        if (isKeyPressed(SDLK_f)) {
            fullscreenRequested = true;
        }

        if (e.type == SDL_MOUSEMOTION) {
            mouseX = e.motion.x;
            mouseY = e.motion.y;
        }

        if (e.type == SDL_MOUSEBUTTONDOWN) {
            mouseX = e.button.x;
            mouseY = e.button.y;

            if (e.button.clicks > 0) {
                mouseButtonsPressed[e.button.button] = true;
         
            }
        }

        if (e.type == SDL_MOUSEBUTTONUP) {
            mouseX = e.button.x;
            mouseY = e.button.y;

            if (e.button.clicks > 0) {
                mouseButtonsPressed[e.button.button] = false;

            }
        }
    }
    SDL_GetMouseState(&mouseX, &mouseY);
}

bool Input::isKeyDown(SDL_Keycode key) const {
    const Uint8* state = SDL_GetKeyboardState(nullptr);
    SDL_Scancode scancode = SDL_GetScancodeFromKey(key);

    return state[scancode] != 0;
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

bool Input::isFullScreenRequested() {
    return fullscreenRequested;
}

void Input::requestQuit() {
    quitRequested = true;
}

bool Input::isMouseButtonPressed(Uint8 button) const {
    auto it = mouseButtonsPressed.find(button);
    return it != mouseButtonsPressed.end() && it->second;
}

void Input::getMousePosition(int& x, int& y) const {
    x = mouseX;
    y = mouseY;
}
