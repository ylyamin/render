/*
 * File: algebra.h
 * Author: ylyamin
 */
#ifndef ALGEBRA_H_
#define ALGEBRA_H_

#define MODEL_TRI_COUNT 105

typedef struct
{
    float x, y, z, w;
} vec3_t;

typedef struct
{
    float r, g, b, a;
} color_t;

typedef struct
{
    vec3_t point[3];
    color_t color;
} triangle_t;

typedef struct
{ 
    triangle_t triangle[MODEL_TRI_COUNT]; //TODO: change to malloc
} mesh_t;

typedef struct
{
    float matrix[4][4];
} mat4_t;

vec3_t matrix_multiply_vector(mat4_t * matrix, vec3_t * vec);


#endif  //ALGEBRA_H_