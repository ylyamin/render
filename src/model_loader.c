
#include <stdio.h>
#include <string.h>
#include <regex.h>

#include <algebra.h>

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

int load_obj_model(char *file_name, mesh_t *input_model)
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
            vertex[i] = (vec3_t){0.0f , 0.0f, 0.0f, 1.0f};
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

int load_cube_model(mesh_t *input_model)
{
    *input_model = (mesh_t){ 
        (triangle_t) 
        //SOUTH
        { 0.0f, 0.0f, 0.0f, 1.0f,    0.0f, 1.0f, 0.0f, 1.0f,    1.0f, 1.0f, 0.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        { 0.0f, 0.0f, 0.0f, 1.0f,    1.0f, 1.0f, 0.0f, 1.0f,    1.0f, 0.0f, 0.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        // EAST                                                 
        { 1.0f, 0.0f, 0.0f, 1.0f,    1.0f, 1.0f, 0.0f, 1.0f,    1.0f, 1.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        { 1.0f, 0.0f, 0.0f, 1.0f,    1.0f, 1.0f, 1.0f, 1.0f,    1.0f, 0.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        // NORTH                                                
        { 1.0f, 0.0f, 1.0f, 1.0f,    1.0f, 1.0f, 1.0f, 1.0f,    0.0f, 1.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        { 1.0f, 0.0f, 1.0f, 1.0f,    0.0f, 1.0f, 1.0f, 1.0f,    0.0f, 0.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        // WEST                                              
        { 0.0f, 0.0f, 1.0f, 1.0f,    0.0f, 1.0f, 1.0f, 1.0f,    0.0f, 1.0f, 0.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        { 0.0f, 0.0f, 1.0f, 1.0f,    0.0f, 1.0f, 0.0f, 1.0f,    0.0f, 0.0f, 0.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        // TOP                                                  
        { 0.0f, 1.0f, 0.0f, 1.0f,    0.0f, 1.0f, 1.0f, 1.0f,    1.0f, 1.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        { 0.0f, 1.0f, 0.0f, 1.0f,    1.0f, 1.0f, 1.0f, 1.0f,    1.0f, 1.0f, 0.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        // BOTTOM                                              
        { 1.0f, 0.0f, 1.0f, 1.0f,    0.0f, 0.0f, 1.0f, 1.0f,    0.0f, 0.0f, 0.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
        { 1.0f, 0.0f, 1.0f, 1.0f,    0.0f, 0.0f, 0.0f, 1.0f,    1.0f, 0.0f, 0.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f},
    };  

    return 1;
}
