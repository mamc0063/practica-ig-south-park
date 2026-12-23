//
// Created by USUARIO on 16/11/2025.
//

#ifndef PR2B_IGVCILINDRO_H
#define PR2B_IGVCILINDRO_H
#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/glut.h>
#endif

#include <vector>
#include <cmath>
#include "Mallas.h"

class igvCilindro : public Mallas{
private:
    std::vector<GLfloat> vertices;
    std::vector<GLfloat> normales;
    std::vector<GLuint> indices;

    GLuint numVertices;
    GLuint numTriangulos;

    float radiobase;
    float radiotapa;
    float altura;
    int divisiones_u;
    int divisiones_v;

    bool usarNormales;
    bool modoGouraud;

    void generarVertices();
    void generarIndices();

public:
    igvCilindro(float rb = 1.0f,float rt=1.0f ,float a = 1.0f, int divU = 20, int divV = 10);
    ~igvCilindro() = default;

    void visualizar(bool modoSeleccion = false)override;

    void cambiarNormales() { usarNormales = !usarNormales; }
    void cambiarVisualizacion() { modoGouraud = !modoGouraud; }

    GLuint getNumVertices() const { return numVertices; }
    GLuint getNumTriangulos() const { return numTriangulos; }
};

#endif //PR2B_IGVCILINDRO_H