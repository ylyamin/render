/*
 * File: sdl_backend.h
 * Author: ylyamin
 */
#ifndef SDL_BACKEND_H_
#define SDL_BACKEND_H_
#include <SDL3/SDL.h>

void draw_triangle(SDL_Renderer *renderer, float x1, float y1, float x2, float y2, float x3, float y3, SDL_FColor color);
void fill_triangle(SDL_Renderer *renderer, float x1, float y1, float x2, float y2, float x3, float y3, SDL_FColor color);

#endif  //SDL_BACKEND_H_
