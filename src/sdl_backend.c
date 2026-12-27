/*
 * File: sdl_backend.c
 * Author: ylyamin
 * SDL3 window and main loop (SDL callbacks instead of main()), triangle drawing.
 */
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <sdl_backend.h>
#include <render.h>

#define WIDTH   2000
#define HEIGHT  1000

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

/* Once at startup */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)appstate; (void)argc; (void)argv;

    if (!SDL_CreateWindowAndRenderer("render", WIDTH, HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(renderer, 1);    /* one frame per display refresh, not 100% load */

    if (!render_init(WIDTH, HEIGHT))
        return SDL_APP_FAILURE;
    return SDL_APP_CONTINUE;
}

/* On every event: any key or closing the window quits */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    (void)appstate;

    if (event->type == SDL_EVENT_KEY_DOWN || event->type == SDL_EVENT_QUIT)
        return SDL_APP_SUCCESS;
    return SDL_APP_CONTINUE;
}

/* Once per frame */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    (void)appstate;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    render_update(renderer, WIDTH, HEIGHT, SDL_NS_TO_MS(SDL_GetTicksNS()));

    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

/* Once at shutdown (SDL destroys the window and renderer) */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)appstate; (void)result;
    render_quit();
}

void draw_triangle(SDL_Renderer *renderer, float x1, float y1, float x2, float y2, float x3, float y3, SDL_FColor color)
{
    SDL_SetRenderDrawColorFloat(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderLine(renderer, x1, y1, x2, y2);
    SDL_RenderLine(renderer, x2, y2, x3, y3);
    SDL_RenderLine(renderer, x3, y3, x1, y1);
}

void fill_triangle(SDL_Renderer *renderer, float x1, float y1, float x2, float y2, float x3, float y3, SDL_FColor color)
{
    SDL_Vertex vertices[] = {
        { .position = { x1, y1 }, .color = color },
        { .position = { x2, y2 }, .color = color },
        { .position = { x3, y3 }, .color = color },
    };
    SDL_RenderGeometry(renderer, NULL, vertices, 3, NULL, 0);
}
