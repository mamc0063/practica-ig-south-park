# Práctica de Informática Gráfica — Escena 3D South Park (OpenGL / FreeGLUT)

Proyecto de Informática Gráfica (UJA) desarrollado en **C++** con **OpenGL**, **FreeGLUT** y **LodePNG**. Implementa un personaje articulado 3D (Stan, de *South Park*), iluminación dinámica, materiales, primitivas geométricas y carga de texturas bajo demanda sobre el escenario.

![Vista de la escena 3D](docs/captura.jpg)

---

## Características principales

* **Modelo articulado 3D (`igvMunecoArticulado`):** Personaje jerárquico con rotación independiente de cabeza, brazo derecho y brazo izquierdo.
* **Sistema de cámaras (`igvCamara`):** Control de punto de vista y proyección.
* **Iluminación y materiales (`igvFuenteLuz`, `igvMaterial`):** Luz ambiente, direccional, puntual y foco/cono configurables en tiempo real, con sombreado plano y Gouraud.
* **Texturas bajo demanda (`igvTextura` + `lodepng`):**
  * `stpark.png` (escenario South Park)
  * `instituto.png` (fondo instituto)
  * Tablero de ajedrez procedural
  * Filtros `NEAREST` y `LINEAR` para magnificación y minificación.
* **Menú contextual interactivo (`igvInterfaz`):** Accesible con **clic derecho** dentro de la ventana 3D.

---

## Estructura del proyecto

```text
pr3graf/
├── CMakeLists.txt
├── pr2.cpp                     # Punto de entrada (main)
├── igvCamara.cpp / .h
├── igvCilindro.cpp / .h
├── igvColor.cpp / .h
├── igvEscena3D.cpp / .h        # Escena, materiales y carga de texturas
├── igvEsfera.cpp / .h
├── igvFuenteLuz.cpp / .h
├── igvInterfaz.cpp / .h        # Teclado, ratón y menú contextual
├── igvMaterial.cpp / .h
├── igvMunecoArticulado.cpp / .h
├── igvPunto3D.cpp / .h
├── igvTextura.cpp / .h
├── igvToroide.cpp / .h
├── Mallas.cpp / .h
├── lodepng.cpp / .h
├── stpark.png                  # Textura 1 (escenario South Park)
├── instituto.png               # Textura 2 (instituto)
├── REQUIREMENTS.md             # Guía de instalación paso a paso
└── .vscode/                    # Configuración de VS Code
