/*
 * File: render.h
 * Author: ylyamin
 */
#ifndef RENDER_H_
#define RENDER_H_
#include <SDL3/SDL.h>

int  render_init(int screen_width, int screen_height);     /* 1: ok, 0: error */
void render_update(SDL_Renderer *renderer, int screen_width, int screen_height, Uint64 elapsed_time_ms);
void render_quit(void);

#endif  //RENDER_H_
