/*
 * File: render.c
 * Author: ylyamin
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <SDL3/SDL.h>
#include <sdl_backend.h>
#include <algebra.h>
#include <model_loader.h>

mesh_t model;
mat4_t mat_proj, matRotZ, matRotX;

void render_init(int screen_width,int screen_height)
{
    load_obj_model("C:/hobby/share/render/models/VideoShip.obj", &model);
    //load_cube_model(&model);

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
	mat_proj.matrix[3][2] = (-fFar * fNear) / (fFar - fNear),
    mat_proj.matrix[2][3] = 1.0f,
    mat_proj.matrix[3][3] = 0.0f,
 
    printf("Render init complite\n\r");
}

triangle_t origin, triangleProj, triangleTranslated, triRotatedZ, triRotatedZX;
vec3_t camera;

int comp (const void * elem1, const void * elem2);

void render_update(SDL_Renderer *renderer, int screen_width, int screen_height, int elapsed_time_ms)
{
    memset(&camera, 0, sizeof(camera.x) * 4);

	// Set up rotation matrices
    float fTheta = 0.001f * elapsed_time_ms;

    memset(matRotZ.matrix, 0, sizeof(matRotZ.matrix[0][0]) * 4 * 4);
    memset(matRotX.matrix, 0, sizeof(matRotX.matrix[0][0]) * 4 * 4);

    // Rotation Z
    matRotZ.matrix[0][0] = cosf(fTheta);
    matRotZ.matrix[0][1] = sinf(fTheta);
    matRotZ.matrix[1][0] = -sinf(fTheta);
    matRotZ.matrix[1][1] = cosf(fTheta);
    matRotZ.matrix[2][2] = 1.0f;
    matRotZ.matrix[3][3] = 1.0f;

    // Rotation X
    matRotX.matrix[0][0] = 1.0f;
    matRotX.matrix[1][1] = cosf(fTheta * 0.5f);
    matRotX.matrix[1][2] = sinf(fTheta * 0.5f);
    matRotX.matrix[2][1] = -sinf(fTheta * 0.5f);
    matRotX.matrix[2][2] = cosf(fTheta * 0.5f);
    matRotX.matrix[3][3] = 1.0f;

	// Store triangles for rastering later
	triangle_t vecTrianglesToRaster[MODEL_TRI_COUNT];

    //drow triangles
    for (int i = 0; i < MODEL_TRI_COUNT; i++) //TODO: change size
    {
        origin = model.triangle[i];

        // Rotate in Z-Axis
        triRotatedZ.point[0] = matrix_multiply_vector(&matRotZ, &origin.point[0]);
        triRotatedZ.point[1] = matrix_multiply_vector(&matRotZ, &origin.point[1]);
        triRotatedZ.point[2] = matrix_multiply_vector(&matRotZ, &origin.point[2]);
        triRotatedZ.color = origin.color;

        // Rotate in X-Axis
        triRotatedZX.point[0] = matrix_multiply_vector(&matRotX, &triRotatedZ.point[0]);
        triRotatedZX.point[1] = matrix_multiply_vector(&matRotX, &triRotatedZ.point[1]);
        triRotatedZX.point[2] = matrix_multiply_vector(&matRotX, &triRotatedZ.point[2]);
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
            vec3_t light_direction = { 0.0f, 0.0f, -1.0f, 1.0f };
            float l = sqrtf(light_direction.x*light_direction.x + light_direction.y*light_direction.y + light_direction.z*light_direction.z);
            light_direction.x /= l; light_direction.y /= l; light_direction.z /= l;

            // How similar is normal to light direction
            dp = normal.x * light_direction.x + normal.y * light_direction.y + normal.z * light_direction.z;

            // Projection
            triangleProj.point[0] = matrix_multiply_vector(&mat_proj, &triangleTranslated.point[0]);
            triangleProj.point[1] = matrix_multiply_vector(&mat_proj, &triangleTranslated.point[1]);
            triangleProj.point[2] = matrix_multiply_vector(&mat_proj, &triangleTranslated.point[2]);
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