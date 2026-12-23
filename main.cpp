#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <string>

#include "sprite.h"
#include "player.h"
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
//
MIX_Mixer* mixer{ nullptr };
MIX_Track* t_music;

std::vector<MIX_Audio*> musics;

std::vector<Sprite *> sprites;

// keypresses
bool keys[5]{};
// gamestate
int gamestate{ 0 };
// map
char map[128][256]{};

//
Player player;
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
    sprites.push_back(new Sprite(gRenderer, "proj.png"));
    sprites.push_back(new Sprite(gRenderer, "font_a.png"));
    sprites.push_back(new Sprite(gRenderer, "font_b.png"));
    sprites.push_back(new Sprite(gRenderer, "font_c.png"));
    sprites.push_back(new Sprite(gRenderer, "knight.png"));
    sprites.push_back(new Sprite(gRenderer, "ptery.png"));
    sprites.push_back(new Sprite(gRenderer, "chicken.png"));

    // audio
    MIX_Init();
    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    t_music = MIX_CreateTrack(mixer);

    // load music
    musics.push_back(MIX_LoadAudio(mixer, "title.flac", false));

    // play title music
    MIX_SetTrackAudio(t_music, musics.at(0));
    SDL_PropertiesID loop = SDL_CreateProperties();
    SDL_SetNumberProperty(loop, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
    MIX_PlayTrack(t_music, loop);

    // flood map
    for (int y = 80; y < 128; y++)
        for (int x = 0; x < 256; x++)
            map[y][x] = rand() % 2 ? 0 : (1 + rand() % 6);

    player.ammo = 1000;

    return SDL_APP_CONTINUE;
}

//
static SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    //If event is quit type
    if (event->type == SDL_EVENT_QUIT)
    {
        //End the main loop
        return SDL_APP_SUCCESS;
    }
    else if (event->type == SDL_EVENT_KEY_DOWN && event->key.repeat == 0) {
        if (event->key.key == SDLK_LEFT || event->key.key == SDLK_A)
            keys[0] = true;
        else if (event->key.key == SDLK_RIGHT || event->key.key == SDLK_D)
            keys[1] = true;
        else if (event->key.key == SDLK_UP || event->key.key == SDLK_W)
            keys[2] = true;
        else if (event->key.key == SDLK_DOWN || event->key.key == SDLK_S)
            keys[3] = true;
        else if (event->key.key == SDLK_SPACE)
            keys[4] = true;
        else if (event->key.key == SDLK_ESCAPE)
            return SDL_APP_SUCCESS;
    }
    else if (event->type == SDL_EVENT_KEY_UP && event->key.repeat == 0) {
        if (event->key.key == SDLK_LEFT || event->key.key == SDLK_A)
            keys[0] = false;
        else if (event->key.key == SDLK_RIGHT || event->key.key == SDLK_D)
            keys[1] = false;
        else if (event->key.key == SDLK_UP || event->key.key == SDLK_W)
            keys[2] = false;
        else if (event->key.key == SDLK_DOWN || event->key.key == SDLK_S)
            keys[3] = false;
        else if (event->key.key == SDLK_SPACE)
            keys[4] = false;
    }

    return SDL_APP_CONTINUE;
}

// simulate world
static void update() {
    // player
    //  vertical
    player.vy += 0.0125; // gravity
    float new_y = player.y + player.vy;
    bool grounded = false;
    if (player.vy < 0) {
        player.frame = 21;
        // jumping up and hitting head
        if (map[(int)new_y][(int)player.x] || map[(int)new_y][(int)(player.x + 0.99999994)])
            new_y = (int)new_y + 1;
    }
    else if (player.vy > 0) {
        // landing on a block
        if (map[(int)(new_y + 0.99999994)][(int)player.x] || map[(int)(new_y + 0.99999994)][(int)(player.x + 0.99999994)]) {
            new_y = (int)new_y;

            grounded = true;
            player.vy = 0;
            player.frame = 0;
        }
        else
            player.frame = 10;
    }
    player.y = new_y;

    if (grounded) {
        // can jump
        if (keys[2])
            player.vy = -0.25;
    }
  
    // horizontal
    if (keys[0]) {
        if (player.vx > -0.1)
            player.vx -= 0.025;
        player.flip = true;
    }
    else if (keys[1]) {
        if (player.vx < 0.1)
            player.vx += 0.025;
        player.flip = false;
    }
    else if (grounded) {
        player.vx /= 2;
    }

    float new_x = player.x + player.vx;
    if (player.vx < 0) {
        if (map[(int)player.y][(int)new_x] || map[(int)(player.y + 0.99999994)][(int)new_x]) {
            new_x = (int)new_x + 1;
            player.vx = 0;
        }
    }
    else if (player.vx > 0) {
        if (map[(int)player.y][(int)(new_x + 0.99999994)] || map[(int)(player.y + 0.99999994)][(int)(new_x + 0.99999994)]) {
            new_x = (int)new_x;
            player.vx = 0;
        }
    }
    player.x = new_x;

    if (keys[4]) {
        if (player.ammo) {
            // fire weapon
            if (player.cooldown)
                player.frame = 14;
            else {
                player.cooldown = 5;
                player.frame = 15;
                float dx = player.flip ? -1 : 1;
                projectiles.push_back(new Projectile(rand() % 20, player.x + .25 * dx, player.y, .25 * dx, 0));
            }
        }
        else {
            // no bullets!  punch time
            if (player.cooldown)
                player.frame = 6;
            else {
                player.cooldown = 7;
                player.frame = 15;
            }
        }
    }
    if (player.cooldown > 0)
        player.cooldown--;

    // monster actions
    for (Monster* monster : monsters) {
        monster->think();
    }

    // projectiles
    for (Projectile* projectile : projectiles) {
        projectile->update();
    }
}

static void render() {
    //Fill the background white
    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 0xFF);
    SDL_RenderClear(gRenderer);

    //Render image on screen
    // bg

    // proj
    for (Projectile *projectile : projectiles) {
        float y = projectile->y - player.y + 4;
        if (y >= 0 || y <= 8) {
            float x = projectile->x - player.x + 4;
            if (x >= 0 || x <= 8) {
                sprites.at(2)->render(gRenderer, projectile->type, x * 16, y * 16, false);
            }
        }
    }

    // mobs
    for (Monster* monster: monsters) {
        float y = monster->y - player.y + 64;
        if (y >= 0 || y <= 128) {
            float x = monster->x - player.x + 64;
            if (x >= 0 || x <= 128) {
                sprites.at(monster->type)->render(gRenderer, monster->frame, x, y, false);
            }
        }
    }

    // player
    sprites.at(0)->render(gRenderer, player.frame, 64, 64, player.flip);

    // fg
    for (int j = 0; j < 10; j++) {
        int y = player.y - 4 + j;
        float y_pt = player.y - (int)player.y;
        for (int i = 0; i < 10; i++) {
            int x = player.x - 4 + i;
            if (map[y][x]) {
                float x_pt = player.x - (int)player.x;
                sprites.at(1)->render(gRenderer, map[y][x] - 1, (i - x_pt) * 16, (j - y_pt) * 16, false);
            }
        }
    }

    // ui

}

static void drawtext(int font, const char* message, int x, int y)
{
    font += 3;
    int len = strlen(message);
    for (int i = 0; i < len; i++) {
//        if (message[i] != ' ')
            sprites.at(font)->render(gRenderer, message[i] - ' ', x + i * 8, y, false);
    }
}

// title
static void title() {
    static float x = 0;

    //Fill the background white
    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 0xFF);
    SDL_RenderClear(gRenderer);

    //Render image on screen
    for (int i = 0; i < 8; i++) {
        sprites.at(1)->render(gRenderer, 4, 8 + i * 16, 8, false);
        sprites.at(1)->render(gRenderer, 2, 8 + i * 16, 120, false);
    }

    const char* title = "DANGEROUS";
    for (int i = 0; i < strlen(title); i++) {
        sprites.at(4)->render(gRenderer, title[i] - ' ', 16 + i * 12, 32 + sin(i + x) * 4, false);
    }
    title = "PROTOTYPES";
    for (int i = 0; i < strlen(title); i++) {
        sprites.at(4)->render(gRenderer, title[i] - ' ', 9 + i * 12, 48, false);
    }

    drawtext(2,   "Greg Kennedy",  20, 72);
    drawtext(2,  "ToyBox Jam '26", 12, 80);
    drawtext(0, "   PRESS FIRE   ", 4, 96);

    if (keys[4]) {
        gamestate = 1;
        keys[4] = false;
    }

    // blah
    x += 0.1;
}

// help
static void help() {

    //Fill the background white
    SDL_SetRenderDrawColor(gRenderer, 0, 0, 0, 0xFF);
    SDL_RenderClear(gRenderer);

    const char* helptext[] = {
        "This is where th",
        "how to play text",
        "would go!  But I",
        "haven't written",
        "it yet........"
    };

    drawtext(1, "INSTRUCTIONS", 20, 32);
    for (int i = 0; i < 5; i ++)
        drawtext(2, helptext[i], 4, 48 + i * 8);
    drawtext(0, "   PRESS FIRE   ", 4, 96);

    if (keys[4]) {
        gamestate = 2;
        keys[4] = false;
    }
}

//
static SDL_AppResult SDL_AppIterate(void* appstate) {
    if (gamestate < 0) {
        SDL_Log("Error in gamestate (%d), exiting.", gamestate);
        return SDL_APP_FAILURE;
    } else if (gamestate == 0) {
        title();
    } else if (gamestate == 1) {
        help();
    } else {
        update();
        render();
    }        

    //Update screen
    SDL_RenderPresent(gRenderer);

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
