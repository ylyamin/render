/*
 * File: render.c
 * Author: ylyamin
 * Per frame: rotate, move into view, cull back faces, light, project,
 * sort back to front (painter's algorithm), rasterize into the framebuffer.
 */
#include <stdlib.h>

#include <render.h>
#include <raster.h>
#include <math3d.h>
#include <model_loader.h>

#define MODEL_DISTANCE  8.0f    /* model moved this far into the screen */
#define MODEL_SIZE      9.0f    /* every model scaled to this largest side */
#define BACKGROUND      RASTER_ARGB(255, 0, 0, 0)

static mesh_t model;
static mat4_t mat_proj;
static triangle_t *to_raster;   /* visible triangles of the current frame */
static float *depth;            /* their average z, sort key */
static int screen_width, screen_height;

/* Center the model on its bounding box and scale its largest side to size:
 * models made in any units fill the screen the same way */
static void fit_model(mesh_t *mesh, float size)
{
    vec3_t lo = mesh->triangle[0].point[0], hi = lo;

    for (int i = 0; i < mesh->count; i++)
        for (int k = 0; k < 3; k++) {
            const vec3_t *p = &mesh->triangle[i].point[k];
            if (p->x < lo.x) lo.x = p->x;
            if (p->y < lo.y) lo.y = p->y;
            if (p->z < lo.z) lo.z = p->z;
            if (p->x > hi.x) hi.x = p->x;
            if (p->y > hi.y) hi.y = p->y;
            if (p->z > hi.z) hi.z = p->z;
        }

    vec3_t center = { (lo.x + hi.x) * 0.5f, (lo.y + hi.y) * 0.5f, (lo.z + hi.z) * 0.5f, 1.0f };
    float extent = hi.x - lo.x;
    if (hi.y - lo.y > extent) extent = hi.y - lo.y;
    if (hi.z - lo.z > extent) extent = hi.z - lo.z;
    float scale = extent > 0.0f ? size / extent : 1.0f;

    for (int i = 0; i < mesh->count; i++)
        for (int k = 0; k < 3; k++) {
            vec3_t *p = &mesh->triangle[i].point[k];
            p->x = (p->x - center.x) * scale;
            p->y = (p->y - center.y) * scale;
            p->z = (p->z - center.z) * scale;
        }
}

int render_init(const char *obj_text, size_t obj_length, int width, int height)
{
    if (!load_obj_model(obj_text, obj_length, &model))
        return 0;
    //load_cube_model(&model);
    fit_model(&model, MODEL_SIZE);

    to_raster = malloc(sizeof(*to_raster) * (size_t)model.count);
    depth = malloc(sizeof(*depth) * (size_t)model.count);
    if (!to_raster || !depth) {
        render_quit();
        return 0;
    }

    screen_width = width;
    screen_height = height;
    mat_proj = matrix_make_projection(90.0f, (float)height / (float)width, 0.1f, 1000.0f);
    return 1;
}

int render_triangles(void)
{
    return model.count;
}

void render_quit(void)
{
    free(to_raster);
    free(depth);
    to_raster = NULL;
    depth = NULL;
    free_model(&model);
}

/* Shell sort, farther (bigger z) first; no qsort on bare metal */
static void sort_back_to_front(triangle_t *tri, float *key, int n)
{
    static const int gaps[] = { 701, 301, 132, 57, 23, 10, 4, 1 };

    for (unsigned g = 0; g < sizeof(gaps) / sizeof(gaps[0]); g++) {
        int gap = gaps[g];
        for (int i = gap; i < n; i++) {
            triangle_t t = tri[i];
            float k = key[i];
            int j = i;
            for (; j >= gap && key[j - gap] < k; j -= gap) {
                tri[j] = tri[j - gap];
                key[j] = key[j - gap];
            }
            tri[j] = t;
            key[j] = k;
        }
    }
}

static uint32_t shade(float brightness, float alpha)
{
    if (brightness < 0.0f) brightness = 0.0f;
    if (brightness > 1.0f) brightness = 1.0f;
    uint32_t c = (uint32_t)(brightness * 255.0f + 0.5f);
    return RASTER_ARGB((uint32_t)(alpha * 255.0f + 0.5f), c, c, c);
}

void render_frame(const framebuffer_t *fb, uint32_t time_ms)
{
    float theta = 0.001f * (float)time_ms;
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

        depth[visible] = (proj.point[0].z + proj.point[1].z + proj.point[2].z) / 3.0f;
        to_raster[visible++] = proj;
    }

    // Painter's algorithm: draw from back to front
    sort_back_to_front(to_raster, depth, visible);

    raster_clear(fb, BACKGROUND);
    for (int i = 0; i < visible; i++)
    {
        const triangle_t *t = &to_raster[i];
        raster_fill_triangle(fb, t->point[0].x, t->point[0].y,
                                 t->point[1].x, t->point[1].y,
                                 t->point[2].x, t->point[2].y,
                                 shade(t->color.r, t->color.a));
    }
}
