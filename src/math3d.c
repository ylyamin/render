/*
 * File: math3d.c
 * Author: ylyamin
 */
#include <math.h>
#include <math3d.h>

#define PI 3.14159265f

vec3_t vector_add(const vec3_t *v1, const vec3_t *v2)
{
    return (vec3_t){ v1->x + v2->x, v1->y + v2->y, v1->z + v2->z, 1.0f };
}

vec3_t vector_sub(const vec3_t *v1, const vec3_t *v2)
{
    return (vec3_t){ v1->x - v2->x, v1->y - v2->y, v1->z - v2->z, 1.0f };
}

vec3_t vector_mul(const vec3_t *v1, float k)
{
    return (vec3_t){ v1->x * k, v1->y * k, v1->z * k, 1.0f };
}

vec3_t vector_div(const vec3_t *v1, float k)
{
    return (vec3_t){ v1->x / k, v1->y / k, v1->z / k, 1.0f };
}

float vector_dot_product(const vec3_t *v1, const vec3_t *v2)
{
    return v1->x * v2->x + v1->y * v2->y + v1->z * v2->z;
}

float vector_length(const vec3_t *v)
{
    return sqrtf(vector_dot_product(v, v));
}

vec3_t vector_normalize(const vec3_t *v)
{
    float l = vector_length(v);
    return (vec3_t){ v->x / l, v->y / l, v->z / l, 1.0f };
}

vec3_t vector_cross_product(const vec3_t *v1, const vec3_t *v2)
{
    return (vec3_t){
        v1->y * v2->z - v1->z * v2->y,
        v1->z * v2->x - v1->x * v2->z,
        v1->x * v2->y - v1->y * v2->x,
        1.0f
    };
}

/* v * M, then divide by w (perspective divide) */
vec3_t matrix_multiply_vector(const mat4_t *matrix, const vec3_t *vec)
{
    const float (*m)[4] = matrix->matrix;
    vec3_t output;

    output.x = vec->x * m[0][0] + vec->y * m[1][0] + vec->z * m[2][0] + vec->w * m[3][0];
    output.y = vec->x * m[0][1] + vec->y * m[1][1] + vec->z * m[2][1] + vec->w * m[3][1];
    output.z = vec->x * m[0][2] + vec->y * m[1][2] + vec->z * m[2][2] + vec->w * m[3][2];
    output.w = vec->x * m[0][3] + vec->y * m[1][3] + vec->z * m[2][3] + vec->w * m[3][3];

    if (output.w != 0.0f)
    {
        output.x /= output.w;
        output.y /= output.w;
        output.z /= output.w;
    }
    return output;
}

mat4_t matrix_multiply_matrix(const mat4_t *m1, const mat4_t *m2)
{
    mat4_t matrix = {0};
    for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++)
            matrix.matrix[r][c] = m1->matrix[r][0] * m2->matrix[0][c] + m1->matrix[r][1] * m2->matrix[1][c] +
                                  m1->matrix[r][2] * m2->matrix[2][c] + m1->matrix[r][3] * m2->matrix[3][c];
    return matrix;
}

mat4_t matrix_make_identity(void)
{
    mat4_t matrix = {0};
    matrix.matrix[0][0] = 1.0f;
    matrix.matrix[1][1] = 1.0f;
    matrix.matrix[2][2] = 1.0f;
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_make_rotation_x(float angle_rad)
{
    mat4_t matrix = {0};
    matrix.matrix[0][0] = 1.0f;
    matrix.matrix[1][1] = cosf(angle_rad);
    matrix.matrix[1][2] = sinf(angle_rad);
    matrix.matrix[2][1] = -sinf(angle_rad);
    matrix.matrix[2][2] = cosf(angle_rad);
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_make_rotation_y(float angle_rad)
{
    mat4_t matrix = {0};
    matrix.matrix[0][0] = cosf(angle_rad);
    matrix.matrix[0][2] = sinf(angle_rad);
    matrix.matrix[2][0] = -sinf(angle_rad);
    matrix.matrix[1][1] = 1.0f;
    matrix.matrix[2][2] = cosf(angle_rad);
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_make_rotation_z(float angle_rad)
{
    mat4_t matrix = {0};
    matrix.matrix[0][0] = cosf(angle_rad);
    matrix.matrix[0][1] = sinf(angle_rad);
    matrix.matrix[1][0] = -sinf(angle_rad);
    matrix.matrix[1][1] = cosf(angle_rad);
    matrix.matrix[2][2] = 1.0f;
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_make_translation(float x, float y, float z)
{
    mat4_t matrix = matrix_make_identity();
    matrix.matrix[3][0] = x;
    matrix.matrix[3][1] = y;
    matrix.matrix[3][2] = z;
    return matrix;
}

/* aspect_ratio = height / width */
mat4_t matrix_make_projection(float fov_degrees, float aspect_ratio, float z_near, float z_far)
{
    float fov_rad = 1.0f / tanf(fov_degrees * 0.5f / 180.0f * PI);
    mat4_t matrix = {0};
    matrix.matrix[0][0] = aspect_ratio * fov_rad;
    matrix.matrix[1][1] = fov_rad;
    matrix.matrix[2][2] = z_far / (z_far - z_near);
    matrix.matrix[3][2] = (-z_far * z_near) / (z_far - z_near);
    matrix.matrix[2][3] = 1.0f;
    return matrix;
}

mat4_t matrix_point_at(const vec3_t *pos, const vec3_t *target, const vec3_t *up)
{
    // New forward direction
    vec3_t forward = vector_sub(target, pos);
    forward = vector_normalize(&forward);

    // New up direction
    vec3_t a = vector_mul(&forward, vector_dot_product(up, &forward));
    vec3_t new_up = vector_sub(up, &a);
    new_up = vector_normalize(&new_up);

    // New right direction is just the cross product
    vec3_t right = vector_cross_product(&new_up, &forward);

    // Dimensioning and translation matrix
    mat4_t matrix = {0};
    matrix.matrix[0][0] = right.x;   matrix.matrix[0][1] = right.y;   matrix.matrix[0][2] = right.z;
    matrix.matrix[1][0] = new_up.x;  matrix.matrix[1][1] = new_up.y;  matrix.matrix[1][2] = new_up.z;
    matrix.matrix[2][0] = forward.x; matrix.matrix[2][1] = forward.y; matrix.matrix[2][2] = forward.z;
    matrix.matrix[3][0] = pos->x;    matrix.matrix[3][1] = pos->y;    matrix.matrix[3][2] = pos->z;
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_quick_inverse(const mat4_t *m)
{
    mat4_t matrix = {0};
    matrix.matrix[0][0] = m->matrix[0][0]; matrix.matrix[0][1] = m->matrix[1][0]; matrix.matrix[0][2] = m->matrix[2][0];
    matrix.matrix[1][0] = m->matrix[0][1]; matrix.matrix[1][1] = m->matrix[1][1]; matrix.matrix[1][2] = m->matrix[2][1];
    matrix.matrix[2][0] = m->matrix[0][2]; matrix.matrix[2][1] = m->matrix[1][2]; matrix.matrix[2][2] = m->matrix[2][2];
    matrix.matrix[3][0] = -(m->matrix[3][0] * matrix.matrix[0][0] + m->matrix[3][1] * matrix.matrix[1][0] + m->matrix[3][2] * matrix.matrix[2][0]);
    matrix.matrix[3][1] = -(m->matrix[3][0] * matrix.matrix[0][1] + m->matrix[3][1] * matrix.matrix[1][1] + m->matrix[3][2] * matrix.matrix[2][1]);
    matrix.matrix[3][2] = -(m->matrix[3][0] * matrix.matrix[0][2] + m->matrix[3][1] * matrix.matrix[1][2] + m->matrix[3][2] * matrix.matrix[2][2]);
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}
