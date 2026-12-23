//
// Created by USUARIO on 16/11/2025.
//

#ifndef PR2B_IGVMUNECOARTICULADO_H
#define PR2B_IGVMUNECOARTICULADO_H


#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/glut.h>
#endif

#include "Mallas.h"


class igvMunecoArticulado {
private:
    Mallas* cabeza;
    Mallas* gorro;
    Mallas* pompon;
    Mallas* torofilo;
    Mallas* ojo;
    Mallas* pupila;
    Mallas* cuello;
    Mallas* torso;
    Mallas* hombroi;
    Mallas* hombrod;
    Mallas* brazo;
    Mallas* mano;
    Mallas* piernas;
    Mallas* pie;

    float anguloCabeza = 0.0f;
    float anguloInclinacionCabeza = 0.0f;
    float anguloBrazoDerecho = 0.0f;
    float anguloBrazoIzquierdo = 0.0f;
    float anguloRotacionCuerpo = 0.0f;
    float anguloCodeIzquierdo = 0.0f;
    float anguloCodeDerecho = 0.0f;
    float alturaCuerpo = 0.0f;
    float anguloCuerpo=0.0f;


    void crearprimitivas();
    void establecerMaterial(const GLfloat* color);
    void dibujarCabeza();
    void dibujarCuerpo();
    void dibujarBrazoIzquierdo();
    void dibujarBrazoDerecho();

public:
    igvMunecoArticulado();
    ~igvMunecoArticulado();

    void visualizar();
    void visualizarConColoresSeleccion();

    void cambiarNormalesMuneco();
    void cambiarModoSombreadoMuneco();


    void rotarcabeza(float incremento);
    void rotarbrazoderecho(float incremento);
    void rotarbrazoizquierdo(float incremento);
    void resetearPose();

    void setAngulocabeza(float angulo) { anguloCabeza = angulo; }
    void setAnguloBrazod(float angulo) { anguloBrazoDerecho = angulo; }
    void setAnguloBrazoi(float angulo) { anguloBrazoIzquierdo = angulo; }

    float getAnguloCabeza() const { return anguloCabeza; }
    float getAnguloBrazoDerecho() const { return anguloBrazoDerecho; }
    float getAnguloBrazoIzquierdo() const { return anguloBrazoIzquierdo; }
};

#endif //PR2B_IGVMUNECOARTICULADO_H