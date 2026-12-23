#include <cstdlib>
#include <stdio.h>
#include "igvEscena3D.h"

igvEscena3D::igvEscena3D() {
    ejes = false;
}

void igvEscena3D::inicializaLMT() {
    // INICIALIZACIÓN DE MATERIALES DEL SUELO
    // Material 1: Rojo brillante
    materialessuelo[0].set(
        igvColor(0.2, 0.0, 0.0),    // Ka - ambiental
        igvColor(0.8, 0.1, 0.1),    // Kd - difuso
        igvColor(1.0, 1.0, 1.0),    // Ks - especular
        50.0                         // Ns - exponente Phong
    );

    // Material 2: Verde mate
    materialessuelo[1].set(
        igvColor(0.0, 0.2, 0.0),    // Ka
        igvColor(0.1, 0.6, 0.1),    // Kd
        igvColor(0.2, 0.2, 0.2),    // Ks
        10.0                         // Ns
    );

    // Material 3: Azul metálico
    materialessuelo[2].set(
        igvColor(0.0, 0.0, 0.2),    // Ka
        igvColor(0.1, 0.1, 0.8),    // Kd
        igvColor(1.0, 1.0, 1.0),    // Ks
        100.0                        // Ns
    );

    //INICIALIZAR TEXTURAS
    texturas[0] = nullptr;
    texturas[1] = nullptr;
    texturas[2] = nullptr;

    //INICIALIZAR LUCES
    // Luz ambiental global (usando GL_LIGHT0)
    // Nota: Para luz ambiental global usar glLightModelfv
    luzambiente = igvFuenteLuz(
        GL_LIGHT0,
        igvPunto3D(0, 0, 0),           // Posición (no relevante para ambiental)
        igvColor(0.3, 0.3, 0.3),       // Ambiental
        igvColor(0.0, 0.0, 0.0),       // Difuso (0 para luz ambiental pura)
        igvColor(0.0, 0.0, 0.0),       // Especular
        1.0, 0.0, 0.0                  // Atenuación
    );

    // Luz direccional (GL_LIGHT1) - posición con w=0
    luzdireccional = igvFuenteLuz(
        GL_LIGHT1,
        igvPunto3D(1, -0.5, 1),
        igvColor(0.1, 0.1, 0.1),       // Ambiental
        igvColor(0.9, 0.9, 0.9),       // Difusa
        igvColor(0.6, 0.6, 0.6),       // Especular
        1.0, 0.0, 0.0                  // Atenuación
    );

    // Luz puntual (GL_LIGHT2)
    luzpuntual = igvFuenteLuz(
        GL_LIGHT2,
        igvPunto3D(0, 6, 0),           // Posición
        igvColor(0.1, 0.1, 0.1),       // Ambiental
        igvColor(0.9, 0.9, 0.7),       // Difuso (amarillento)
        igvColor(1.0, 1.0, 1.0),       // Especular
        1.0, 0.02, 0.001               // Atenuación
    );

    // Cono de luz / Spotlight (GL_LIGHT3)
    luzfocal = igvFuenteLuz(
        GL_LIGHT3,
        igvPunto3D(0, 10, 0),           // Posición
        igvColor(0.1, 0.1, 0.1),       // Ambiental
        igvColor(1.0, 1.0, 0.95),       // Difuso
        igvColor(1.0, 1.0, 1.0),       // Especular
        1.0, 0.01, 0.0005,                 // Atenuación
        igvPunto3D(0, -1, 0),          // Dirección del foco (hacia abajo)
        45.0,                          // Ángulo de apertura (grados)
        10.0                           // Exponente del foco
    );

    // Encender las luces por defecto
    luzambiente.encender();
    luzdireccional.encender();
    luzpuntual.encender();
    luzfocal.encender();

    luzambienteactiva=true;
    luzfocalactiva=true;
    luzdireccionalactiva=true;
    luzpuntualactiva=true;
}

igvEscena3D::~igvEscena3D() {
}

void igvEscena3D::pintar_ejes() {
    GLfloat rojo[] = {1, 0, 0, 1.0};
    GLfloat verde[] = {0, 1, 0, 1.0};
    GLfloat azul[] = {0, 0, 1, 1.0};

    glBegin(GL_LINES);
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, rojo);
    glVertex3f(1000, 0, 0);
    glVertex3f(-1000, 0, 0);

    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, verde);
    glVertex3f(0, 1000, 0);
    glVertex3f(0, -1000, 0);

    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, azul);
    glVertex3f(0, 0, 1000);
    glVertex3f(0, 0, -1000);
    glEnd();
}

void igvEscena3D::visualizar() {
    // Luz ambiental global de la escena
    GLfloat luzAmbienteGlobal[] = {0.2f, 0.2f, 0.2f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luzAmbienteGlobal);

    // Aplicar cada luz si está activa
    if (luzambienteactiva) {
        luzambiente.encender();
    } else {
        luzambiente.apagar();
    }
    luzambiente.aplicar();

    if (luzdireccionalactiva) {
        luzdireccional.encender();
    } else {
        luzdireccional.apagar();
    }
    luzdireccional.aplicar();

    if (luzpuntualactiva) {
        luzpuntual.encender();
    } else {
        luzpuntual.apagar();
    }
    luzpuntual.aplicar();

    if (luzfocalactiva) {
        luzfocal.encender();
    } else {
        luzfocal.apagar();
    }
    luzfocal.aplicar();

    // DIBUJAR ESCENA
    // Dibujar ejes si están activos
    if (ejes) {
        pintar_ejes();
    }

    // Dibujar el suelo
    dibujarsuelo();

    // Dibujar el modelo articulado
    munecoArticulado.visualizar();
}
//MATERIALES
void igvEscena3D::setmaterialsuelo(int indice) {
    if (indice>=0 && indice<3) {
        materialactual=indice;
        glutPostRedisplay();
    }
}


//TEXTURAS
void igvEscena3D::settexturasuelo(int indice) {
    if (indice<0) {
        texturaactiva= false;
        texturaactual=-1;
        printf("Texturas desactivadas\n");
    } else if (indice<3) {
        // Cargar textura bajo demanda
        if (texturas[indice]==nullptr) {
            switch(indice) {
                case 0:
                    texturas[0]=new igvTextura((char *) "../stpark.png");
                    break;
                case 1:
                    texturas[1]=new igvTextura((char *) "../instituto.png");
                    break;
                case 2:
                    texturas[2]=igvTextura::crearTableroAjedrez(256, 8);
                    break;
            }
        }
        texturaactual=indice;
        texturaactiva=true;
        glutPostRedisplay();
    }
}
void igvEscena3D::toggletexturas() {
    texturaactiva= !texturaactiva;
    if (texturaactiva) {
        printf("Texturas activadas\n");
    } else {
        printf("Texturas desactivadas\n");
    }
    glutPostRedisplay();
}

void igvEscena3D::setFiltroMag(GLenum filtro) {
    filtromag=filtro;
}

void igvEscena3D::setFiltroMin(GLenum filtro) {
    filtromin=filtro;
}

//LUCES
void igvEscena3D::toggleluzambiente() {
    luzambienteactiva=!luzambienteactiva;
}

void igvEscena3D::toggleluzdireccional() {
    luzdireccionalactiva=!luzdireccionalactiva;
}
void igvEscena3D::toggleluzfocal() {
    luzfocalactiva=!luzfocalactiva;
}
void igvEscena3D::toggleluzpuntual() {
    luzpuntualactiva=!luzpuntualactiva;
}

void igvEscena3D::moverluzpuntual(float dx, float dy, float dz) {
    igvPunto3D posact=luzpuntual.getPosicion();

    igvPunto3D nuevapos(
        posact[X]+dx,
        posact[Y]+dy,
        posact[Z]+dz
    );

    //ACTUALIZAMOS LA POSICION DE LA LUZ
    luzpuntual.setPosicion(nuevapos);

    //repintamos escena
    glutPostRedisplay();
}
void igvEscena3D::moverluzfocal(float dx, float dy, float dz) {
    igvPunto3D posact=luzfocal.getPosicion();

    igvPunto3D nuevapos(
        posact[X]+dx,
        posact[Y]+dy,
        posact[Z]+dz
    );

    //ACTUALIZAMOS LA POSICION DE LA LUZ
    luzfocal.setPosicion(nuevapos);

    //repintamos escena
    glutPostRedisplay();
}


//MUÑECO ARTICULADO

bool igvEscena3D::get_ejes() {
    return ejes;
}

void igvEscena3D::set_ejes(bool _ejes) {
    ejes = _ejes;
}

void igvEscena3D::cambiarModoSombreado() {
    munecoArticulado.cambiarModoSombreadoMuneco();
}

void igvEscena3D::cambiarUsoNormales() {
    munecoArticulado.cambiarNormalesMuneco();
}

void igvEscena3D::rotarCabezaStan(float incremento) {
    munecoArticulado.rotarcabeza(incremento);
}

void igvEscena3D::rotarBrazoDerechoStan(float incremento) {
    munecoArticulado.rotarbrazoderecho(incremento);
}

void igvEscena3D::rotarBrazoIzquierdoStan(float incremento) {
    munecoArticulado.rotarbrazoizquierdo(incremento);
}

void igvEscena3D::resetearPoseStan() {
    munecoArticulado.resetearPose();
}

//METODOS DE SELECCION
void igvEscena3D::visualizarModoSeleccion() {
    glDisable(GL_LIGHTING);
    glDisable(GL_LIGHT0);
    glPushMatrix();
    munecoArticulado.visualizarConColoresSeleccion();
    glPopMatrix();
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
}

unsigned char* igvEscena3D::capturarBufferSeleccion(int x, int y) {
    static unsigned char pixel[3];
    glReadPixels(x, y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixel);
    return pixel;
}

int igvEscena3D::identificarPartePorColor(unsigned char r, unsigned char g, unsigned char b) {
    const int tolerancia = 50;

    if (r > 255 - tolerancia && g < tolerancia && b < tolerancia) return 0;
    if (r < tolerancia && g > 255 - tolerancia && b < tolerancia) return 1;
    if (r < tolerancia && g < tolerancia && b > 255 - tolerancia) return 2;
    if (r > 255 - tolerancia && g > 255 - tolerancia && b < tolerancia) return 3;
    return -1;
}

void igvEscena3D::seleccionarParte(int x, int y, int alto_ventana) {
    GLfloat colorFondoAnterior[4];
    glGetFloatv(GL_COLOR_CLEAR_VALUE, colorFondoAnterior);

    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    visualizarModoSeleccion();

    glFlush();
    glFinish();

    unsigned char* pixel = capturarBufferSeleccion(x, alto_ventana - y);

    parteSeleccionada = identificarPartePorColor(pixel[0], pixel[1], pixel[2]);

    glClearColor(colorFondoAnterior[0], colorFondoAnterior[1],
                 colorFondoAnterior[2], colorFondoAnterior[3]);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void igvEscena3D::dibujarsuelo() {
    glPushMatrix();

    // Aplicar material actual
    materialessuelo[materialactual].aplicar();

    // Aplicar textura si está activa
    if (texturaactiva && texturas[texturaactual] != nullptr) {
        glEnable(GL_TEXTURE_2D);
        texturas[texturaactual]->setFiltroMag(filtromag);
        texturas[texturaactual]->setFiltroMin(filtromin);
        texturas[texturaactual]->aplicar();
    }

    // Dibujar quad (suelo)
    float tamano = 10.0f;
    float y=-1.1f;
    int div=50;

    float stepX = (tamano * 2.0f) / div;
    float stepZ = (tamano * 2.0f) / div;
    float stepTexX = 1.0f / div;
    float stepTexZ = 1.0f / div;

    // Generar malla de quads
    for (int i = 0; i < div; i++) {
        for (int j = 0; j < div; j++) {
            // Calcular posiciones en espacio mundo
            float x1 = -tamano + i * stepX;
            float x2 = -tamano + (i + 1) * stepX;
            float z1 = -tamano + j * stepZ;
            float z2 = -tamano + (j + 1) * stepZ;

            // Calcular coordenadas de textura
            float tx1 = i * stepTexX;
            float tx2 = (i + 1) * stepTexX;
            float tz1 = j * stepTexZ;
            float tz2 = (j + 1) * stepTexZ;

            // Dibujar un quad
            glBegin(GL_QUADS);

            // Normal hacia arriba para todos los vértices
            glNormal3f(0.0f, 1.0f, 0.0f);

            // Vértice inferior izquierdo
            glTexCoord2f(tx1, tz1);
            glVertex3f(x1, y, z1);

            // Vértice inferior derecho
            glTexCoord2f(tx2, tz1);
            glVertex3f(x2, y, z1);

            // Vértice superior derecho
            glTexCoord2f(tx2, tz2);
            glVertex3f(x2, y, z2);

            // Vértice superior izquierdo
            glTexCoord2f(tx1, tz2);
            glVertex3f(x1, y, z2);

            glEnd();
        }
    }

    // Desactivar textura si estaba activa
    if (texturaactiva && texturas[texturaactual] != nullptr) {
        texturas[texturaactual]->desactivar();
    }

    glPopMatrix();
}
