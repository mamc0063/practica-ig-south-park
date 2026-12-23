//
// Created by albat on 28/11/2025.
//

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include "igvToroide.h"

igvToroide::igvToroide() {
}

igvToroide::igvToroide(float radioMenor, float radioMayor, int meridianos, int paralelos) {
    if (meridianos < 3) meridianos = 3;
    if (paralelos < 3) paralelos = 3;


    numerovertices = meridianos * paralelos;

    v_vertices = new float[numerovertices * 3];


    normales = new float[numerovertices * 3];


    int idx = 0;


    for (int i = 0; i < paralelos; ++i) {
        float u = (float) i / (float) paralelos * 2.0f * (float) M_PI;
        float cosU = std::cos(u);
        float sinU = std::sin(u);


        for (int j = 0; j < meridianos; ++j) {
            float v = (float) j / (float) meridianos * 2.0f * (float) M_PI;
            float cosV = std::cos(v);
            float sinV = std::sin(v);


            float x = (radioMayor + radioMenor * cosV) * cosU;
            float y = radioMenor * sinV;
            float z = (radioMayor + radioMenor * cosV) * sinU;

            v_vertices[idx * 3 + 0] = x;
            v_vertices[idx * 3 + 1] = y;
            v_vertices[idx * 3 + 2] = z;


            float nx = cosV * cosU;
            float ny = sinV;
            float nz = cosV * sinU;


            float longitud = std::sqrt(nx * nx + ny * ny + nz * nz);
            if (longitud > 0.0001f) {
                normales[idx * 3 + 0] = nx / longitud;
                normales[idx * 3 + 1] = ny / longitud;
                normales[idx * 3 + 2] = nz / longitud;
            } else {
                normales[idx * 3 + 0] = 0.0f;
                normales[idx * 3 + 1] = 1.0f;
                normales[idx * 3 + 2] = 0.0f;
            }

            idx++;
        }
    }


    numeroTriangulos = meridianos * paralelos * 2;
    v_triangulos = new unsigned int[numeroTriangulos * 3];

    int t = 0;


    for (int i = 0; i < paralelos; ++i) {
        for (int j = 0; j < meridianos; ++j) {
            unsigned int i0 = i * meridianos + j;
            unsigned int i1 = i * meridianos + ((j + 1) % meridianos);
            unsigned int i2 = ((i + 1) % paralelos) * meridianos + ((j + 1) % meridianos);
            unsigned int i3 = ((i + 1) % paralelos) * meridianos + j;

            v_triangulos[t++] = i0;
            v_triangulos[t++] = i1;
            v_triangulos[t++] = i3;

            v_triangulos[t++] = i1;
            v_triangulos[t++] = i2;
            v_triangulos[t++] = i3;
        }
    }


    gouraud = true;
    usarNormales = true;
}

igvToroide::~igvToroide() {
}
