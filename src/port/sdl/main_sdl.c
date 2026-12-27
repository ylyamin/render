/*
 * File: main_sdl.c
 * Author: ylyamin
 * SDL3 port (Windows): window, main loop (SDL callbacks instead of main()),
 * loads the model file, shows the renderer's pixel buffer as a texture.
 */
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <render.h>

#define WIDTH       2000
#define HEIGHT      1000
#define MODEL_FILE  "models/f22.obj"    /* default, or the first argument */

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;
static uint32_t *pixels = NULL;

/* Once at startup */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)appstate;
    const char *model = (argc > 1) ? argv[1] : MODEL_FILE;

    if (!SDL_CreateWindowAndRenderer("render", WIDTH, HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(renderer, 1);    /* one frame per display refresh, not 100% load */

    /* the renderer's frames: 0xAARRGGBB = SDL ARGB8888 */
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    pixels = SDL_malloc(sizeof(*pixels) * WIDTH * HEIGHT);
    if (!texture || !pixels) {
        SDL_Log("Couldn't create the frame buffer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    size_t length;
    char *obj = SDL_LoadFile(model, &length);
    if (!obj) {
        SDL_Log("Couldn't load %s: %s", model, SDL_GetError());
        return SDL_APP_FAILURE;
    }
    int ok = render_init(obj, length, WIDTH, HEIGHT);
    SDL_free(obj);
    if (!ok) {
        SDL_Log("No triangles in %s", model);
        return SDL_APP_FAILURE;
    }
    SDL_Log("Render init complete: %s, %d triangles", model, render_triangles());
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

/* Once per frame: render on the CPU, copy to the texture, show it */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    (void)appstate;

    framebuffer_t fb = { pixels, WIDTH, HEIGHT, WIDTH };
    render_frame(&fb, (uint32_t)SDL_GetTicks());

    SDL_UpdateTexture(texture, NULL, pixels, WIDTH * (int)sizeof(*pixels));
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

/* Once at shutdown (SDL destroys the window, renderer and texture) */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)appstate; (void)result;
    render_quit();
    SDL_free(pixels);
}
