#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>
#include <string>

#include "sprite.h"
#include "monster.h"
#include "projectile.h"

/* Constants */
//Screen dimension constants
constexpr int kScreenWidth{ 512 };
constexpr int kScreenHeight{ 512 };

/* Global Variables */
//The window we'll be rendering to
SDL_Window* gWindow{ nullptr };
//The surface contained by the window
SDL_Renderer* gRenderer{ nullptr };

std::vector<Sprite *> sprites;

// map
char map[128][256];

// player
bool playerFlip = false;
float playerX = 128;
float playerY = 64;
//
float playerDX = 0;
float playerDY = 0;
//
bool keys[5];

// monsters
std::vector<Monster*> monsters;
// bullets
std::vector<Projectile*> projectiles;


//
static SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv) {
    //Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) == false)
    {
        SDL_Log("SDL could not initialize! SDL error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    //Create window
    if (SDL_CreateWindowAndRenderer("Dangerous Prototypes", kScreenWidth, kScreenHeight, 0, &gWindow, &gRenderer) == false)
    {
        SDL_Log("Window could not be created! SDL error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetDefaultTextureScaleMode(gRenderer, SDL_SCALEMODE_NEAREST);
    SDL_SetRenderVSync(gRenderer, 1);
    SDL_SetRenderScale(gRenderer, 4, 4);

    //Load sprites image
    sprites.push_back(new Sprite(gRenderer, "player.png"));
    sprites.push_back(new Sprite(gRenderer, "blocks.png"));
    sprites.push_back(new Sprite(gRenderer, "knight.png"));
    sprites.push_back(new Sprite(gRenderer, "ptery.png"));

    // flood map
    for (int y = 0; y < 128; y++)
        for (int x = 0; x < 256; x++)
            map[y][x] = rand() % 2 ? 0 : 1 + rand() % 6;

    return SDL_APP_CONTINUE;
}

//
static SDL_AppResult SDL_AppIterate(void* appstate) {
    // simulate world
    //  player actions
    if (keys[0]) {
        playerDX = -0.1;
//        if (playerX <= 0)
            playerFlip = true;
    }
    else if (keys[1]) {
        playerDX = +.1;
//        if (playerX >= 0)
            playerFlip = false;
    }
    else
        playerDX /= 2;

    playerX += playerDX;
    if (playerX < 4) playerX = 4;
    if (playerX > 252) playerX = 252;

    if (keys[2]) {
        playerDY = -0.25;
        keys[2] = false;
    }

    playerDY += .0125;
    playerY += playerDY;
    if (playerY > 124) {
        playerY = 124;
        playerDY = 0;
    }

    // monster actions
    for (Monster * monster : monsters) {
        monster->think();
    }

    static float frame = 0;

    //Fill the background white
    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 0xFF);
    SDL_RenderClear(gRenderer);

    //Render image on screen
    for (int j = 0; j < 9; j++) {
        int y = playerY - 4 + j;
        float y_pt = playerY - (int)playerY;
        for (int i = 0; i < 9; i++) {
            int x = playerX - 4 + i;
            if (map[y][x]) {
                float x_pt = playerX - (int)playerX;
                sprites.at(1)->render(gRenderer, map[y][x] - 1, (i - x_pt) * 16, (j - y_pt) * 16, false);
            }
        }
    }

    sprites.at(0)->render(gRenderer, frame, 56, 56, playerFlip);

    //frame = frame + 0.1;
    //while (frame >= 22) frame -= 22;

    //Update screen
    SDL_RenderPresent(gRenderer);

    return SDL_APP_CONTINUE;
}

//
static SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    //If event is quit type
    if (event->type == SDL_EVENT_QUIT)
    {
        //End the main loop
        return SDL_APP_SUCCESS;
    } else if (event->type == SDL_EVENT_KEY_DOWN && event->key.repeat == 0) {
        if (event->key.key == SDLK_LEFT)
            keys[0] = true;
        else if (event->key.key == SDLK_RIGHT)
            keys[1] = true;
        else if (event->key.key == SDLK_UP)
            keys[2] = true;
        else if (event->key.key == SDLK_DOWN)
            keys[3] = true;
    } else if (event->type == SDL_EVENT_KEY_UP && event->key.repeat == 0) {
        if (event->key.key == SDLK_LEFT)
            keys[0] = false;
        else if (event->key.key == SDLK_RIGHT)
            keys[1] = false;
        else if (event->key.key == SDLK_UP)
            keys[2] = false;
        else if (event->key.key == SDLK_DOWN)
            keys[3] = false;
    }

    return SDL_APP_CONTINUE;
}

//
static void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    for (Projectile* projectile : projectiles)
        delete projectile;
    for (Monster* monster : monsters)
        delete monster;
    for (Sprite* sprite : sprites)
        delete sprite;
    //Clean up surface
    SDL_DestroyRenderer(gRenderer);
    //Destroy window
    SDL_DestroyWindow(gWindow);
}
