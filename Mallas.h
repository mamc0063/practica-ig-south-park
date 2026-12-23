//
// Created by albat on 05/11/2025.
//

#ifndef PR2B_DICCIONARIOMALLAS_H
#define PR2B_DICCIONARIOMALLAS_H

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else

#include <GL/glut.h>

#endif   // defined(__APPLE__) && defined(__MACH__)

#include "string"

/**
 * Contenedor de todas las primitivas que utilizaremos para
 * crear nuestra figura a través de mallas
 */
class Mallas {
protected:
    long int numerovertices = 0; //vertices de la malla
    float *v_vertices = nullptr; //Array con las vertices*3 coordenadas de los vertices
    float *normales = nullptr;

    long int numeroTriangulos = 0; ///< N�mero de tri�ngulos de la malla de tri�ngulos
    unsigned int *v_triangulos = nullptr;
    ///< Array con los (num_triangulos * 3) �ndices a los v�rtices de cada tri�ngulo
    bool usarNormales;
    bool gouraud; // brillo
    void calcularNormalesVertices();

public:
    Mallas() = default;

    Mallas(long int nvertices, float *_vertices, long int ntriangulos, unsigned int *_triangulos);

    ~Mallas();


    virtual void visualizar(bool modoSeleccion = false);

    void cambiarNormales() { usarNormales = !usarNormales; }
    void cambiarVisualizacion() { gouraud = !gouraud; }
};


#endif //PR2B_DICCIONARIOMALLAS_H
