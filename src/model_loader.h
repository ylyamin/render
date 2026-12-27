/*
 * File: model_loader.h
 * Author: ylyamin
 */
#ifndef MODEL_LOADER_H_
#define MODEL_LOADER_H_
#include <math3d.h>

typedef struct
{
    triangle_t *triangle;   /* malloc'ed, count entries */
    int count;
} mesh_t;

int  load_obj_model(const char *file_name, mesh_t *mesh);   /* 1: ok, 0: error */
int  load_cube_model(mesh_t *mesh);
void free_model(mesh_t *mesh);

#endif  //MODEL_LOADER_H_
