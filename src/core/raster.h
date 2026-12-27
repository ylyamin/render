/*
 * File: raster.h
 * Author: ylyamin
 * Software rasterizer: draws into a 32-bit pixel buffer on the CPU.
 */
#ifndef RASTER_H_
#define RASTER_H_
#include <stdint.h>

/* Pixel buffer, 0xAARRGGBB per pixel; pitch in pixels (>= width) */
typedef struct
{
    uint32_t *pixels;
    int width, height, pitch;
} framebuffer_t;

#define RASTER_ARGB(a, r, g, b) \
    (((uint32_t)(a) << 24) | ((uint32_t)(r) << 16) | ((uint32_t)(g) << 8) | (uint32_t)(b))

void raster_clear(const framebuffer_t *fb, uint32_t color);
void raster_fill_triangle(const framebuffer_t *fb, float x0, float y0, float x1, float y1,
                          float x2, float y2, uint32_t color);

#endif  //RASTER_H_
