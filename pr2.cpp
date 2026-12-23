#include "igvInterfaz.h"

int main(int argc, char** argv) {
    // Ventana de 800x800 en la posicion (100, 100)
    igvInterfaz::getInstancia().configura_entorno(argc, argv,
                                                  800, 800,
                                                  100, 100,
                                                  "CG&V. Practice 2B");

    // Registra las funciones de teclado, raton, redibujado, etc.
    igvInterfaz::getInstancia().inicializa_callbacks();

    // Bucle principal de GLUT
    igvInterfaz::getInstancia().inicia_bucle_visualizacion();

    return 0;
}
