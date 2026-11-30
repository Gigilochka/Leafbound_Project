#include "Star.h"

Star::Star(int x, int y)
{
    rect = { x, y, 40, 40 };

    collected = false;
    currentFrame = 0;
    lastFrameTime = SDL_GetTicks();
}
void Star::Update()
{
    if (collected)
        return;

    if (SDL_GetTicks() - lastFrameTime >= 120)
    {
        currentFrame = (currentFrame + 1) % 6;
        lastFrameTime = SDL_GetTicks();
    }
}
void Star::Render(SDL_Renderer* renderer,
    SDL_Texture* texture,
    const SDL_Rect& camera)
{
    if (collected || texture == nullptr)
        return;

    int width;
    int height;

    SDL_QueryTexture(texture, nullptr,
        nullptr, &width, &height);

    int frameWidth = width / 6;

    SDL_Rect srcRect = {
        currentFrame * frameWidth,
        0,
        frameWidth,
        height
    };

    SDL_Rect screenRect = rect;

    screenRect.x -= camera.x;
    screenRect.y -= camera.y;

    SDL_RenderCopy(renderer, texture,
        &srcRect, &screenRect);
}
bool Star::Collect(const SDL_Rect& playerRect)
{
    if (!collected &&
        SDL_HasIntersection(&rect, &playerRect))
    {
        collected = true;
        return true;
    }

    return false;
}

bool Star::IsCollected() const
{
    return collected;
}