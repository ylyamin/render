/*
 * File: math3d.h
 * Author: ylyamin
 */
#ifndef MATH3D_H_
#define MATH3D_H_

/* 3D point or direction; w = 1 for points, used by the 4x4 transforms */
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

/* Row vector convention: v' = v * M */
typedef struct
{
    float matrix[4][4];
} mat4_t;

#define M3D_PI 3.14159265f

/* Own scalar math: no libm needed (bare-metal targets have none) */
float m3d_sqrt(float x);
float m3d_sin(float x);
float m3d_cos(float x);
float m3d_tan(float x);

vec3_t vector_add(const vec3_t *v1, const vec3_t *v2);
vec3_t vector_sub(const vec3_t *v1, const vec3_t *v2);
vec3_t vector_mul(const vec3_t *v1, float k);
vec3_t vector_div(const vec3_t *v1, float k);
float  vector_dot_product(const vec3_t *v1, const vec3_t *v2);
float  vector_length(const vec3_t *v);
vec3_t vector_normalize(const vec3_t *v);
vec3_t vector_cross_product(const vec3_t *v1, const vec3_t *v2);

vec3_t matrix_multiply_vector(const mat4_t *matrix, const vec3_t *vec);
mat4_t matrix_multiply_matrix(const mat4_t *m1, const mat4_t *m2);
mat4_t matrix_make_identity(void);
mat4_t matrix_make_rotation_x(float angle_rad);
mat4_t matrix_make_rotation_y(float angle_rad);
mat4_t matrix_make_rotation_z(float angle_rad);
mat4_t matrix_make_translation(float x, float y, float z);
mat4_t matrix_make_projection(float fov_degrees, float aspect_ratio, float z_near, float z_far);
mat4_t matrix_point_at(const vec3_t *pos, const vec3_t *target, const vec3_t *up);
mat4_t matrix_quick_inverse(const mat4_t *m);   /* rotation/translation matrices only */

#endif  //MATH3D_H_
