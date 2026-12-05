/* ASS TX UI - Companion Control Panel (bootstrap, SDL3 callbacks) */
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <string.h>
#include "ass_sdk.h"
#include "version.h"

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
    bool without_gpu = false;
    bool self_test = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--version") == 0) {
            printf("ass-tx-ui %s (sdk api %d)\n", ASS_VERSION_STRING, ASS_SDK_API_VERSION);
            return SDL_APP_SUCCESS;
        }
        if (strcmp(argv[i], "--without-gpu") == 0) {
            without_gpu = true;
        }
        if (strcmp(argv[i], "--self-test") == 0) {
            self_test = true;
        }
    }

    if (without_gpu || self_test) {
        if (self_test) {
            int sdl_ver = SDL_GetVersion();
            printf("ass-tx-ui self-test OK (%s, SDL %d.%d.%d)\n",
                   ASS_VERSION_STRING,
                   SDL_VERSIONNUM_MAJOR(sdl_ver),
                   SDL_VERSIONNUM_MINOR(sdl_ver),
                   SDL_VERSIONNUM_MICRO(sdl_ver));
        }
        *appstate = NULL;
        return SDL_APP_SUCCESS;
    }

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return SDL_APP_FAILURE;
    }
    SDL_Window* window = SDL_CreateWindow("ASS TX UI", 640, 480, 0);
    if (!window) {
        return SDL_APP_FAILURE;
    }
    *appstate = window;
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
    (void)appstate;
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate)
{
    (void)appstate;
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
    (void)result;
    if (appstate) {
        SDL_DestroyWindow((SDL_Window*)appstate);
    }
}
