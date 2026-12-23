#include "igvCilindro.h"
#include <cmath>
#include <iostream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

igvCilindro::igvCilindro(float rb,float rt, float a, int divU, int divV)
    : radiobase(rb),radiotapa(rt), altura(a), divisiones_u(divU), divisiones_v(divV),
      usarNormales(true), modoGouraud(true) {

    if (divisiones_u < 3) divisiones_u = 3;
    if (divisiones_v < 1) divisiones_v = 1;

    generarVertices();
    generarIndices();

}

void igvCilindro::generarVertices() {
    vertices.clear();
    normales.clear();

    for (int v = 0; v <= divisiones_v; v++) {
        float altura_actual = (float)v / divisiones_v * altura - altura / 2.0f;

        float t = (float)v/divisiones_v;
        float radioactual = radiobase + t * (radiotapa - radiobase);
        for (int u = 0; u <= divisiones_u; u++) {
            float angulo = 2.0f * M_PI * u / divisiones_u;

            float x = radioactual * cos(angulo);
            float y = altura_actual;
            float z = radioactual* sin(angulo);

            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
            normales.push_back(cos(angulo));
            normales.push_back(0.0f);
            normales.push_back(sin(angulo));
        }
    }

    numVertices = vertices.size() / 3;
}

void igvCilindro::generarIndices() {
    indices.clear();

    int vertices_por_fila = divisiones_u + 1;

    for (int v = 0; v < divisiones_v; v++) {
        for (int u = 0; u < divisiones_u; u++) {
            GLuint a = v * vertices_por_fila + u;
            GLuint b = a+1;
            GLuint c = (v + 1) * vertices_por_fila +u ;
            GLuint d = c+1;

            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(c);

            indices.push_back(c);
            indices.push_back(b);
            indices.push_back(d);
        }
    }

    numTriangulos = indices.size() / 3;
}



void igvCilindro::visualizar(bool modoSeleccion) {
    if (!modoSeleccion) {
        glEnable(GL_NORMALIZE);
        if (modoGouraud) {
            glShadeModel(GL_SMOOTH);
        } else {
            glShadeModel(GL_FLAT);
        }
    }

    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices.data());

    if (usarNormales && !modoSeleccion && !normales.empty()) {
        glEnableClientState(GL_NORMAL_ARRAY);
        glNormalPointer(GL_FLOAT, 0, normales.data());
    }

    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, indices.data());

    glDisableClientState(GL_VERTEX_ARRAY);
    if (usarNormales && !modoSeleccion && !normales.empty()) {
        glDisableClientState(GL_NORMAL_ARRAY);
    }
}