/*
 * File: model_loader.h
 * Author: ylyamin
 */
#ifndef MODEL_LOADER_H_
#define MODEL_LOADER_H_
#include <algebra.h>

int load_obj_model(char *file_name, mesh_t *input_model);
int load_cube_model(mesh_t *input_model);

#endif  //MODEL_LOADER_H_