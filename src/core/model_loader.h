/*
 * File: model_loader.h
 * Author: ylyamin
 */
#ifndef MODEL_LOADER_H_
#define MODEL_LOADER_H_
#include <stddef.h>
#include <math3d.h>

typedef struct
{
    triangle_t *triangle;   /* malloc'ed, count entries */
    int count;
} mesh_t;

/* Wavefront OBJ text (the whole file in memory, not 0-terminated).
 * 1: ok, 0: error (no triangles, bad data or out of memory) */
int  load_obj_model(const char *text, size_t length, mesh_t *mesh);
int  load_cube_model(mesh_t *mesh);
void free_model(mesh_t *mesh);

#endif  //MODEL_LOADER_H_
