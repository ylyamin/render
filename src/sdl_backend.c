/*
  Copyright (C) 1997-2025 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely.
*/
#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "render.h"

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

#define WIDTH   2000
#define HEIGHT  1000

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    /* Create the window */
    if (!SDL_CreateWindowAndRenderer("Hello World", WIDTH, HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    render_init(WIDTH, HEIGHT);
    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_KEY_DOWN ||
        event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;
}


/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);    /* black, full alpha */
    SDL_RenderClear(renderer);  /* clear the window to the draw color. */
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);  /* white, full alpha */

    render_update(renderer, WIDTH, HEIGHT, SDL_NS_TO_MS(SDL_GetTicksNS()));

    SDL_RenderPresent(renderer);    /* put the newly-cleared rendering on the screen. */

    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
}

void DrawTriangle(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3)
{
    SDL_RenderLine(renderer, x1, y1, x2, y2);
    SDL_RenderLine(renderer, x2, y2, x3, y3);
    SDL_RenderLine(renderer, x3, y3, x1, y1);
}

void FillTriangle(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3, float color)
{
    SDL_Vertex vertices[] = {
                            {.position = {.x = x1, .y = y1}, .color = {.r = color, .g = color, .b = color, .a = 1.0f}},
                            {.position = {.x = x2, .y = y2}, .color = {.r = color, .g = color, .b = color, .a = 1.0f}},
                            {.position = {.x = x3, .y = y3}, .color = {.r = color, .g = color, .b = color, .a = 1.0f}}
                            };

    SDL_RenderGeometry(renderer, NULL, vertices, 3, NULL, 0);
}

