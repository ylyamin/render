/*
 * File: sdl_backend.h
 * Author: ylyamin
 */
#ifndef SDL_BACKEND_H_
#define SDL_BACKEND_H_
#include <SDL3/SDL.h>

void DrawTriangle(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3, SDL_FColor color);
void FillTriangle(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3, SDL_FColor color);


#endif  //SDL_BACKEND_H_