/*
 * File: model_loader.c
 * Author: ylyamin
 * Wavefront OBJ from memory, no stdio (works on bare metal):
 *   v x y z           vertex
 *   f a b c [d]       face, 1-based vertex indices; "a/t/n" forms accepted,
 *                     a quad becomes two triangles
 * Other lines (normals, texture coordinates, groups, ...) are skipped.
 */
#include <stdlib.h>
#include <string.h>

#include <model_loader.h>

/* Make room for one more element: doubles the capacity when full */
static int grow(void **array, int *capacity, int count, size_t elem_size)
{
    if (count < *capacity)
        return 1;

    int new_capacity = *capacity ? *capacity * 2 : 64;
    void *p = realloc(*array, (size_t)new_capacity * elem_size);
    if (!p)
        return 0;
    *array = p;
    *capacity = new_capacity;
    return 1;
}

static const char *skip_blanks(const char *p, const char *end)
{
    while (p < end && (*p == ' ' || *p == '\t'))
        p++;
    return p;
}

static int is_digit(char c)
{
    return c >= '0' && c <= '9';
}

/* [-+]digits[.digits][e[-+]digits]; NULL if no number */
static const char *parse_float(const char *p, const char *end, float *out)
{
    float sign = 1.0f, value = 0.0f;
    int digits = 0;

    p = skip_blanks(p, end);
    if (p < end && (*p == '-' || *p == '+'))
        sign = (*p++ == '-') ? -1.0f : 1.0f;

    for (; p < end && is_digit(*p); p++, digits++)
        value = value * 10.0f + (float)(*p - '0');

    if (p < end && *p == '.') {
        float scale = 0.1f;
        for (p++; p < end && is_digit(*p); p++, digits++, scale *= 0.1f)
            value += (float)(*p - '0') * scale;
    }
    if (!digits)
        return NULL;

    if (p < end && (*p == 'e' || *p == 'E')) {
        int exp_sign = 1, exp = 0;
        p++;
        if (p < end && (*p == '-' || *p == '+'))
            exp_sign = (*p++ == '-') ? -1 : 1;
        for (; p < end && is_digit(*p); p++)
            exp = exp * 10 + (*p - '0');
        while (exp--)
            value = (exp_sign > 0) ? value * 10.0f : value / 10.0f;
    }

    *out = sign * value;
    return p;
}

/* Face vertex "a", "a/t", "a//n" or "a/t/n": a only; NULL if none */
static const char *parse_index(const char *p, const char *end, int *out)
{
    int value = 0, digits = 0;

    p = skip_blanks(p, end);
    for (; p < end && is_digit(*p); p++, digits++)
        value = value * 10 + (*p - '0');
    if (!digits)
        return NULL;
    while (p < end && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n')
        p++;                                    /* skip "/t/n" */
    *out = value;
    return p;
}

static int add_triangle(mesh_t *mesh, int *capacity, const vec3_t *vertex, int vertex_count,
                        int a, int b, int c)
{
    if (a < 1 || b < 1 || c < 1 || a > vertex_count || b > vertex_count || c > vertex_count)
        return 1;                               /* bad index: face skipped */
    if (!grow((void **)&mesh->triangle, capacity, mesh->count, sizeof(*mesh->triangle)))
        return 0;
    mesh->triangle[mesh->count++] = (triangle_t){
        { vertex[a - 1], vertex[b - 1], vertex[c - 1] },
        { 1.0f, 1.0f, 1.0f, 1.0f }
    };
    return 1;
}

int load_obj_model(const char *text, size_t length, mesh_t *mesh)
{
    const char *p = text, *end = text + length;
    vec3_t *vertex = NULL;
    int vertex_count = 0, vertex_capacity = 0;
    int triangle_capacity = 0;
    int ok = 1;

    mesh->triangle = NULL;
    mesh->count = 0;

    while (ok && p < end)
    {
        const char *line_end = p;
        while (line_end < end && *line_end != '\n')
            line_end++;

        p = skip_blanks(p, line_end);
        if (line_end - p > 1 && p[0] == 'v' && (p[1] == ' ' || p[1] == '\t'))
        {
            vec3_t v = { 0.0f, 0.0f, 0.0f, 1.0f };
            const char *q = parse_float(p + 1, line_end, &v.x);
            if (q) q = parse_float(q, line_end, &v.y);
            if (q) q = parse_float(q, line_end, &v.z);
            if (q) {
                ok = grow((void **)&vertex, &vertex_capacity, vertex_count, sizeof(*vertex));
                if (ok)
                    vertex[vertex_count++] = v;
            }
        }
        else if (line_end - p > 1 && p[0] == 'f' && (p[1] == ' ' || p[1] == '\t'))
        {
            int idx[4], n = 0;
            const char *q = p + 1;
            while (n < 4 && (q = parse_index(q, line_end, &idx[n])) != NULL)
                n++;
            if (n >= 3)
                ok = add_triangle(mesh, &triangle_capacity, vertex, vertex_count, idx[0], idx[1], idx[2]);
            if (ok && n == 4)
                ok = add_triangle(mesh, &triangle_capacity, vertex, vertex_count, idx[0], idx[2], idx[3]);
        }

        p = line_end + 1;
    }

    free(vertex);
    if (!ok || mesh->count == 0) {
        free_model(mesh);
        return 0;
    }
    return 1;
}

int load_cube_model(mesh_t *mesh)
{
    static const triangle_t cube[] = {
        // SOUTH
        { { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        { { { 0.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        // EAST
        { { { 1.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        { { { 1.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 0.0f, 1.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        // NORTH
        { { { 1.0f, 0.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 1.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        { { { 1.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 1.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        // WEST
        { { { 0.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        { { { 0.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        // TOP
        { { { 0.0f, 1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        { { { 0.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        // BOTTOM
        { { { 1.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
        { { { 1.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f } }, { 1.0f, 1.0f, 1.0f, 1.0f } },
    };

    mesh->count = (int)(sizeof(cube) / sizeof(cube[0]));
    mesh->triangle = malloc(sizeof(cube));
    if (!mesh->triangle) {
        mesh->count = 0;
        return 0;
    }
    memcpy(mesh->triangle, cube, sizeof(cube));
    return 1;
}

void free_model(mesh_t *mesh)
{
    free(mesh->triangle);
    mesh->triangle = NULL;
    mesh->count = 0;
}
