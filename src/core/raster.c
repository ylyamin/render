/*
 * File: raster.c
 * Author: ylyamin
 * Triangle fill with edge functions: a pixel is inside when it is on the
 * inner side of all three edges. Each edge function is linear in x and y,
 * so it is stepped by a constant per pixel and per row (no multiply in the
 * inner loop). Pixel centers at +0.5.
 */
#include <raster.h>

void raster_clear(const framebuffer_t *fb, uint32_t color)
{
    for (int y = 0; y < fb->height; y++) {
        uint32_t *row = fb->pixels + (long)y * fb->pitch;
        for (int x = 0; x < fb->width; x++)
            row[x] = color;
    }
}

static float min3(float a, float b, float c)
{
    float m = a < b ? a : b;
    return m < c ? m : c;
}

static float max3(float a, float b, float c)
{
    float m = a > b ? a : b;
    return m > c ? m : c;
}

/* > 0 when (px, py) is left of the edge a -> b (y down: clockwise inside) */
static float edge(float ax, float ay, float bx, float by, float px, float py)
{
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

void raster_fill_triangle(const framebuffer_t *fb, float x0, float y0, float x1, float y1,
                          float x2, float y2, uint32_t color)
{
    float area = edge(x0, y0, x1, y1, x2, y2);
    if (area == 0.0f)
        return;                                 /* degenerate */
    if (area < 0.0f) {                          /* make the winding positive */
        float tx = x1, ty = y1;
        x1 = x2; y1 = y2;
        x2 = tx; y2 = ty;
    }

    /* bounding box, clipped to the buffer */
    int min_x = (int)min3(x0, x1, x2), max_x = (int)max3(x0, x1, x2) + 1;
    int min_y = (int)min3(y0, y1, y2), max_y = (int)max3(y0, y1, y2) + 1;
    if (min_x < 0) min_x = 0;
    if (min_y < 0) min_y = 0;
    if (max_x > fb->width - 1) max_x = fb->width - 1;
    if (max_y > fb->height - 1) max_y = fb->height - 1;
    if (min_x > max_x || min_y > max_y)
        return;                                 /* off screen */

    /* edge values at the first pixel center, and their steps */
    float px = (float)min_x + 0.5f, py = (float)min_y + 0.5f;
    float w0_row = edge(x1, y1, x2, y2, px, py);
    float w1_row = edge(x2, y2, x0, y0, px, py);
    float w2_row = edge(x0, y0, x1, y1, px, py);
    float w0_dx = -(y2 - y1), w0_dy = x2 - x1;
    float w1_dx = -(y0 - y2), w1_dy = x0 - x2;
    float w2_dx = -(y1 - y0), w2_dy = x1 - x0;

    for (int y = min_y; y <= max_y; y++)
    {
        uint32_t *row = fb->pixels + (long)y * fb->pitch;
        float w0 = w0_row, w1 = w1_row, w2 = w2_row;

        for (int x = min_x; x <= max_x; x++)
        {
            if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f)
                row[x] = color;
            w0 += w0_dx;
            w1 += w1_dx;
            w2 += w2_dx;
        }
        w0_row += w0_dy;
        w1_row += w1_dy;
        w2_row += w2_dy;
    }
}
