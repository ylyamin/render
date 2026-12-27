/*
 * File: render.h
 * Author: ylyamin
 * Platform independent renderer: the platform loads the model file, gives a
 * pixel buffer and shows it. No SDL, no libc beyond malloc/free/memcpy/memset.
 */
#ifndef RENDER_H_
#define RENDER_H_
#include <stddef.h>
#include <stdint.h>
#include <raster.h>

/* obj_text: Wavefront OBJ file contents (need not stay valid afterwards).
 * width/height: size of the frames. 1: ok, 0: error */
int  render_init(const char *obj_text, size_t obj_length, int width, int height);

/* Draw one frame into fb (same size as in render_init); time_ms drives the rotation */
void render_frame(const framebuffer_t *fb, uint32_t time_ms);

int  render_triangles(void);    /* triangles of the loaded model */
void render_quit(void);

#endif  //RENDER_H_
