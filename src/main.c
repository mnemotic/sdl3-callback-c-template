#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <game/types.h>

static i32 const k_screen_width = 640;
static i32 const k_screen_height = 480;


typedef struct AppState
{
    SDL_Window* wnd;
    SDL_Surface* splash_image;
    SDL_Surface* wnd_surface;
} AppState;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv)
{
    SDL_Log("Initializing app...");
    *appstate = calloc(1, sizeof(AppState));
    if (*appstate == NULL) {
        SDL_Log("Failed to allocate memory for app state.");
        return SDL_APP_FAILURE;
    }
    AppState* state = *appstate;

    if (SDL_Init(SDL_INIT_VIDEO) == false) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // Create hidden window to avoid a flash in case of a crash.
    SDL_Window* wnd =
        SDL_CreateWindow("Hello, SDL!", k_screen_width, k_screen_height, SDL_WINDOW_HIDDEN);
    if (wnd == NULL) {
        SDL_Log("Failed to create an SDL window: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    state->wnd = wnd;
    state->wnd_surface = SDL_GetWindowSurface(wnd);

    char const* filename = "hello-sdl3.bmp";
    SDL_Surface* splash_image = SDL_LoadBMP(filename);
    if (splash_image == NULL) {
        SDL_Log("Failed to load splash image (%s): %s", filename, SDL_GetError());
        return SDL_APP_FAILURE;
    }
    state->splash_image = splash_image;

    SDL_ShowWindow(wnd);
    SDL_Log("App initialized. Hello, SDL!");

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate)
{
    AppState const* state = appstate;

    SDL_FillSurfaceRect(
        state->wnd_surface, NULL, SDL_MapSurfaceRGB(state->wnd_surface, 0xFF, 0xFF, 0xFF)
    );
    SDL_BlitSurface(state->splash_image, NULL, state->wnd_surface, NULL);
    SDL_UpdateWindowSurface(state->wnd);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
    SDL_AppResult retval = SDL_APP_CONTINUE;

    if (event->type == SDL_EVENT_QUIT) {
        retval = SDL_APP_SUCCESS;
    }
    else if (event->type == SDL_EVENT_KEY_UP) {
        if (event->key.key == SDLK_ESCAPE) {
            retval = SDL_APP_SUCCESS;
        }
    }

    return retval;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
    AppState* state = appstate;

    if (state->splash_image != NULL) {
        SDL_DestroySurface(state->splash_image);
        state->splash_image = NULL;
    }
    if (state->wnd != NULL) {
        SDL_DestroyWindow(state->wnd);
        state->wnd = NULL;
        state->wnd_surface = NULL;
    }
    free(state);
    state = NULL;
}
