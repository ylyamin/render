#include <math.h>
#include <algebra.h>

vec3_t vector_add(vec3_t *v1, vec3_t *v2)
{
    return (vec3_t){ v1->x + v2->x, v1->y + v2->y, v1->z + v2->z };
}

vec3_t vector_sub(vec3_t *v1, vec3_t *v2)
{
    return (vec3_t){ v1->x - v2->x, v1->y - v2->y, v1->z - v2->z };
}

vec3_t vector_mul(vec3_t *v1, float k)
{
    return (vec3_t){ v1->x * k, v1->y * k, v1->z * k };
}

vec3_t vector_div(vec3_t *v1, float k)
{
    return (vec3_t){ v1->x / k, v1->y / k, v1->z / k };
}

float vector_dot_product(vec3_t *v1, vec3_t *v2)
{
    return v1->x * v2->x + v1->y * v2->y + v1->z * v2->z;
}

float vector_length(vec3_t *v)
{
    return sqrtf(vector_dot_product(v, v));
}

vec3_t vector_normalize(vec3_t *v)
{
    float l = vector_length(v);
    return (vec3_t){ v->x / l, v->y / l, v->z / l };
}

vec3_t vector_cross_product(vec3_t *v1, vec3_t *v2)
{
    vec3_t v;
    v.x = v1->y * v2->z - v1->z * v2->y;
    v.y = v1->z * v2->x - v1->x * v2->z;
    v.z = v1->x * v2->y - v1->y * v2->x;
    return v;
}

vec3_t matrix_multiply_vector(mat4_t * matrix, vec3_t * vec)
{
    vec3_t output;

    output.x = vec->x * matrix->matrix[0][0] + vec->y * matrix->matrix[1][0] + vec->z * matrix->matrix[2][0] + vec->w * matrix->matrix[3][0];
    output.y = vec->x * matrix->matrix[0][1] + vec->y * matrix->matrix[1][1] + vec->z * matrix->matrix[2][1] + vec->w * matrix->matrix[3][1];
    output.z = vec->x * matrix->matrix[0][2] + vec->y * matrix->matrix[1][2] + vec->z * matrix->matrix[2][2] + vec->w * matrix->matrix[3][2];
    output.w = vec->x * matrix->matrix[0][3] + vec->y * matrix->matrix[1][3] + vec->z * matrix->matrix[2][3] + vec->w * matrix->matrix[3][3];

    if (output.w != 0.0f)
    {
        output.x /= output.w; 
        output.y /= output.w; 
        output.z /= output.w;
    } 
    return output;

}

mat4_t matrix_make_identity()
{
    mat4_t matrix;
    matrix.matrix[0][0] = 1.0f;
    matrix.matrix[1][1] = 1.0f;
    matrix.matrix[2][2] = 1.0f;
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_make_rotation_x(float fAngleRad)
{
    mat4_t matrix;
    matrix.matrix[0][0] = 1.0f;
    matrix.matrix[1][1] = cosf(fAngleRad);
    matrix.matrix[1][2] = sinf(fAngleRad);
    matrix.matrix[2][1] = -sinf(fAngleRad);
    matrix.matrix[2][2] = cosf(fAngleRad);
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_make_rotation_y(float fAngleRad)
{
    mat4_t matrix;
    matrix.matrix[0][0] = cosf(fAngleRad);
    matrix.matrix[0][2] = sinf(fAngleRad);
    matrix.matrix[2][0] = -sinf(fAngleRad);
    matrix.matrix[1][1] = 1.0f;
    matrix.matrix[2][2] = cosf(fAngleRad);
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_make_rotation_z(float fAngleRad)
{
    mat4_t matrix;
    matrix.matrix[0][0] = cosf(fAngleRad);
    matrix.matrix[0][1] = sinf(fAngleRad);
    matrix.matrix[1][0] = -sinf(fAngleRad);
    matrix.matrix[1][1] = cosf(fAngleRad);
    matrix.matrix[2][2] = 1.0f;
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}

mat4_t matrix_make_translation(float x, float y, float z)
{
    mat4_t matrix;
    matrix.matrix[0][0] = 1.0f;
    matrix.matrix[1][1] = 1.0f;
    matrix.matrix[2][2] = 1.0f;
    matrix.matrix[3][3] = 1.0f;
    matrix.matrix[3][0] = x;
    matrix.matrix[3][1] = y;
    matrix.matrix[3][2] = z;
    return matrix;
}

mat4_t matrix_make_projection(float fFovDegrees, float fAspectRatio, float fNear, float fFar)
{
    float fFovRad = 1.0f / tanf(fFovDegrees * 0.5f / 180.0f * 3.14159f);
    mat4_t matrix;
    matrix.matrix[0][0] = fAspectRatio * fFovRad;
    matrix.matrix[1][1] = fFovRad;
    matrix.matrix[2][2] = fFar / (fFar - fNear);
    matrix.matrix[3][2] = (-fFar * fNear) / (fFar - fNear);
    matrix.matrix[2][3] = 1.0f;
    matrix.matrix[3][3] = 0.0f;
    return matrix;
}

mat4_t matrix_multiply_matrix(mat4_t *m1, mat4_t *m2)
{
    mat4_t matrix;
    for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++)
            matrix.matrix[r][c] = m1->matrix[r][0] * m2->matrix[0][c] + m1->matrix[r][1] * m2->matrix[1][c] + m1->matrix[r][2] * m2->matrix[2][c] + m1->matrix[r][3] * m2->matrix[3][c];
    return matrix;
}

mat4_t matrix_point_at(vec3_t *pos, vec3_t *target, vec3_t *up)
{
    // Calculate new forward direction
    vec3_t newForward = vector_sub(target, pos);
    newForward = vector_normalize(&newForward);

    // Calculate new Up direction
    vec3_t a = vector_mul(&newForward, vector_dot_product(up, &newForward));
    vec3_t newUp = vector_sub(up, &a);
    newUp = vector_normalize(&newUp);

    // New Right direction is easy, its just cross product
    vec3_t newRight = vector_cross_product(&newUp, &newForward);

    // Construct Dimensioning and Translation Matrix	
    mat4_t matrix;
    matrix.matrix[0][0] = newRight.x;	matrix.matrix[0][1] = newRight.y;	matrix.matrix[0][2] = newRight.z;	matrix.matrix[0][3] = 0.0f;
    matrix.matrix[1][0] = newUp.x;		matrix.matrix[1][1] = newUp.y;		matrix.matrix[1][2] = newUp.z;		matrix.matrix[1][3] = 0.0f;
    matrix.matrix[2][0] = newForward.x;	matrix.matrix[2][1] = newForward.y;	matrix.matrix[2][2] = newForward.z;	matrix.matrix[2][3] = 0.0f;
    matrix.matrix[3][0] = pos->x;		matrix.matrix[3][1] = pos->y;		matrix.matrix[3][2] = pos->z;		matrix.matrix[3][3] = 1.0f;
    return matrix;

}

mat4_t matrix_quick_inverse(mat4_t *m) // Only for Rotation/Translation Matrices
{
    mat4_t matrix;
    matrix.matrix[0][0] = m->matrix[0][0]; matrix.matrix[0][1] = m->matrix[1][0]; matrix.matrix[0][2] = m->matrix[2][0]; matrix.matrix[0][3] = 0.0f;
    matrix.matrix[1][0] = m->matrix[0][1]; matrix.matrix[1][1] = m->matrix[1][1]; matrix.matrix[1][2] = m->matrix[2][1]; matrix.matrix[1][3] = 0.0f;
    matrix.matrix[2][0] = m->matrix[0][2]; matrix.matrix[2][1] = m->matrix[1][2]; matrix.matrix[2][2] = m->matrix[2][2]; matrix.matrix[2][3] = 0.0f;
    matrix.matrix[3][0] = -(m->matrix[3][0] * matrix.matrix[0][0] + m->matrix[3][1] * matrix.matrix[1][0] + m->matrix[3][2] * matrix.matrix[2][0]);
    matrix.matrix[3][1] = -(m->matrix[3][0] * matrix.matrix[0][1] + m->matrix[3][1] * matrix.matrix[1][1] + m->matrix[3][2] * matrix.matrix[2][1]);
    matrix.matrix[3][2] = -(m->matrix[3][0] * matrix.matrix[0][2] + m->matrix[3][1] * matrix.matrix[1][2] + m->matrix[3][2] * matrix.matrix[2][2]);
    matrix.matrix[3][3] = 1.0f;
    return matrix;
}