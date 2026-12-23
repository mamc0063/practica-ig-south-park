#ifndef __IGVESCENA3D
#define __IGVESCENA3D

#if defined(__APPLE__) && defined(__MACH__)
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
#include <GL/glut.h>
#endif

#include "igvMunecoArticulado.h"
#include "igvFuenteLuz.h"
#include "igvMaterial.h"
#include "igvTextura.h"

class igvEscena3D {
public:
    igvEscena3D();
    ~igvEscena3D();

    void visualizar();
    bool get_ejes();
    void set_ejes(bool _ejes);

    void cambiarModoSombreado();
    void cambiarUsoNormales();

    void rotarCabezaStan(float incremento);
    void rotarBrazoDerechoStan(float incremento);
    void rotarBrazoIzquierdoStan(float incremento);
    void resetearPoseStan();

    int getParteSeleccionada() const { return parteSeleccionada; }
    void setParteSeleccionada(int parte) { parteSeleccionada = parte; }
    void seleccionarParte(int x, int y, int alto_ventana);

    //getter de luz
    igvFuenteLuz getluzpuntual(){return luzpuntual;}
    igvFuenteLuz getluzfocal(){return luzfocal;}
    igvFuenteLuz getluzdireccional(){return luzdireccional;}

    //para material
    int getMaterialactual(){return materialactual;}
    void setMaterialsuelo(int indice);
    //para texturas
    void settexturasuelo(int indice);
    void toggletexturas();
    bool gettexturasactivas()const{return texturaactiva;}
    void setFiltroMag(GLenum filtro);
    void setFiltroMin(GLenum filtro);

    //modo movimiento de luz
    void setmodomovimientoluz(int modo){modoMovimiento=modo;}
    int getModoMovimientoluz()const {return modoMovimiento;}

    //PARA EL SUELO
    void setmaterialsuelo(int indice);
    int getmaterialsuelo() const {return materialactual;}

    //PARA LUCES
    void toggleluzambiente();
    void toggleluzpuntual();
    void toggleluzdireccional();
    void toggleluzfocal();

    void moverluzpuntual(float dx,float dy,float dz);
    void moverluzfocal(float dx,float dy,float dz);


    void inicializaLMT();
private:
    bool ejes = true;
    igvMunecoArticulado munecoArticulado;
    int parteSeleccionada = -1;

    void visualizarModoSeleccion();
    unsigned char* capturarBufferSeleccion(int x, int y);
    int identificarPartePorColor(unsigned char r, unsigned char g, unsigned char b);
    void pintar_ejes();

    //FUENTES DE LUZ
    igvFuenteLuz luzambiente;
    igvFuenteLuz luzdireccional;
    igvFuenteLuz luzpuntual;
    igvFuenteLuz luzfocal;

    bool luzambienteactiva=false;
    bool luzpuntualactiva=false;
    bool luzdireccionalactiva=false;
    bool luzfocalactiva=false;

    int identificarparteporcolor(unsigned char r,unsigned char g, unsigned char b);

    //SUELO
    int materialactual=0;
    igvMaterial materialessuelo[3];

    //TEXTURAS
    igvTextura *texturas[3];
    int texturaactual=0;
    bool texturaactiva=false;

    GLenum filtromag=GL_LINEAR;
    GLenum filtromin=GL_LINEAR;

    //MOVIMIENTO LUZ
    int modoMovimiento=0; //0 ninguno   1 puntual   2 foco

    //Calculo Componente R





    //DEL EJEMPLO
    //void pintar_quads(float div_x,float div_z);

    void dibujarsuelo();
};


#endif