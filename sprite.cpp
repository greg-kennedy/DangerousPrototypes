/* Headers */
#include "sprite.h"
#include <SDL3_image/SDL_image.h>

/* Class Implementations */
Sprite::Sprite(SDL_Renderer *renderer, const std::string path)
{
    //Load surface
    SDL_Surface* loadedSurface = IMG_Load(path.c_str());
    if (loadedSurface == nullptr)
    {
        SDL_Log("Unable to load image %s! SDL_image error: %s\n", path.c_str(), SDL_GetError());
        mTexture = nullptr;
    }
    else
    {
        mTexture = SDL_CreateTextureFromSurface(renderer, loadedSurface);
        //Create texture from surface
        if (mTexture == nullptr)
        {
            SDL_Log("Unable to create texture from loaded pixels! SDL error: %s\n", SDL_GetError());
        }

        //Clean up loaded surface
        SDL_DestroySurface(loadedSurface);
    }
}

Sprite::~Sprite()
{
    //Clean up texture
    if (mTexture != nullptr)
        SDL_DestroyTexture(mTexture);
}

void Sprite::render(SDL_Renderer* renderer, int frame, float x, float y, bool flip) const
{
    //Set texture position
    const float tileSize = static_cast<float>(mTexture->w);
    SDL_FRect srcRect{ 0, frame * tileSize, tileSize, tileSize };
    SDL_FRect dstRect{ x - tileSize / 2, y - tileSize / 2, tileSize, tileSize };

    //Render texture
    SDL_RenderTextureRotated(renderer, mTexture, &srcRect, &dstRect, 0, nullptr, flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

const bool Sprite::isValid() { return mTexture != nullptr; }
