//
// Created by miguel on 05/11/2025.
//

#include "Mallas.h"
#include <cstdlib>
#include <stdio.h>
#include <math.h>
#include <complex>

Mallas::Mallas(long int nvertices, float *_vertices, long int ntriangulos,
               unsigned int *_triangulos) : numeroTriangulos(ntriangulos), numerovertices(nvertices) {
    numerovertices = nvertices;

    v_vertices = new float[numerovertices * 3];

    for (long int i = 0; i < (numerovertices * 3); i++) {
        v_vertices[i] = _vertices[i];
    }

    normales = nullptr;

    numeroTriangulos = ntriangulos;

    v_triangulos = new unsigned int[numeroTriangulos * 3];

    for (long int i = 0; i < (numeroTriangulos * 3); i++) {
        v_triangulos[i] = _triangulos[i];
    }

    gouraud = false;
    usarNormales = true;
}


/**
 * Destructor
 *
 */
Mallas::~Mallas() {
    if (v_vertices) {
        delete []v_vertices;
        v_vertices = nullptr;
    }
    if (normales) {
        delete []normales;
        normales = nullptr;
    }
    if (v_triangulos) {
        delete []v_triangulos;
        v_triangulos = nullptr;
    }
}

/**
 * Metodo para visualizar la malla de triangulos
 *
 *
 */
void Mallas::visualizar(bool modoseleccion) {
    if (gouraud) {
        glShadeModel(GL_SMOOTH);
    } else {
        glShadeModel(GL_FLAT);
    }

    glEnable(GL_NORMALIZE);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3,GL_FLOAT, 0, v_vertices);

    if (usarNormales && normales != nullptr) {
        glEnableClientState(GL_NORMAL_ARRAY);
        glNormalPointer(GL_FLOAT, 0, normales);
    }
    glDrawElements(GL_TRIANGLES, numeroTriangulos * 3,GL_UNSIGNED_INT, v_triangulos);
    glDisableClientState(GL_VERTEX_ARRAY);
    if (usarNormales && normales != nullptr) {
        glDisableClientState(GL_NORMAL_ARRAY);
    }
}


void Mallas::calcularNormalesVertices() {
    if (!normales) {
        normales = new float[numerovertices * 3];
    }
    for (long int i = 0; i < numerovertices * 3; i++) {
        normales[i] = 0.0f;
    }
    for (long int t = 0; t < numeroTriangulos; t++) {
        unsigned int i0 = v_triangulos[t * 3 + 0];
        unsigned int i1 = v_triangulos[t * 3 + 1];
        unsigned int i2 = v_triangulos[t * 3 + 2];
        float v1x = v_vertices[i1 * 3 + 0] - v_vertices[i0 * 3 + 0];
        float v1y = v_vertices[i1 * 3 + 1] - v_vertices[i0 * 3 + 1];
        float v1z = v_vertices[i1 * 3 + 2] - v_vertices[i0 * 3 + 2];
        float v2x = v_vertices[i2 * 3 + 0] - v_vertices[i0 * 3 + 0];
        float v2y = v_vertices[i2 * 3 + 1] - v_vertices[i0 * 3 + 1];
        float v2z = v_vertices[i2 * 3 + 2] - v_vertices[i0 * 3 + 2];
        float nx = v1y * v2z - v1z * v2y;
        float ny = v1z * v2x - v1x * v2z;
        float nz = v1x * v2y - v1y * v2x;
        normales[i0 * 3 + 0] += nx;
        normales[i0 * 3 + 1] += ny;
        normales[i0 * 3 + 2] += nz;
        normales[i1 * 3 + 0] += nx;
        normales[i1 * 3 + 1] += ny;
        normales[i1 * 3 + 2] += nz;
        normales[i2 * 3 + 0] += nx;
        normales[i2 * 3 + 1] += ny;
        normales[i2 * 3 + 2] += nz;
    }
    for (long int v = 0; v < numerovertices; v++) {
        float nx = normales[v * 3 + 0];
        float ny = normales[v * 3 + 1];
        float nz = normales[v * 3 + 2];
        float longitud = std::sqrt(nx * nx + ny * ny + nz * nz);
        if (longitud > 0.0f) {
            normales[v * 3 + 0] = nx / longitud;
            normales[v * 3 + 1] = ny / longitud;
            normales[v * 3 + 2] = nz / longitud;
        }
    }
}
