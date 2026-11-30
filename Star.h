#pragma once
#include <SDL.h>

class Star
{
private:
    SDL_Rect rect;
    bool collected;

    int currentFrame;
    Uint32 lastFrameTime;

public:
    Star(int x, int y);

    void Update();
    void Render(SDL_Renderer* renderer,
        SDL_Texture* texture,
        const SDL_Rect& camera);

    bool Collect(const SDL_Rect& playerRect);
    bool IsCollected() const;
};