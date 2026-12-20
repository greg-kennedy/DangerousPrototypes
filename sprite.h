#pragma once
#include <string>
#include <SDL3/SDL_render.h>
#include <vector>

class Sprite
{
public:
    Sprite(SDL_Renderer* renderer, const std::string path);
    ~Sprite();

    //Draws texture
    void render(SDL_Renderer* renderer, int frame, float x, float y, bool flip) const;
    const bool isValid();

private:
    //Contains texture data
    SDL_Texture* mTexture;
};
