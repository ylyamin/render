/*
 * File: model_loader.c
 * Author: ylyamin
 * Wavefront OBJ: "v x y z" vertices and "f a b c" triangles (1-based
 * indices). Other lines (normals, texture coordinates, ...) are skipped.
 */
#include <stdio.h>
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

int load_obj_model(const char *file_name, mesh_t *mesh)
{
    FILE *fp = fopen(file_name, "r");
    if (!fp) {
        printf("Cannot open %s\n", file_name);
        return 0;
    }

    vec3_t *vertex = NULL;
    int vertex_count = 0, vertex_capacity = 0;
    int triangle_capacity = 0;
    char line[256];
    int ok = 1;

    mesh->triangle = NULL;
    mesh->count = 0;

    while (ok && fgets(line, sizeof(line), fp))
    {
        vec3_t v = { 0.0f, 0.0f, 0.0f, 1.0f };
        int a, b, c;

        if (sscanf(line, "v %f %f %f", &v.x, &v.y, &v.z) == 3)
        {
            ok = grow((void **)&vertex, &vertex_capacity, vertex_count, sizeof(*vertex));
            if (ok)
                vertex[vertex_count++] = v;
        }
        else if (sscanf(line, "f %d %d %d", &a, &b, &c) == 3)
        {
            if (a < 1 || b < 1 || c < 1 || a > vertex_count || b > vertex_count || c > vertex_count) {
                printf("%s: face with a bad vertex index skipped\n", file_name);
                continue;
            }
            ok = grow((void **)&mesh->triangle, &triangle_capacity, mesh->count, sizeof(*mesh->triangle));
            if (ok)
                mesh->triangle[mesh->count++] = (triangle_t){
                    { vertex[a - 1], vertex[b - 1], vertex[c - 1] },
                    { 1.0f, 1.0f, 1.0f, 1.0f }
                };
        }
    }

    fclose(fp);
    free(vertex);

    if (!ok)
        printf("%s: out of memory\n", file_name);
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
