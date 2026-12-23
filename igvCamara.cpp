#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <math.h>

#include "igvCamara.h"

// M�todos constructores

/**
 * Constructor parametrizado
 * @param _tipo Tipo de c�mara (IGV_PARALELA, IGV_FRUSTUM o IGV_PERSPECTIVA)
 * @param _P0 Posici�n de la c�mara (punto de visi�n)
 * @param _r Punto al que mira la c�mara (punto de referencia)
 * @param _V Vector que indica la vertical
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la nueva c�mara ser�n iguales a los par�metros que se
 *       le pasan
 */
igvCamara::igvCamara(tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
                     , igvPunto3D _V) : P0(_P0), r(_r), V(_V)
                                        , tipo(_tipo) {
}

// M�todos p�blicos
/**
 * Define la posici�n de la c�mara
 * @param _P0 Posici�n de la c�mara (punto de visi�n)
 * @param _r Punto al que mira la c�mara (punto de referencia)
 * @param _V Vector que indica la vertical
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la c�mara cambian a los valores pasados como par�metro
 */
void igvCamara::set(igvPunto3D _P0, igvPunto3D _r, igvPunto3D _V) {
    P0 = _P0;
    r = _r;
    V = _V;
}

/**
 * Define una c�mara de tipo paralela o frustum
 * @param _tipo Tipo de la c�mara (IGV_PARALELA o IGV_FRUSTUM)
 * @param _P0 Posici�n de la c�mara
 * @param _r Punto al que mira la c�mara
 * @param _V Vector que indica la vertical
 * @param _xwmin Coordenada X m�nima del frustum
 * @param _xwmax Coordenada X m�xima del frustum
 * @param _ywmin Coordenada Y m�nima del frustum
 * @param _ywmax Coordenada Y m�xima del frustum
 * @param _znear Distancia de la c�mara al plano Z near
 * @param _zfar Distancia de la c�mara al plano Z far
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la c�mara cambian a los valores pasados como par�metro
 */
void igvCamara::set(tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
                    , igvPunto3D _V, double _xwmin, double _xwmax, double _ywmin
                    , double _ywmax, double _znear, double _zfar) {
    tipo = _tipo;

    P0 = _P0;
    r = _r;
    V = _V;

    xwmin = _xwmin;
    xwmax = _xwmax;
    ywmin = _ywmin;
    ywmax = _ywmax;
    znear = _znear;
    zfar = _zfar;
}

/**
 * Define una c�mara de tipo perspectiva
 * @param _tipo Tipo de la c�mara (IGV_PERSPECTIVA)
 * @param _P0 Posici�n de la c�mara
 * @param _r Punto al que mira la c�mara
 * @param _V Vector que indica la vertical
 * @param _angulo �ngulo de apertura
 * @param _raspecto Raz�n de aspecto
 * @param _znear Distancia de la c�mara al plano Z near
 * @param _zfar Distancia de la c�mara al plano Z far
 * @pre Se asume que todos los par�metros tienen valores v�lidos
 * @post Los atributos de la c�mara cambian a los valores que se pasan como
 *       par�metros
 */
void igvCamara::set(tipoCamara _tipo, igvPunto3D _P0, igvPunto3D _r
                    , igvPunto3D _V, double _angulo, double _raspecto
                    , double _znear, double _zfar) {
    tipo = _tipo;

    P0 = _P0;
    r = _r;
    V = _V;

    angulo = _angulo;
    raspecto = _raspecto;
    znear = _znear;
    zfar = _zfar;
}

/**
 * Aplica a los objetos de la escena la transformaci�n de visi�n y la
 * transformaci�n de proyecci�n asociadas a los par�metros de la c�mara
 */
void igvCamara::aplicar() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (tipo == IGV_PARALELA) {
        glOrtho(xwmin, xwmax, ywmin, ywmax, znear, zfar);
    }
    if (tipo == IGV_FRUSTUM) {
        glFrustum(xwmin, xwmax, ywmin, ywmax, znear, zfar);
    }
    if (tipo == IGV_PERSPECTIVA) {
        gluPerspective(angulo, raspecto, znear, zfar);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(P0[X], P0[Y], P0[Z], r[X], r[Y], r[Z], V[X], V[Y], V[Z]);
}

/**
 * Realiza un zoom sobre la c�mara
 * @param factor Factor (en tanto por 100) que se aplica al zoom. Si el valor es
 *        positivo, se aumenta el zoom. Si es negativo, se reduce.
 * @pre Se asume que el par�metro tiene un valor v�lido
 */
void igvCamara::zoom(double factor) {

    if (tipo==IGV_PERSPECTIVA) {
        double factor_escala=1.0-(factor/100.0);
        angulo*=factor_escala;
        if (angulo<10.0) angulo=10.0;
        if (angulo>120.0) angulo=120.0;
    }else if (tipo==IGV_PARALELA || tipo==IGV_FRUSTUM) {
        double factor_escala=1.0-(factor/100.0);
        xwmin*=factor_escala;
        ywmin*=factor_escala;
        xwmax*=factor_escala;
        ywmax*=factor_escala;
    }
}
void igvCamara::set(tipoCamara _tipo) {
    tipo = _tipo;
}

void igvCamara::activarMovimiento() {
    modoMovimientoCamara = !modoMovimientoCamara;
}

bool igvCamara::getMovimientoActivo() const {
    return modoMovimientoCamara;
}

tipoCamara igvCamara::getTipo() const {
    return tipo;
}

void igvCamara::orbita(double incremento) {

    double radio = sqrt(pow(P0[X] - r[X], 2) + pow(P0[Z] - r[Z], 2));
    double anguloActual = atan2(P0[Z] - r[Z], P0[X] - r[X]);

    double anguloNuevo = anguloActual + incremento * M_PI / 180.0;

    P0[X] = r[X] + radio * cos(anguloNuevo);
    P0[Z] = r[Z] + radio * sin(anguloNuevo);
}

void igvCamara::cabeceo(double incremento) {

    double radioXZ = sqrt(pow(P0[X] - r[X], 2) + pow(P0[Z] - r[Z], 2));
    double radioTotal = sqrt(pow(P0[X] - r[X], 2) + pow(P0[Y] - r[Y], 2) + pow(P0[Z] - r[Z], 2));

    double anguloVertical = asin((P0[Y] - r[Y]) / radioTotal);
    double anguloHorizontal = atan2(P0[Z] - r[Z], P0[X] - r[X]);

    anguloVertical += incremento * M_PI / 180.0;


    if (anguloVertical > M_PI / 2.0 - 0.1) anguloVertical = M_PI / 2.0 - 0.1;
    if (anguloVertical < -M_PI / 2.0 + 0.1) anguloVertical = -M_PI / 2.0 + 0.1;

    P0[X] = r[X] + radioTotal * cos(anguloVertical) * cos(anguloHorizontal);
    P0[Y] = r[Y] + radioTotal * sin(anguloVertical);
    P0[Z] = r[Z] + radioTotal * cos(anguloVertical) * sin(anguloHorizontal);
}

void igvCamara::rotacionEjeY(double incremento) {

    orbita(incremento);
}

void igvCamara::desplazarAdelante(double incremento) {

    double dirX = r[X] - P0[X];
    double dirY = r[Y] - P0[Y];
    double dirZ = r[Z] - P0[Z];


    double longitud = std::sqrt(dirX * dirX + dirY * dirY + dirZ * dirZ);
    dirX /= longitud;
    dirY /= longitud;
    dirZ /= longitud;


    P0[X] += dirX * incremento;
    P0[Y] += dirY * incremento;
    P0[Z] += dirZ * incremento;

    r[X] += dirX * incremento;
    r[Y] += dirY * incremento;
    r[Z] += dirZ * incremento;
}

void igvCamara::aplicarViewport(int id_viewport, int ancho, int alto) {
    int mitad_ancho=ancho/2;
    int mitad_alto=alto/2;

    switch(id_viewport) {
        case 0:
            glViewport(mitad_ancho, mitad_alto, mitad_ancho, mitad_alto);
            break;
        case 1:
            glViewport(0, mitad_alto, mitad_ancho, mitad_alto);

            break;
        case 2:
            glViewport(mitad_ancho, 0, mitad_ancho, mitad_alto);

            break;
        case 3:
            glViewport(0, 0, mitad_ancho, mitad_alto);
            break;
    }

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (id_viewport == 3) {
        if (tipo == IGV_PARALELA) {
            glOrtho(xwmin, xwmax, ywmin, ywmax, znear, zfar);
        }
        else if (tipo == IGV_FRUSTUM) {
            glFrustum(xwmin, xwmax, ywmin, ywmax, znear, zfar);
        }
        else if (tipo == IGV_PERSPECTIVA) {
            double aspecto_viewport = (double)mitad_ancho / (double)mitad_alto;
            gluPerspective(angulo, aspecto_viewport, znear, zfar);
        }
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(P0[X], P0[Y], P0[Z], r[X], r[Y], r[Z], V[X], V[Y], V[Z]);
    }
    else {

        double rango = 5.0;
        glOrtho(-rango, rango, -rango, rango, -rango, rango * 2);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        switch(id_viewport) {
            case 0:
                gluLookAt(0.0, 0.0, 6.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
                break;
            case 1:
                gluLookAt(0.0, 6.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0);
                break;
            case 2:
                gluLookAt(6.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
                break;
        }
    }
}