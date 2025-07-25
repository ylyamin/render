/*
 * File: render.h
 * Author: ylyamin
 */
#ifndef RENDER_H_
#define RENDER_H_

void render_init(int screen_width,int screen_height);
void render_update(SDL_Renderer *renderer, int screen_width, int screen_height, int elapsed_time_ms);

#endif  //RENDER_H_