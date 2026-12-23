#include <cstdlib>
#include <cstdio>
#include "igvInterfaz.h"

igvInterfaz* igvInterfaz::_instancia = nullptr;

igvInterfaz::igvInterfaz() {
    camara.set(igvPunto3D(3.5, 4.0, 10.0),
               igvPunto3D(0.0, 0.0, 0.0),
               igvPunto3D(0.0, 1.0, 0.0));
}

igvInterfaz& igvInterfaz::getInstancia() {
    if (!_instancia) {
        _instancia = new igvInterfaz;
    }
    return *_instancia;
}

void igvInterfaz::configura_entorno(int argc, char** argv,
                                   int _ancho_ventana, int _alto_ventana,
                                   int _pos_X, int _pos_Y,
                                   std::string _titulo) {
    ancho_ventana = _ancho_ventana;
    alto_ventana = _alto_ventana;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(_ancho_ventana, _alto_ventana);
    glutInitWindowPosition(_pos_X, _pos_Y);
    glutCreateWindow(_titulo.c_str());

    glEnable(GL_DEPTH_TEST);
    glClearColor(1.0, 1.0, 1.0, 0.0);

    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);

    creamenu();

    _instancia->escena.inicializaLMT();
}

void igvInterfaz::inicia_bucle_visualizacion() {
    glutMainLoop();
}

void igvInterfaz::keyboardFunc(unsigned char key, int x, int y) {
       igvInterfaz& interfaz = igvInterfaz::getInstancia();

    switch (key) {
        case 'e':
        case 'E':
            interfaz.escena.set_ejes(!interfaz.escena.get_ejes());
            break;

        case 'c':
        case 'C':
            interfaz.camara.activarMovimiento();
            break;

        case 'f':
        case 'F':
            if (interfaz.camara.getMovimientoActivo())
                interfaz.camara.desplazarAdelante(0.2);
            break;

        case 'b':
        case 'B':
            if (interfaz.camara.getMovimientoActivo())
                interfaz.camara.desplazarAdelante(-0.2);
            break;

        case '+':
            interfaz.camara.zoom(10.0);
            break;

        case '-':
            interfaz.camara.zoom(-10.0);
            break;

        case 'p':
        case 'P':
            if (interfaz.camara.getTipo() == IGV_PARALELA)
                interfaz.camara.set(IGV_PERSPECTIVA);
            else
                interfaz.camara.set(IGV_PARALELA);
            break;

        case 'v':
        case 'V':
            interfaz.cambiaModoMultiViewPort();
            break;

        case 's':
        case 'S':
            interfaz.escena.cambiarModoSombreado();
            interfaz.escena.cambiarUsoNormales();
            printf("Modo de sombreado cambiado\n");
            break;

        case 'r':
        case 'R':
            interfaz.escena.resetearPoseStan();
            printf("Pose reseteada\n");
            break;

        case 'a':
        case 'A':
            interfaz.animacionModelo = !interfaz.animacionModelo;
            if (interfaz.animacionModelo) {
                printf("Animacion automatica del MODELO activada\n");
                if (!interfaz.animacionCamara) {
                    glutTimerFunc(interfaz.timerAnimacion, timerFunc, 0);
                }
            } else {
                printf("Animacion automatica del MODELO desactivada\n");
            }
            break;

        case 'g':
        case 'G':
            interfaz.animacionCamara = !interfaz.animacionCamara;
            if (interfaz.animacionCamara) {
                printf("Movimiento automatico de CAMARA activado\n");
                if (!interfaz.animacionModelo) {
                    glutTimerFunc(interfaz.timerAnimacion, timerFunc, 0);
                }
            } else {
                printf("Movimiento automatico de CAMARA desactivado\n");
            }
            break;

        case '1':
            interfaz.escena.setParteSeleccionada(0);
            printf("Parte seleccionada: CABEZA - Usa cursores para rotar\n");
            break;

        case '2':
            interfaz.escena.setParteSeleccionada(1);
            printf("Parte seleccionada: BRAZO DERECHO - Usa cursores para rotar\n");
            break;

        case '3':
            interfaz.escena.setParteSeleccionada(2);
            printf("Parte seleccionada: BRAZO IZQUIERDO - Usa cursores para rotar\n");
            break;

        case '0':
            interfaz.escena.setParteSeleccionada(-1);
            printf("Ninguna parte seleccionada\n");
            break;


       //LUCES
        case 'l':
        case 'L':
            interfaz.escena.toggleluzambiente();
            printf("Luz Ambiental Activada");
            break;
        case'd':
        case'D':
            interfaz.escena.toggleluzdireccional();
            printf("Luz direccional activada");
            break;
        case 'o':
        case'O':
            interfaz.escena.toggleluzpuntual();
            printf("Luz puntual activada");
            break;
        case 't':
        case 'T':
            interfaz.escena.toggleluzfocal();
            printf("Activada luz focal");
            break;
        case 'x':  // Mover en -X
            if (interfaz.luzmovimient == 0) {
                interfaz.escena.moverluzpuntual(-0.5f, 0, 0);
            } else if (interfaz.luzmovimient == 1) {
                interfaz.escena.moverluzfocal(-0.5f, 0, 0);
            }
            break;
        case 'X':  // Mover en +X
            if (interfaz.luzmovimient == 0) {
                // Llama a la función que acabamos de implementar con dx=0.5, dy=0, dz=0
                interfaz.escena.moverluzpuntual(0.5f, 0, 0);
            } else if (interfaz.luzmovimient == 1) {
                interfaz.escena.moverluzfocal(0.5f, 0, 0);
            }
            break;
        case 'y':  // Mover en -Y
            if (interfaz.luzmovimient == 0) {
                interfaz.escena.moverluzpuntual(0, -0.5f, 0);
            } else if (interfaz.luzmovimient == 1) {
                interfaz.escena.moverluzfocal(0, -0.5f, 0);
            }
            break;
        case 'Y':  // Mover en +Y
            if (interfaz.luzmovimient == 0) {
                // Llama a la función que acabamos de implementar con dx=0.5, dy=0, dz=0
                interfaz.escena.moverluzpuntual(0, 0.5f, 0);
            } else if (interfaz.luzmovimient == 1) {
                interfaz.escena.moverluzfocal(0, 0.5f, 0);
            }
            break;
            break;
        case 'z':  // Mover en -Z
            if (interfaz.luzmovimient == 0) {
                interfaz.escena.moverluzpuntual(0, 0, -0.5f);
            } else if (interfaz.luzmovimient == 1) {
                interfaz.escena.moverluzfocal(0, 0, -0.5f);
            }
            break;
        case 'Z':  // Mover en +Z
            if (interfaz.luzmovimient == 0) {
                interfaz.escena.moverluzpuntual(0, 0, 0.5f);
            } else if (interfaz.luzmovimient == 1) {
                interfaz.escena.moverluzfocal(0, 0, 0.5f);
            }
            break;

            // TEXTURAS
        case 'u':
        case 'U':
            interfaz.escena.toggletexturas();
            break;

        case 27:
            exit(1);
    }
    glutPostRedisplay();
}

void igvInterfaz::creamenu() {
    // Submenú Luces
    int submenu_luces = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Toggle Luz Ambiental", IGV_MENU_LUZ_AMBIENTE);
    glutAddMenuEntry("Toggle Luz Direccional", IGV_MENU_LUZ_DIRECCIONAL);
    glutAddMenuEntry("Toggle Luz Puntual", IGV_MENU_LUZ_PUNTUAL);
    glutAddMenuEntry("Toggle Cono de Luz", IGV_MENU_LUZ_CONO);

    // Submenú Materiales
    int submenu_materiales = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Material 1 (Rojo brillante)", IGV_MENU_MATERIAL_1);
    glutAddMenuEntry("Material 2 (Verde mate)", IGV_MENU_MATERIAL_2);
    glutAddMenuEntry("Material 3 (Azul metalico)", IGV_MENU_MATERIAL_3);

    // Submenú Texturas
    int submenu_texturas = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Activar/Desactivar Texturas", IGV_MENU_TEXTURA_OFF);
    glutAddMenuEntry("Textura 1", IGV_MENU_TEXTURA_1);
    glutAddMenuEntry("Textura 2", IGV_MENU_TEXTURA_2);
    glutAddMenuEntry("Tablero Ajedrez", IGV_MENU_TEXTURA_AJEDREZ);

    // Submenú Filtros
    int submenu_filtros = glutCreateMenu(menuCallback);
    glutAddMenuEntry("MAG: GL_NEAREST", IGV_MENU_FILTRO_MAG_NEAREST);
    glutAddMenuEntry("MAG: GL_LINEAR", IGV_MENU_FILTRO_MAG_LINEAR);
    glutAddMenuEntry("MIN: GL_NEAREST", IGV_MENU_FILTRO_MIN_NEAREST);
    glutAddMenuEntry("MIN: GL_LINEAR", IGV_MENU_FILTRO_MIN_LINEAR);

    //moverluces
    int submenu_mover = glutCreateMenu(menuCallback);
    glutAddMenuEntry("No mover ninguna luz", IGV_MENU_MOVER_NINGUNA);
    glutAddMenuEntry("Mover Luz Puntual", IGV_MENU_MOVER_PUNTUAL);
    glutAddMenuEntry("Mover Cono de Luz", IGV_MENU_MOVER_CONO);

    //sombreado
    int submenu_sombreado = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Sombreado Plano (Flat)", IGV_MENU_SOMBREADO_PLANO);
    glutAddMenuEntry("Sombreado Suave (Gouraud)", IGV_MENU_SOMBREADO_GOURAUD);

    //animacion
    int submenu_animacion = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Animar Brazo (A)", IGV_MENU_ANIMAR_BRAZO);
    glutAddMenuEntry("Orbitar Camara (G)", IGV_MENU_ANIMAR_CAMARA);
    glutAddMenuEntry("Activar Todo", IGV_MENU_ANIMAR_TODO);
    glutAddMenuEntry("Detener Todo", IGV_MENU_DETENER_TODO);

    //menu principal
    int menu_principal = glutCreateMenu(menuCallback);
    glutAddSubMenu("Materiales Suelo", submenu_materiales);
    glutAddSubMenu("Texturas", submenu_texturas);
    glutAddSubMenu("Filtros Textura", submenu_filtros);
    glutAddSubMenu("Luces", submenu_luces);
    glutAddSubMenu("Mover Luces", submenu_mover);
    glutAddSubMenu("Sombreado", submenu_sombreado);
    glutAddSubMenu("Animacion", submenu_animacion);
    glutAddMenuEntry("Salir", IGV_MENU_SALIR);

    // Asociar menú al botón derecho del ratón
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

void igvInterfaz::menuCallback(int opcion) {
        igvInterfaz& interfaz = igvInterfaz::getInstancia();

    switch (opcion) {
        case IGV_MENU_MATERIAL_1:
            interfaz.escena.setmaterialsuelo(0);
            break;
        case IGV_MENU_MATERIAL_2:
            interfaz.escena.setmaterialsuelo(1);
            break;
        case IGV_MENU_MATERIAL_3:
            interfaz.escena.setmaterialsuelo(2);
            break;

        // TEXTURAS
        case IGV_MENU_TEXTURA_OFF:
            interfaz.escena.toggletexturas();
            break;
        case IGV_MENU_TEXTURA_1:
            interfaz.escena.settexturasuelo(0);
            break;
        case IGV_MENU_TEXTURA_2:
            interfaz.escena.settexturasuelo(1);
            break;
        case IGV_MENU_TEXTURA_AJEDREZ:
            interfaz.escena.settexturasuelo(2);
            break;

        // FILTROS DE TEXTURA
        case IGV_MENU_FILTRO_MAG_NEAREST:
            interfaz.escena.setFiltroMag(GL_NEAREST);
            break;
        case IGV_MENU_FILTRO_MAG_LINEAR:
            interfaz.escena.setFiltroMag(GL_LINEAR);
            break;
        case IGV_MENU_FILTRO_MIN_NEAREST:
            interfaz.escena.setFiltroMin(GL_NEAREST);
            break;
        case IGV_MENU_FILTRO_MIN_LINEAR:
            interfaz.escena.setFiltroMin(GL_LINEAR);
            break;


        // LUCES
        case IGV_MENU_LUZ_AMBIENTE:
            interfaz.escena.toggleluzambiente();
            break;
        case IGV_MENU_LUZ_DIRECCIONAL:
            interfaz.escena.toggleluzdireccional();
            break;
        case IGV_MENU_LUZ_PUNTUAL:
            interfaz.escena.toggleluzpuntual();
            break;
        case IGV_MENU_LUZ_CONO:
            interfaz.escena.toggleluzfocal();
            break;

        // MOVIMIENTO DE LUCES
        case IGV_MENU_MOVER_NINGUNA:
            interfaz.luzmovimient=-1;
            interfaz.escena.setParteSeleccionada(-1);
            break;
        case IGV_MENU_MOVER_PUNTUAL:
            interfaz.luzmovimient=0;
            interfaz.escena.setParteSeleccionada(-1);
            break;
        case IGV_MENU_MOVER_CONO:
            interfaz.luzmovimient=1;
            interfaz.escena.setParteSeleccionada(-1);
            break;

        // SOMBREADO
        case IGV_MENU_SOMBREADO_PLANO:
            glShadeModel(GL_FLAT);
            break;
        case IGV_MENU_SOMBREADO_GOURAUD:
            glShadeModel(GL_SMOOTH);
            break;

        // ANIMACIÓN
        case IGV_MENU_ANIMAR_BRAZO:
            interfaz.animacionModelo = !interfaz.animacionModelo;
            if (interfaz.animacionModelo) {
                printf("Animacion automatica del MODELO activada\n");
                if (!interfaz.animacionCamara) {
                    glutTimerFunc(interfaz.timerAnimacion, timerFunc, 0);
                }
            } else {
                printf("Animacion automatica del MODELO desactivada\n");
            }
            break;
        case IGV_MENU_ANIMAR_CAMARA:
            interfaz.animacionCamara = !interfaz.animacionCamara;
            if (interfaz.animacionCamara) {
                printf("Movimiento automatico de CAMARA activado\n");
                if (!interfaz.animacionModelo) {
                    glutTimerFunc(interfaz.timerAnimacion, timerFunc, 0);
                }
            } else {
                printf("Movimiento automatico de CAMARA desactivado\n");
            }
            break;
        case IGV_MENU_ANIMAR_TODO:
            interfaz.animacionModelo = !interfaz.animacionModelo;
            if (interfaz.animacionModelo) {
                printf("Animacion automatica del MODELO activada\n");
                if (!interfaz.animacionCamara) {
                    glutTimerFunc(interfaz.timerAnimacion, timerFunc, 0);
                }
            } else {
                printf("Animacion automatica del MODELO desactivada\n");
            }
            interfaz.animacionCamara = !interfaz.animacionCamara;
            if (interfaz.animacionCamara) {
                printf("Movimiento automatico de CAMARA activado\n");
                if (!interfaz.animacionModelo) {
                    glutTimerFunc(interfaz.timerAnimacion, timerFunc, 0);
                }
            } else {
                printf("Movimiento automatico de CAMARA desactivado\n");
            }
            break;

        case IGV_MENU_DETENER_TODO:
            interfaz.animacionModelo = false;
            interfaz.animacionCamara = false;
            break;


        case IGV_MENU_SALIR:
            exit(0);
            break;
    }

    glutPostRedisplay();
}


//MODIFICAR A LA ANTERIOR
//PARA MOVER LAS LUCES
void igvInterfaz::specialFunc(int key, int x, int y) {
    int parteSeleccionada = _instancia->escena.getParteSeleccionada();

    if (parteSeleccionada >= 0) {
        switch (key) {
            case GLUT_KEY_LEFT:
            case GLUT_KEY_DOWN:
                switch (parteSeleccionada) {
                case 0: _instancia->escena.rotarCabezaStan(-5.0f); break;
                case 1: _instancia->escena.rotarBrazoDerechoStan(-5.0f); break;
                case 2: _instancia->escena.rotarBrazoIzquierdoStan(-5.0f); break;
                }
                break;

            case GLUT_KEY_RIGHT:
            case GLUT_KEY_UP:
                switch (parteSeleccionada) {
                case 0: _instancia->escena.rotarCabezaStan(5.0f); break;
                case 1: _instancia->escena.rotarBrazoDerechoStan(5.0f); break;
                case 2: _instancia->escena.rotarBrazoIzquierdoStan(5.0f); break;
                }
                break;
        }
    }
    else if (_instancia->luzmovimient>=0) {

        switch (key) {
            case GLUT_KEY_UP:    // Mover en +Y
                if (_instancia->luzmovimient == 0) {
                    _instancia->escena.moverluzpuntual(0, 0.2f, 0);
                } else if (_instancia->luzmovimient == 1) {
                    _instancia->escena.moverluzfocal(0, 0.2f, 0);
                }
                break;

            case GLUT_KEY_DOWN:  // Mover en -Y
                if (_instancia->luzmovimient == 0) {
                    _instancia->escena.moverluzpuntual(0, -0.2f, 0);

                } else if (_instancia->luzmovimient == 1) {
                    _instancia->escena.moverluzfocal(0, -0.2f, 0);

                }
                break;

            case GLUT_KEY_LEFT:  // Mover en -X
                if (_instancia->luzmovimient == 0) {
                    _instancia->escena.moverluzpuntual(-0.2f, 0, 0);

                } else if (_instancia->luzmovimient == 1) {
                    _instancia->escena.moverluzfocal(-0.2f, 0, 0);

                }
                break;

            case GLUT_KEY_RIGHT: // Mover en +X
                if (_instancia->luzmovimient == 0) {
                    _instancia->escena.moverluzpuntual(0.2f, 0, 0);

                } else if (_instancia->luzmovimient == 1) {
                    _instancia->escena.moverluzfocal(0.2f, 0, 0);

                }
                break;
        }
    }
    else if (_instancia->camara.getMovimientoActivo()) {
        switch (key) {
            case GLUT_KEY_UP:
                _instancia->camara.desplazarAdelante(0.5);
                printf("Camara avanza\n");
                break;

            case GLUT_KEY_DOWN:
                _instancia->camara.desplazarAdelante(-0.5);
                printf("Camara retrocede\n");
                break;

            case GLUT_KEY_LEFT:
                _instancia->camara.orbita(-5.0);
                printf("Camara orbita izquierda\n");
                break;

            case GLUT_KEY_RIGHT:
                _instancia->camara.orbita(5.0);
                printf("Camara orbita derecha\n");
                break;
        }
    }else {
        switch (key) {
            case GLUT_KEY_LEFT:
                _instancia->camara.orbita(-5.0);
                break;
            case GLUT_KEY_RIGHT:
                _instancia->camara.orbita(5.0);
                break;
            case GLUT_KEY_UP:
                _instancia->camara.cabeceo(5.0);
                break;
            case GLUT_KEY_DOWN:
                _instancia->camara.cabeceo(-5.0);
                break;
        }
    }

    glutPostRedisplay();
}

void igvInterfaz::reshapeFunc(int w, int h) {
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    _instancia->set_ancho_ventana(w);
    _instancia->set_alto_ventana(h);
    _instancia->camara.aplicar();
}

void igvInterfaz::mouseFunc(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            _instancia->escena.seleccionarParte(x, y, _instancia->alto_ventana);
            int parte = _instancia->escena.getParteSeleccionada();
            if (parte >= 0) {
                _instancia->arrastrando = true;
                _instancia->mouseX_anterior = x;
                _instancia->mouseY_anterior = y;
                switch(parte) {
                    case 0:
                        printf("Cabeza seleccionada - Arrastra o usa cursores para rotar\n");
                        break;
                    case 1:
                        printf("Brazo derecho seleccionado - Arrastra o usa cursores para rotar\n");
                        break;
                    case 2:
                        printf("Brazo izquierdo seleccionado - Arrastra o usa cursores para rotar\n");
                        break;
                }
            } else {
                printf("No se selecciono ninguna parte - Haz clic en Stan o usa teclas 1-3\n");
            }
        } else if (state == GLUT_UP) {
            _instancia->arrastrando = false;
        }
    }
    glutPostRedisplay();
}

void igvInterfaz::motionFunc(int x, int y) {
    if (_instancia->arrastrando) {
        int parteSeleccionada = _instancia->escena.getParteSeleccionada();

        if (parteSeleccionada >= 0) {
            int dx = x - _instancia->mouseX_anterior;
            int dy = y - _instancia->mouseY_anterior;

            float sensibilidad = 0.5f;

            switch (parteSeleccionada) {
                case 0:
                    _instancia->escena.rotarCabezaStan(dx * sensibilidad);
                    break;

                case 1:
                    _instancia->escena.rotarBrazoDerechoStan(-dy * sensibilidad);
                    break;

                case 2:
                    _instancia->escena.rotarBrazoIzquierdoStan(-dy * sensibilidad);
                    break;
            }

            _instancia->mouseX_anterior = x;
            _instancia->mouseY_anterior = y;

            glutPostRedisplay();
        }
    }
}

void igvInterfaz::displayFunc() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (_instancia->modoMultiViewport) {
        for (int i = 0; i < 4; i++) {
            _instancia->camara.aplicarViewport(i,
                                              _instancia->ancho_ventana,
                                              _instancia->alto_ventana);

            _instancia->escena.visualizar();
        }
    } else {
        glViewport(0, 0, _instancia->ancho_ventana, _instancia->alto_ventana);
        _instancia->camara.aplicar();
        _instancia->escena.visualizar();
    }

    glutSwapBuffers();
}

void igvInterfaz::timerFunc(int value) {
    bool hayAnimacion = false;

    static float direccion = 1.0f;
    static int contadorPasos = 0;
    const int LIMITE = 30;
    const float VELOCIDAD = 1.0f;

    if (_instancia->animacionModelo) {

        if (contadorPasos >= LIMITE) {
            direccion *= -1.0f;
            contadorPasos = 0;
        }
        contadorPasos++;
        _instancia->escena.rotarBrazoDerechoStan(VELOCIDAD * 2 * direccion);
        _instancia->escena.rotarBrazoIzquierdoStan(VELOCIDAD * 2 * (-direccion));
        _instancia->escena.rotarCabezaStan((VELOCIDAD / 2) * direccion);
        hayAnimacion = true;
    }

    if (_instancia->animacionCamara) {
        _instancia->camara.orbita(0.5);
        hayAnimacion = true;
    }

    if (hayAnimacion) {
        glutPostRedisplay();
        glutTimerFunc(_instancia->timerAnimacion, timerFunc, 0);
    }
}

//AÑADIR PARA EL MENU
void igvInterfaz::inicializa_callbacks() {
    glutKeyboardFunc(keyboardFunc);
    glutSpecialFunc(specialFunc);
    glutReshapeFunc(reshapeFunc);
    glutDisplayFunc(displayFunc);
    glutMouseFunc(mouseFunc);
    glutMotionFunc(motionFunc);

    creamenu();
}

int igvInterfaz::get_ancho_ventana() {
    return ancho_ventana;
}

int igvInterfaz::get_alto_ventana() {
    return alto_ventana;
}

void igvInterfaz::set_ancho_ventana(int _ancho_ventana) {
    ancho_ventana = _ancho_ventana;
}

void igvInterfaz::set_alto_ventana(int _alto_ventana) {
    alto_ventana = _alto_ventana;
}