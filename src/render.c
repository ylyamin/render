/*
 * File: render.c
 * Author: ylyamin
 */
#include <SDL3/SDL.h>
#include <sdl_backend.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MODEL_TRI_COUNT 105

typedef struct
{
    float x, y, z;
} vec3_t;

typedef struct
{
    float r, g, b, a;
} color_t;

typedef struct
{
    vec3_t  point[3];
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


mesh_t model;
mat4_t mat_proj, matRotZ, matRotX;

#include <string.h>
#include <regex.h>

int extract_string_from_obj(char *string, char *regex_pattern)
{
    regex_t regex;
    regmatch_t match;

    // Compile the regular expression
    if (regcomp(&regex, regex_pattern, REG_EXTENDED) != 0) {
        printf("Could not compile regex\n");
    }

    if (regexec(&regex, string, 1, &match, 0) == 0) {
        // A match was found
        int start = match.rm_so;
        int end = match.rm_eo;
        int length = end - start;

        if (string != NULL) {
            strncpy(string, string + start + 2, length);
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}


int load_obj(char *file_name, mesh_t *input_model)
{
    FILE *fp = fopen(file_name,"r");

    if(fp == NULL) {
        printf("Not able to open file\n\r");
        return 0;
    }

    int i=1,j=0,a,b,c;
    char string[200];
    vec3_t vertex[200]; //TODO: change to chunks load

    while(fgets(string, sizeof(string), fp)) 
    {
        if(extract_string_from_obj( string, "^[?:v][ ][-]?(\\d*\\.\\d+)[ ][-]?(\\d*\\.\\d+)[ ][-]?(\\d*\\.\\d+)")){
            sscanf(string, "%f %f %f", &vertex[i].x, &vertex[i].y, &vertex[i].z);
            i++;
        }

        if(extract_string_from_obj( string, "^[?:f][ ][-]?(\\d*)[ ][-]?(\\d*)[ ][-]?(\\d*)")){
            sscanf(string, "%d %d %d", &a, &b, &c);
            input_model->triangle[j].point[0] = vertex[a];
            input_model->triangle[j].point[1] = vertex[b];
            input_model->triangle[j].point[2] = vertex[c];
            input_model->triangle[j].color = (color_t){1.0f , 1.0f, 1.0f, 1.0f};
            j++;
        }
    }

    if(j){
        return 1;
    }else{
        return 0;
    }
}

void render_init(int screen_width,int screen_height)
{

    load_obj("C:/hobby/share/render/models/VideoShip.obj", &model);

    // cube model
/*     
    model = (mesh_t){ 
        (triangle_t) 
        //SOUTH
        { 0.0f, 0.0f, 0.0f,    0.0f, 1.0f, 0.0f,    1.0f, 1.0f, 0.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        { 0.0f, 0.0f, 0.0f,    1.0f, 1.0f, 0.0f,    1.0f, 0.0f, 0.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        // EAST                                                    
        { 1.0f, 0.0f, 0.0f,    1.0f, 1.0f, 0.0f,    1.0f, 1.0f, 1.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        { 1.0f, 0.0f, 0.0f,    1.0f, 1.0f, 1.0f,    1.0f, 0.0f, 1.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        // NORTH                                                   
        { 1.0f, 0.0f, 1.0f,    1.0f, 1.0f, 1.0f,    0.0f, 1.0f, 1.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        { 1.0f, 0.0f, 1.0f,    0.0f, 1.0f, 1.0f,    0.0f, 0.0f, 1.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        // WEST                                                    
        { 0.0f, 0.0f, 1.0f,    0.0f, 1.0f, 1.0f,    0.0f, 1.0f, 0.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        { 0.0f, 0.0f, 1.0f,    0.0f, 1.0f, 0.0f,    0.0f, 0.0f, 0.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        // TOP                                                     
        { 0.0f, 1.0f, 0.0f,    0.0f, 1.0f, 1.0f,    1.0f, 1.0f, 1.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        { 0.0f, 1.0f, 0.0f,    1.0f, 1.0f, 1.0f,    1.0f, 1.0f, 0.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        // BOTTOM                                                  
        { 1.0f, 0.0f, 1.0f,    0.0f, 0.0f, 1.0f,    0.0f, 0.0f, 0.0f,   1.0f, 1.0f, 1.0f, 1.0f},
        { 1.0f, 0.0f, 1.0f,    0.0f, 0.0f, 0.0f,    1.0f, 0.0f, 0.0f,   1.0f, 1.0f, 1.0f, 1.0f},
    }; 
*/

    //Projection matrix
    float fNear = 0.1f;
	float fFar = 1000.0f;
	float fFov = 90.0f;
	float fAspectRatio = (float) screen_height / (float) screen_width;
	float fFovRad = 1.0f / tanf(fFov * 0.5f / 180.0f * 3.14159f);

    memset(mat_proj.matrix, 0, sizeof(mat_proj.matrix[0][0]) * 4 * 4);

    mat_proj.matrix[0][0] = fAspectRatio * fFovRad,
	mat_proj.matrix[1][1] = fFovRad,
	mat_proj.matrix[2][2] = fFar / (fFar - fNear),
	mat_proj.matrix[2][3] = 1.0f,
	mat_proj.matrix[3][2] = (-fFar * fNear) / (fFar - fNear),
 
    printf("render init complite\n\r");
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

triangle_t origin, triangleProj, triangleTranslated, triRotatedZ, triRotatedZX;
vec3_t camera;

int comp (const void * elem1, const void * elem2);

void render_update(SDL_Renderer *renderer, int screen_width, int screen_height, int elapsed_time_ms)
{
    memset(&camera, 0, sizeof(camera.x) * 3);

	// Set up rotation matrices
    float fTheta = 0.001f * elapsed_time_ms;

    memset(matRotZ.matrix, 0, sizeof(matRotZ.matrix[0][0]) * 4 * 4);
    memset(matRotX.matrix, 0, sizeof(matRotX.matrix[0][0]) * 4 * 4);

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

	// Store triangles for rastering later
	triangle_t vecTrianglesToRaster[MODEL_TRI_COUNT];

    //drow triangles
    for (int i = 0; i < MODEL_TRI_COUNT; i++) //TODO: change size
    {
        origin = model.triangle[i];

        // Rotate in Z-Axis
        multiply_matrix_vector(&origin.point[0], &triRotatedZ.point[0], &matRotZ);
        multiply_matrix_vector(&origin.point[1], &triRotatedZ.point[1], &matRotZ);
        multiply_matrix_vector(&origin.point[2], &triRotatedZ.point[2], &matRotZ);
        triRotatedZ.color = origin.color;

        // Rotate in X-Axis
        multiply_matrix_vector(&triRotatedZ.point[0], &triRotatedZX.point[0], &matRotX);
        multiply_matrix_vector(&triRotatedZ.point[1], &triRotatedZX.point[1], &matRotX);
        multiply_matrix_vector(&triRotatedZ.point[2], &triRotatedZX.point[2], &matRotX);
        triRotatedZX.color = triRotatedZ.color;

        // Offset into the screen
        triangleTranslated = triRotatedZX;
        triangleTranslated.point[0].z = triRotatedZX.point[0].z + 8.0f;
        triangleTranslated.point[1].z = triRotatedZX.point[1].z + 8.0f;
        triangleTranslated.point[2].z = triRotatedZX.point[2].z + 8.0f;

		// Use Cross-Product to get surface normal
		vec3_t normal, line1, line2;
		line1.x = triangleTranslated.point[1].x - triangleTranslated.point[0].x;
        line1.y = triangleTranslated.point[1].y - triangleTranslated.point[0].y;
        line1.z = triangleTranslated.point[1].z - triangleTranslated.point[0].z;

        line2.x = triangleTranslated.point[2].x - triangleTranslated.point[0].x;
        line2.y = triangleTranslated.point[2].y - triangleTranslated.point[0].y;
        line2.z = triangleTranslated.point[2].z - triangleTranslated.point[0].z;

        normal.x = line1.y * line2.z - line1.z * line2.y;
        normal.y = line1.z * line2.x - line1.x * line2.z;
        normal.z = line1.x * line2.y - line1.y * line2.x;

        // It's normally normal to normalise the normal
        float l = sqrtf(normal.x*normal.x + normal.y*normal.y + normal.z*normal.z);
        normal.x /= l; normal.y /= l; normal.z /= l; //TODO: draw normals

        float dp;

		if( normal.x * (triangleTranslated.point[0].x - camera.x) + 
		    normal.y * (triangleTranslated.point[0].y - camera.y) +
		    normal.z * (triangleTranslated.point[0].z - camera.z) < 0.0f)
        {

            // Illumination
            vec3_t light_direction = { 0.0f, 0.0f, -1.0f };
            float l = sqrtf(light_direction.x*light_direction.x + light_direction.y*light_direction.y + light_direction.z*light_direction.z);
            light_direction.x /= l; light_direction.y /= l; light_direction.z /= l;

            // How similar is normal to light direction
            dp = normal.x * light_direction.x + normal.y * light_direction.y + normal.z * light_direction.z;

            // Projection
            multiply_matrix_vector(&triangleTranslated.point[0], &triangleProj.point[0], &mat_proj);
            multiply_matrix_vector(&triangleTranslated.point[1], &triangleProj.point[1], &mat_proj);
            multiply_matrix_vector(&triangleTranslated.point[2], &triangleProj.point[2], &mat_proj);
            triangleProj.color = triangleTranslated.color;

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
        }
        // Rasterize triangle
        triangleProj.color.r = dp;
        triangleProj.color.g = dp;
        triangleProj.color.b = dp;

        vecTrianglesToRaster[i] = triangleProj;
    } 

	// Sort triangles from back to front
    qsort(vecTrianglesToRaster, MODEL_TRI_COUNT, sizeof(triangle_t), comp);

    // Rasterize triangle
    for (int i = 0; i < MODEL_TRI_COUNT; i++) //TODO: change size
    {
        FillTriangle(renderer, 
                    (int) vecTrianglesToRaster[i].point[0].x, (int) vecTrianglesToRaster[i].point[0].y,
                    (int) vecTrianglesToRaster[i].point[1].x, (int) vecTrianglesToRaster[i].point[1].y,
                    (int) vecTrianglesToRaster[i].point[2].x, (int) vecTrianglesToRaster[i].point[2].y,
                    (SDL_FColor) {.r = vecTrianglesToRaster[i].color.r, .g = vecTrianglesToRaster[i].color.g, .b = vecTrianglesToRaster[i].color.b, .a = vecTrianglesToRaster[i].color.a}
                );

/*   	    DrawTriangle(renderer, 
                    (int) vecTrianglesToRaster[i].point[0].x, (int) vecTrianglesToRaster[i].point[0].y,
                    (int) vecTrianglesToRaster[i].point[1].x, (int) vecTrianglesToRaster[i].point[1].y,
                    (int) vecTrianglesToRaster[i].point[2].x, (int) vecTrianglesToRaster[i].point[2].y,
                    (SDL_FColor) {.r = 0.0f, .g = 0.0f, .b = 0.0f, .a = 0.0f}
                );   */
    }
}

int comp (const void * elem1, const void * elem2) 
{
    const triangle_t *f = (const triangle_t*) elem1;
    const triangle_t *s = (const triangle_t*) elem2;

    float z1 = (f->point[0].z + f->point[1].z + f->point[2].z) / 3.0f;
    float z2 = (s->point[0].z + s->point[1].z + s->point[2].z) / 3.0f;

    return z1 < z2;
}