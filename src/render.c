/*
 * File: render.c
 * Author: ylyamin
 */
#include <SDL3/SDL.h>
#include <stdio.h>
#include <math.h>

typedef struct
{
    float x, y, z;
} vec3_t;

typedef struct
{
    vec3_t point[3];
} triangle_t;

typedef struct
{ 
    triangle_t triangle[100];
} mesh_t;

typedef struct
{
    float matrix[4][4];
} mat4_t;


mesh_t cube;
mat4_t mat_proj;

void multiply_matrix_vector(vec3_t * input, vec3_t * output, mat4_t * matrix);

void init_render(int screen_width,int screen_height)
{
    cube = (mesh_t){ 

        (triangle_t) 
        //SOUTH
        { 0.0f, 0.0f, 0.0f,    0.0f, 1.0f, 0.0f,    1.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f,    1.0f, 1.0f, 0.0f,    1.0f, 0.0f, 0.0f },
        // EAST                                                      
        { 1.0f, 0.0f, 0.0f,    1.0f, 1.0f, 0.0f,    1.0f, 1.0f, 1.0f },
        { 1.0f, 0.0f, 0.0f,    1.0f, 1.0f, 1.0f,    1.0f, 0.0f, 1.0f },
        // NORTH                                                     
        { 1.0f, 0.0f, 1.0f,    1.0f, 1.0f, 1.0f,    0.0f, 1.0f, 1.0f },
        { 1.0f, 0.0f, 1.0f,    0.0f, 1.0f, 1.0f,    0.0f, 0.0f, 1.0f },
        // WEST                                                      
        { 0.0f, 0.0f, 1.0f,    0.0f, 1.0f, 1.0f,    0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f,    0.0f, 1.0f, 0.0f,    0.0f, 0.0f, 0.0f },
        // TOP                                                       
        { 0.0f, 1.0f, 0.0f,    0.0f, 1.0f, 1.0f,    1.0f, 1.0f, 1.0f },
        { 0.0f, 1.0f, 0.0f,    1.0f, 1.0f, 1.0f,    1.0f, 1.0f, 0.0f },
        // BOTTOM                                                    
        { 1.0f, 0.0f, 1.0f,    0.0f, 0.0f, 1.0f,    0.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 1.0f,    0.0f, 0.0f, 0.0f,    1.0f, 0.0f, 0.0f },
    };

    //Projection matrix
    float fNear = 0.1f;
	float fFar = 1000.0f;
	float fFov = 90.0f;
	float fAspectRatio = (float) screen_height / (float) screen_width;
	float fFovRad = 1.0f / tanf(fFov * 0.5f / 180.0f * 3.14159f);

    mat_proj = (mat4_t){
        .matrix[0][0] = fAspectRatio * fFovRad,
        .matrix[0][1] = 0.0f,
        .matrix[0][2] = 0.0f,
        .matrix[0][3] = 0.0f,

        .matrix[1][0] = 0.0f,
		.matrix[1][1] = fFovRad,
        .matrix[1][2] = 0.0f,
        .matrix[1][3] = 0.0f,

        .matrix[2][0] = 0.0f,
        .matrix[2][1] = 0.0f,
		.matrix[2][2] = fFar / (fFar - fNear),
		.matrix[2][3] = 1.0f,

        .matrix[3][0] = 0.0f,
        .matrix[3][1] = 0.0f,
		.matrix[3][2] = (-fFar * fNear) / (fFar - fNear),
		.matrix[3][3] = 0.0f,
    };
    printf("render inited\n\r");
}

void multiply_matrix_vector(vec3_t * input, vec3_t * output, mat4_t * matrix)
{
    output->x = input->x * matrix->matrix[0][0] + input->y * matrix->matrix[1][0] + input->z * matrix->matrix[2][0] + matrix->matrix[3][0];
    output->y = input->x * matrix->matrix[0][1] + input->y * matrix->matrix[1][1] + input->z * matrix->matrix[2][1] + matrix->matrix[3][1];
    output->z = input->x * matrix->matrix[0][2] + input->y * matrix->matrix[1][2] + input->z * matrix->matrix[2][2] + matrix->matrix[3][2];
    float w   = input->x * matrix->matrix[0][3] + input->y * matrix->matrix[1][3] + input->z * matrix->matrix[2][3] + matrix->matrix[3][3];

    if (w != 0.0f)
    {
        output->x /= w; output->y /= w; output->z /= w;
    }
}

void DrawTriangle(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3)
{

    //printf("SDL x1:%d, y1:%d, x2:%d, y2:%d, x3:%d, y3:%d\n\r", x1, y1, x2, y2, x3, y3);


    SDL_RenderLine(renderer, x1, y1, x2, y2);
    SDL_RenderLine(renderer, x2, y2, x3, y3);
    SDL_RenderLine(renderer, x3, y3, x1, y1);
}

float fTheta;

void get_render(SDL_Renderer *renderer, int screen_width, int screen_height)
{
	// Set up rotation matrices
    mat4_t matRotZ, matRotX;

    fTheta = 0.001f * SDL_NS_TO_MS(SDL_GetTicksNS());

    matRotZ.matrix[0][0] = 0;
    matRotZ.matrix[0][1] = 0;
    matRotZ.matrix[0][2] = 0;
    matRotZ.matrix[0][3] = 0;

    matRotZ.matrix[1][0] = 0;
    matRotZ.matrix[1][1] = 0;
    matRotZ.matrix[1][2] = 0;
    matRotZ.matrix[1][3] = 0;

    matRotZ.matrix[2][0] = 0;
    matRotZ.matrix[2][1] = 0;
    matRotZ.matrix[2][2] = 0;
    matRotZ.matrix[2][3] = 0;

    matRotZ.matrix[3][0] = 0;
    matRotZ.matrix[3][1] = 0;
    matRotZ.matrix[3][2] = 0;
    matRotZ.matrix[3][3] = 0;

    matRotX.matrix[0][0] = 0;
    matRotX.matrix[0][1] = 0;
    matRotX.matrix[0][2] = 0;
    matRotX.matrix[0][3] = 0;

    matRotX.matrix[1][0] = 0;
    matRotX.matrix[1][1] = 0;
    matRotX.matrix[1][2] = 0;
    matRotX.matrix[1][3] = 0;

    matRotX.matrix[2][0] = 0;
    matRotX.matrix[2][1] = 0;
    matRotX.matrix[2][2] = 0;
    matRotX.matrix[2][3] = 0;

    matRotX.matrix[3][0] = 0;
    matRotX.matrix[3][1] = 0;
    matRotX.matrix[3][2] = 0;
    matRotZ.matrix[3][3] = 0;

    // Rotation Z
    matRotZ.matrix[0][0] = cosf(fTheta);
    matRotZ.matrix[0][1] = sinf(fTheta);
    matRotZ.matrix[1][0] = -sinf(fTheta);
    matRotZ.matrix[1][1] = cosf(fTheta);
    matRotZ.matrix[2][2] = 1;
    matRotZ.matrix[3][3] = 1;

    // Rotation X
    matRotX.matrix[0][0] = 1;
    matRotX.matrix[1][1] = cosf(fTheta * 0.5f);
    matRotX.matrix[1][2] = sinf(fTheta * 0.5f);
    matRotX.matrix[2][1] = -sinf(fTheta * 0.5f);
    matRotX.matrix[2][2] = cosf(fTheta * 0.5f);
    matRotX.matrix[3][3] = 1;

    //drow triangles
    int size = 12;
    for (int i = 0; i < size; i++)
    {
        triangle_t origin, triangleProj, triangleTranslated, triRotatedZ, triRotatedZX;;
        origin = cube.triangle[i];

        // Rotate in Z-Axis
        multiply_matrix_vector(&origin.point[0], &triRotatedZ.point[0], &matRotZ);
        multiply_matrix_vector(&origin.point[1], &triRotatedZ.point[1], &matRotZ);
        multiply_matrix_vector(&origin.point[2], &triRotatedZ.point[2], &matRotZ);

        // Rotate in X-Axis
        multiply_matrix_vector(&triRotatedZ.point[0], &triRotatedZX.point[0], &matRotX);
        multiply_matrix_vector(&triRotatedZ.point[1], &triRotatedZX.point[1], &matRotX);
        multiply_matrix_vector(&triRotatedZ.point[2], &triRotatedZX.point[2], &matRotX);

        // Offset into the screen
        triangleTranslated = triRotatedZX;
        triangleTranslated.point[0].z = triRotatedZX.point[0].z + 3.0f;
        triangleTranslated.point[1].z = triRotatedZX.point[1].z + 3.0f;
        triangleTranslated.point[2].z = triRotatedZX.point[2].z + 3.0f;

        // Projection
        multiply_matrix_vector(&triangleTranslated.point[0], &triangleProj.point[0], &mat_proj);
        multiply_matrix_vector(&triangleTranslated.point[1], &triangleProj.point[1], &mat_proj);
        multiply_matrix_vector(&triangleTranslated.point[2], &triangleProj.point[2], &mat_proj);

        // Scale into view
        triangleProj.point[0].x += 1.0f; triangleProj.point[0].y += 1.0f;
        triangleProj.point[1].x += 1.0f; triangleProj.point[1].y += 1.0f;
        triangleProj.point[2].x += 1.0f; triangleProj.point[2].y += 1.0f;

        triangleProj.point[0].x *= 0.5f * (float)screen_width;
        triangleProj.point[0].y *= 0.5f * (float)screen_height;
        triangleProj.point[1].x *= 0.5f * (float)screen_width;
        triangleProj.point[1].y *= 0.5f * (float)screen_height;
        triangleProj.point[2].x *= 0.5f * (float)screen_width;
        triangleProj.point[2].y *= 0.5f * (float)screen_height;

        // Rasterize triangle
		DrawTriangle(renderer, 
                     (int) triangleProj.point[0].x, (int) triangleProj.point[0].y,
				     (int) triangleProj.point[1].x, (int) triangleProj.point[1].y,
				     (int) triangleProj.point[2].x, (int) triangleProj.point[2].y
                    );


    } 
        
    





}