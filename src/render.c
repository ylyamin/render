/*
 * File: render.c
 * Author: ylyamin
 * Per frame: rotate, move into view, cull back faces, light, project,
 * sort back to front (painter's algorithm), draw.
 */
#include <stdio.h>
#include <stdlib.h>

#include <render.h>
#include <sdl_backend.h>
#include <math3d.h>
#include <model_loader.h>

#define MODEL_FILE      "models/VideoShip.obj"
#define MODEL_DISTANCE  8.0f    /* model moved this far into the screen */

static mesh_t model;
static mat4_t mat_proj;
static triangle_t *to_raster;  /* visible triangles of the current frame */

int render_init(int screen_width, int screen_height)
{
    if (!load_obj_model(MODEL_FILE, &model))
        return 0;
    //load_cube_model(&model);

    to_raster = malloc(sizeof(*to_raster) * (size_t)model.count);
    if (!to_raster) {
        free_model(&model);
        return 0;
    }

    mat_proj = matrix_make_projection(90.0f, (float)screen_height / (float)screen_width, 0.1f, 1000.0f);

    printf("Render init complete: %d triangles\n", model.count);
    return 1;
}

void render_quit(void)
{
    free(to_raster);
    to_raster = NULL;
    free_model(&model);
}

/* qsort: farther triangles (bigger average z) first */
static int compare_depth(const void *elem1, const void *elem2)
{
    const triangle_t *f = elem1;
    const triangle_t *s = elem2;

    float z1 = (f->point[0].z + f->point[1].z + f->point[2].z) / 3.0f;
    float z2 = (s->point[0].z + s->point[1].z + s->point[2].z) / 3.0f;

    return (z1 < z2) - (z1 > z2);
}

void render_update(SDL_Renderer *renderer, int screen_width, int screen_height, Uint64 elapsed_time_ms)
{
    float theta = 0.001f * (float)elapsed_time_ms;
    mat4_t rot_z = matrix_make_rotation_z(theta);
    mat4_t rot_x = matrix_make_rotation_x(theta * 0.5f);

    vec3_t camera = { 0.0f, 0.0f, 0.0f, 1.0f };
    vec3_t light = { 0.0f, 0.0f, -1.0f, 1.0f };
    light = vector_normalize(&light);

    int visible = 0;

    for (int i = 0; i < model.count; i++)
    {
        triangle_t view;

        // Rotate around Z, then X, then move into the screen
        for (int k = 0; k < 3; k++)
        {
            vec3_t p = matrix_multiply_vector(&rot_z, &model.triangle[i].point[k]);
            view.point[k] = matrix_multiply_vector(&rot_x, &p);
            view.point[k].z += MODEL_DISTANCE;
        }

        // Surface normal from the cross product of two edges
        vec3_t line1 = vector_sub(&view.point[1], &view.point[0]);
        vec3_t line2 = vector_sub(&view.point[2], &view.point[0]);
        vec3_t normal = vector_cross_product(&line1, &line2);
        normal = vector_normalize(&normal);

        // Back-face culling: skip triangles facing away from the camera
        vec3_t to_camera = vector_sub(&view.point[0], &camera);
        if (vector_dot_product(&normal, &to_camera) >= 0.0f)
            continue;

        // Flat shading: how much the surface faces the light
        float dp = vector_dot_product(&normal, &light);

        // Project to 2D and scale into the screen
        triangle_t proj;
        for (int k = 0; k < 3; k++)
        {
            proj.point[k] = matrix_multiply_vector(&mat_proj, &view.point[k]);
            proj.point[k].x = (proj.point[k].x + 1.0f) * 0.5f * (float)screen_width;
            proj.point[k].y = (proj.point[k].y + 1.0f) * 0.5f * (float)screen_height;
        }
        proj.color = (color_t){ dp, dp, dp, model.triangle[i].color.a };

        to_raster[visible++] = proj;
    }

    // Painter's algorithm: draw from back to front
    qsort(to_raster, (size_t)visible, sizeof(*to_raster), compare_depth);

    for (int i = 0; i < visible; i++)
    {
        const triangle_t *t = &to_raster[i];
        fill_triangle(renderer,
                      t->point[0].x, t->point[0].y,
                      t->point[1].x, t->point[1].y,
                      t->point[2].x, t->point[2].y,
                      (SDL_FColor){ t->color.r, t->color.g, t->color.b, t->color.a });
        //draw_triangle(renderer, ..., (SDL_FColor){ 0.0f, 0.0f, 0.0f, 1.0f });  /* wireframe */
    }
}
