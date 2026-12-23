#include "igvMunecoArticulado.h"
#include <cmath>
#include <algorithm>
#include "igvCilindro.h"
#include "igvEsfera.h"
#include "igvToroide.h"

igvMunecoArticulado::igvMunecoArticulado() {
    anguloBrazoDerecho=0.0f;
    anguloBrazoIzquierdo=0.0f;
    anguloCabeza=0.0f;
    anguloRotacionCuerpo=0.0f;

    crearprimitivas();
}

void igvMunecoArticulado::establecerMaterial(const GLfloat* color) {
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color);
    glColor3fv(color);
}

void igvMunecoArticulado::crearprimitivas() {

    // CABEZA Y CARA
    cabeza = new igvEsfera(0.8, 10, 10);
    gorro = new igvEsfera(0.7f, 20, 20);
    pompon = new igvEsfera(0.2f, 20, 20);
    torofilo = new igvToroide(0.4f, 0.4f, 20, 20);

    // OJOS Y PUPILAS
    ojo = new igvEsfera(0.25f, 20, 20);
    pupila = new igvEsfera(0.04f, 15, 15);

    // CUERPO
    cuello = new igvToroide(0.3f, 0.3f, 20, 20);
    torso = new igvCilindro(0.5f, 0.6f, 0.8f, 20, 10);

    // BRAZOS
    hombroi = new igvEsfera(0.2f, 20, 20);
    hombrod=new igvEsfera(0.2f, 20, 20);
    brazo = new igvCilindro(0.18f, 0.12f, 0.5f, 20, 10);
    mano = new igvEsfera(0.15f, 20, 20);

    // PIERNAS
    piernas = new igvCilindro(0.6f,0.6f, 0.4f, 20, 10);
    pie = new igvCilindro(0.6f, 0.7f, 0.15f, 20, 10);

}


void igvMunecoArticulado::dibujarCabeza() {
    glPushMatrix();
    {

        glRotatef(anguloCabeza, 0.0f, 1.0f, 0.0f);
        glRotatef(anguloInclinacionCabeza, 1.0f, 0.0f, 0.0f);

        // Cara
        GLfloat piel[] = {1.0f, 0.85f, 0.7f, 1.0f};
        establecerMaterial(piel);
        glPushMatrix();
        glTranslatef(0.0f, 1.5f, 0.0f);
        cabeza->visualizar();
        glPopMatrix();

        // Gorro
        GLfloat colorgorro[] = {0.3f, 0.4f, 1.8f, 1.0f};
        establecerMaterial(colorgorro);
        glPushMatrix();
        glTranslatef(0.0f, 1.8f, 0.0f);
        gorro->visualizar();
        glPopMatrix();

        // Pompón rojo del gorro
        GLfloat colorcomplementos[] = {1.0f, 0.0f, 0.0f, 1.0f};
        establecerMaterial(colorcomplementos);
        glPushMatrix();
        glTranslatef(0.0f, 2.6f, 0.0f);
        pompon->visualizar();
        glPopMatrix();

        // Borde del gorro
        establecerMaterial(colorcomplementos);
        glPushMatrix();
        glTranslatef(0.0f, 1.8f, 0.0f);
        glScalef(1.0f, 0.5f, 1.0f);
        torofilo->visualizar();
        glPopMatrix();

        // Ojo derecho
        GLfloat colorojos[] = {1.0f, 1.0f, 1.0f, 1.0f};
        establecerMaterial(colorojos);
        glPushMatrix();
        glTranslatef(-0.25f, 1.4f, 0.8f);
        glRotatef(-45, 0, 0, 1.0f);
        glScalef(1.0f, 1.2f, 0.2f);
        ojo->visualizar();
        glPopMatrix();

        // Ojo izquierdo
        glPushMatrix();
        glTranslatef(0.25f, 1.4f, 0.8f);
        glRotatef(45, 0, 0, 1.0f);
        glScalef(1.0f, 1.2f, 0.2f);
        ojo->visualizar();
        glPopMatrix();

        // Pupila derecha
        GLfloat negro[] = {0.0f, 0.0f, 0.0f, 1.0f};
        establecerMaterial(negro);
        glPushMatrix();
        glTranslatef(-0.15f, 1.4f, 0.85f);
        pupila->visualizar();
        glPopMatrix();

        // Pupila izquierda
        glPushMatrix();
        glTranslatef(0.15f, 1.4f, 0.85f);
        pupila->visualizar();
        glPopMatrix();
    }
    glPopMatrix();
}

void igvMunecoArticulado::dibujarCuerpo() {
    glPushMatrix();
    {
        glTranslatef(0.0f, alturaCuerpo, 0.0f);

        GLfloat colorcomplementos[] = {1.0f, 0.0f, 0.0f, 1.0f};
        establecerMaterial(colorcomplementos);
        glPushMatrix();
        glTranslatef(0.0f, 0.8f, 0.0f);
        glScalef(1.0f, 0.4f, 1.0f);
        cuello->visualizar();
        glPopMatrix();

        GLfloat marron[] = {0.5f, 0.4f, 0.3f, 1.0f};
        establecerMaterial(marron);
        glPushMatrix();
        glTranslatef(0.0f, 0.3f, 0.0f);
        glRotatef(180, 1, 0, 0);
        torso->visualizar();
        glPopMatrix();

        GLfloat colorgorro[] = {0.3f, 0.4f, 1.8f, 1.0f};
        establecerMaterial(colorgorro);
        glPushMatrix();
        glTranslatef(0.0f,-0.2f,0.0f);
        glRotatef(180, 1, 0, 0);
        piernas->visualizar();
        glPopMatrix();

        GLfloat negro[] = {0.0f, 0.0f, 0.0f, 1.0f};
        establecerMaterial(negro);
        glPushMatrix();
        glTranslatef(0.0f, -0.4f, 0.0f);
        glRotatef(180, 1, 0, 0);
        pie->visualizar();
        glPopMatrix();

    }
    glPopMatrix();
}

void igvMunecoArticulado::dibujarBrazoIzquierdo() {
    GLfloat marron[] = {0.5f, 0.4f, 0.3f, 1.0f};
    GLfloat colorcomplementos[] = {1.0f, 0.0f, 0.0f, 1.0f};

    glPushMatrix();
    {
        // Posición del hombro derecho
        glTranslatef(0.5f, 0.6f + alturaCuerpo, 0.0f);

        // Rotación del hombro
        glRotatef(anguloBrazoIzquierdo, 1.0f, 0.0f, 0.0f);

        // Hombro
        establecerMaterial(marron);
        hombroi->visualizar();


        glPushMatrix();
        glRotatef(-180, 1, 0, 0);
        glTranslatef(0.02f,0.3f,0.0f);
        brazo->visualizar();
        glPopMatrix();


        // Mano
        establecerMaterial(colorcomplementos);
        glPushMatrix();
        glTranslatef(0.04f,-0.6f,0.0f);
        mano->visualizar();
        glPopMatrix();

        glPopMatrix();
    }
    glPopMatrix();
}

void igvMunecoArticulado::dibujarBrazoDerecho() {
    GLfloat marron[] = {0.5f, 0.4f, 0.3f, 1.0f};
    GLfloat colorcomplementos[] = {1.0f, 0.0f, 0.0f, 1.0f};

    glPushMatrix();
    {
        // Posición del hombro derecho
        glTranslatef(-0.5f, 0.6f + alturaCuerpo, 0.0f);

        // Rotación del hombro
        glRotatef(anguloBrazoDerecho, 1.0f, 0.0f, 0.0f);

        // Hombro
        establecerMaterial(marron);
        hombrod->visualizar();


        glPushMatrix();
        glRotatef(-180, 1, 0, 0);
        glTranslatef(-0.02f,0.3f,0.0f);
        brazo->visualizar();
        glPopMatrix();


        // Mano
        establecerMaterial(colorcomplementos);
        glPushMatrix();
        glTranslatef(-0.04f,-0.6f,0.0f);
        mano->visualizar();
        glPopMatrix();

        glPopMatrix();
    }
    glPopMatrix();

}
void igvMunecoArticulado::visualizar() {
    glPushMatrix();
    dibujarCabeza();
    dibujarCuerpo();
    dibujarBrazoDerecho();
    dibujarBrazoIzquierdo();
    glPopMatrix();
}

void igvMunecoArticulado::cambiarNormalesMuneco() {
    if (cabeza) cabeza->cambiarNormales();
    if (pupila) pupila->cambiarNormales();
    if (ojo)  ojo->cambiarNormales();
    if (gorro )  gorro->cambiarNormales();
    if (torofilo)  torofilo->cambiarNormales();
    if (pompon)  pompon->cambiarNormales();

    if (torso)  torso->cambiarNormales();
    if (mano)  mano->cambiarNormales();
    if (hombroi)  hombroi->cambiarNormales();
    if (hombrod)  hombrod->cambiarNormales();

    if (brazo)  brazo->cambiarNormales();
    if (piernas)  piernas->cambiarNormales();
    if (pie)  pie->cambiarNormales();
}

void igvMunecoArticulado::cambiarModoSombreadoMuneco(){
    if (cabeza) cabeza->cambiarVisualizacion();
    if (pupila) pupila->cambiarVisualizacion();
    if (ojo)  ojo->cambiarVisualizacion();
    if (gorro )  gorro->cambiarVisualizacion();
    if (torofilo)  torofilo->cambiarVisualizacion();
    if (pompon)  pompon->cambiarVisualizacion();

    if (torso)  torso->cambiarVisualizacion();
    if (mano)  mano->cambiarVisualizacion();
    if (hombroi)  hombroi->cambiarVisualizacion();
    if (hombrod)  hombrod->cambiarVisualizacion();
    if (brazo)  brazo->cambiarVisualizacion();
    if (piernas)  piernas->cambiarVisualizacion();
    if (pie)  pie->cambiarVisualizacion();
}

void igvMunecoArticulado::resetearPose() {
    anguloBrazoIzquierdo = 0.0f;
    anguloBrazoDerecho = 0.0f;
    anguloCabeza = 0.0f;
    anguloInclinacionCabeza = 0.0f;
    anguloRotacionCuerpo = 0.0f;
}

void igvMunecoArticulado::rotarcabeza(float incremento) {
    anguloCabeza += incremento;
    if (anguloCabeza > 45.0f) anguloCabeza = 45.0f;
    if (anguloCabeza < -45.0f) anguloCabeza = -45.0f;
}
void igvMunecoArticulado::rotarbrazoderecho(float incremento) {
    anguloBrazoDerecho += incremento;
    if (anguloBrazoDerecho > 90.0f) anguloBrazoDerecho = 90.0f;
    if (anguloBrazoDerecho < -90.0f) anguloBrazoDerecho = -90.0f;
}
void igvMunecoArticulado::rotarbrazoizquierdo(float incremento) {
    anguloBrazoIzquierdo += incremento;
    if (anguloBrazoIzquierdo > 90.0f) anguloBrazoIzquierdo = 90.0f;
    if (anguloBrazoIzquierdo < -90.0f) anguloBrazoIzquierdo = -90.0f;
}

igvMunecoArticulado::~igvMunecoArticulado() {
    if (cabeza) delete cabeza;
    if (pupila) delete pupila;
    if (ojo) delete ojo;
    if (gorro ) delete gorro;
    if (torofilo) delete torofilo;
    if (pompon) delete pompon;

    if (torso) delete torso;
    if (mano) delete mano;
    if (hombroi) delete hombroi;

    if (hombrod) delete hombrod;
    if (brazo) delete brazo;
    if (piernas) delete piernas;
    if (pie) delete pie;
}


void igvMunecoArticulado::visualizarConColoresSeleccion() {
    glPushMatrix();

    glColor3ub(255, 0, 0);
    glPushMatrix();
    {
        glRotatef(anguloCabeza, 0.0f, 1.0f, 0.0f);
        glRotatef(anguloInclinacionCabeza, 1.0f, 0.0f, 0.0f);

        // Cara
        if (cabeza != nullptr) {
            glPushMatrix();
            glTranslatef(0.0f, 1.5f, 0.0f);
            cabeza->visualizar(true);
            glPopMatrix();
        }

        // Gorro
        if (gorro != nullptr) {
            glPushMatrix();
            glTranslatef(0.0f, 1.8f, 0.0f);
            gorro->visualizar(true);
            glPopMatrix();
        }

        // Pompón del gorro
        if (pompon != nullptr) {
            glPushMatrix();
            glTranslatef(0.0f, 2.6f, 0.0f);
            pompon->visualizar(true);
            glPopMatrix();
        }

        // Borde del gorro
        if (torofilo != nullptr) {
            glPushMatrix();
            glTranslatef(0.0f, 1.8f, 0.0f);
            glScalef(1.0f, 0.5f, 1.0f);
            torofilo->visualizar(true);
            glPopMatrix();
        }

        // Ojo derecho
        if (ojo != nullptr) {
            glPushMatrix();
            glTranslatef(-0.25f, 1.4f, 0.8f);
            glRotatef(-45, 0, 0, 1.0f);
            glScalef(1.0f, 1.2f, 0.2f);
            ojo->visualizar(true);
            glPopMatrix();
        }

        // Ojo izquierdo
        if (ojo != nullptr) {
            glPushMatrix();
            glTranslatef(0.25f, 1.4f, 0.8f);
            glRotatef(45, 0, 0, 1.0f);
            glScalef(1.0f, 1.2f, 0.2f);
            ojo->visualizar(true);
            glPopMatrix();
        }

        // Pupila derecha
        if (pupila != nullptr) {
            glPushMatrix();
            glTranslatef(-0.15f, 1.4f, 0.85f);
            pupila->visualizar(true);
            glPopMatrix();
        }

        // Pupila izquierda
        if (pupila != nullptr) {
            glPushMatrix();
            glTranslatef(0.15f, 1.4f, 0.85f);
            pupila->visualizar(true);
            glPopMatrix();
        }
    }
    glPopMatrix();

    glColor3ub(0, 255, 0);
    glPushMatrix();
    {
        // Posición del hombro derecho
        glTranslatef(-0.5f, 0.6f + alturaCuerpo, 0.0f);

        // Rotación del brazo derecho
        glRotatef(anguloBrazoDerecho, 1.0f, 0.0f, 0.0f);

        // Hombro
        if (hombrod != nullptr) {
            hombrod->visualizar(true);
        }

        // Brazo
        if (brazo != nullptr) {
            glPushMatrix();
            glRotatef(-180, 1, 0, 0);
            glTranslatef(-0.02f, 0.3f, 0.0f);
            brazo->visualizar(true);
            glPopMatrix();
        }

        // Mano
        if (mano != nullptr) {
            glPushMatrix();
            glTranslatef(-0.04f, -0.6f, 0.0f);
            mano->visualizar(true);
            glPopMatrix();
        }
    }
    glPopMatrix();

    glColor3ub(0, 0, 255);
    glPushMatrix();
    {
        // Posición del hombro izquierdo
        glTranslatef(0.5f, 0.6f + alturaCuerpo, 0.0f);

        // Rotación del brazo izquierdo
        glRotatef(anguloBrazoIzquierdo, 1.0f, 0.0f, 0.0f);

        // Hombro
        if (hombroi != nullptr) {
            hombroi->visualizar(true);
        }

        // Brazo
        if (brazo != nullptr) {
            glPushMatrix();
            glRotatef(-180, 1, 0, 0);
            glTranslatef(0.02f, 0.3f, 0.0f);
            brazo->visualizar(true);
            glPopMatrix();
        }

        // Mano
        if (mano != nullptr) {
            glPushMatrix();
            glTranslatef(0.04f, -0.6f, 0.0f);
            mano->visualizar(true);
            glPopMatrix();
        }
    }
    glPopMatrix();

    glColor3ub(0, 0, 0);
    glPushMatrix();
    {
        glTranslatef(0.0f, alturaCuerpo, 0.0f);

        // Cuello/Bufanda
        if (cuello != nullptr) {
            glPushMatrix();
            glTranslatef(0.0f, 0.8f, 0.0f);
            glScalef(1.0f, 0.4f, 1.0f);
            cuello->visualizar(true);
            glPopMatrix();
        }

        // Torso
        if (torso != nullptr) {
            glPushMatrix();
            glTranslatef(0.0f, 0.3f, 0.0f);
            glRotatef(180, 1, 0, 0);
            torso->visualizar(true);
            glPopMatrix();
        }

        // Piernas
        if (piernas != nullptr) {
            glPushMatrix();
            glTranslatef(0.0f, -0.2f, 0.0f);
            glRotatef(180, 1, 0, 0);
            piernas->visualizar(true);
            glPopMatrix();
        }

        // Base
        if (pie != nullptr) {
            glPushMatrix();
            glTranslatef(0.0f, -0.4f, 0.0f);
            glRotatef(180, 1, 0, 0);
            pie->visualizar(true);
            glPopMatrix();
        }
    }
    glPopMatrix();

    glPopMatrix();
}
