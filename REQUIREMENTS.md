# Requisitos y Guía de Instalación (Windows + VS Code)

Guía paso a paso para preparar el entorno, instalar las extensiones necesarias, compilar y ejecutar el proyecto de Informática Gráfica (South Park 3D en OpenGL / FreeGLUT).

---

## 1. Herramientas del sistema necesarias

Asegúrate de tener instalados y añadidos al **PATH de Windows**:

1. **Compilador C++:** Visual Studio Build Tools (MSVC) o MinGW-w64 (GCC/G++).
2. **CMake** (3.15 o superior).
3. **Python** (3.10 o superior) — necesario para instalar **Conan**.
   * Puedes instalarlo rápido desde la terminal con:
     ```cmd
     winget install Python.Python.3.12
     ```
   * *Si lo descargas manualmente desde python.org, marca la casilla **"Add python.exe to PATH"**.*
4. **Conan** (gestor de paquetes para FreeGLUT y OpenGL):
   ```cmd
   pip install conan
   conan profile detect --force
   ```

---

## 2. Extensiones de Visual Studio Code

Instala estas extensiones desde la pestaña de **Extensiones** (`Ctrl + Shift + X`):

* **C/C++** (`ms-vscode.cpptools`) — soporte de lenguaje, IntelliSense y depuración.
* **CMake Tools** (`ms-vscode.cmake-tools`) — integración y compilación con `CMakeLists.txt`.

*(Opcional)* **PowerShell** (`ms-vscode.powershell`) si editas o ejecutas `.vscode/build.ps1`.

---

## 3. Pasos para compilar y ejecutar

1. **Clonar o abrir el proyecto:**
   ```cmd
   git clone https://github.com/TU_USUARIO/practica-ig-south-park.git
   cd practica-ig-south-park
   ```
2. **Abrir en VS Code:**
   ```cmd
   code .
   ```
3. **Verificar la carpeta `.vscode/`:**
   Debe estar directamente en la raíz del proyecto (al mismo nivel que `CMakeLists.txt`, `pr2.cpp`, `stpark.png` e `instituto.png`) y contener:
   * `build.ps1`
   * `tasks.json`
   * `launch.json`
   * `c_cpp_properties.json`
   * `conanfile.txt`
4. **Compilar:**
   Pulsa **`Ctrl + Shift + B`** en VS Code para lanzar la tarea de compilación (`.vscode/build.ps1`), o compila manualmente desde terminal:
   ```cmd
   cmake -B build
   cmake --build build
   ```
5. **Ejecutar:**
   * Desde VS Code: pulsa **`F5`**.
   * Desde terminal (en la raíz `pr3graf/`):
     ```cmd
     build\pr2b.exe
     ```
6. **Cargar la textura de South Park:**
   En la ventana 3D, haz **clic derecho → Texturas → Textura 1** (o **Textura 2** para `instituto.png`).

---

## 4. Solución de problemas frecuentes

* **`'pip' o 'conan' no se reconoce como un comando`:** Cierra y vuelve a abrir VS Code tras instalar Python/Conan para que se recargue el `PATH`. Si `pip` no responde, prueba `py -m pip install conan`.
* **`ERROR: falta pr2.cpp`:** Comprueba que `pr2.cpp` está en la raíz junto a `CMakeLists.txt`.
* **El suelo aparece rojo en vez de la imagen:** Las texturas empiezan desactivadas por defecto; actívalas con **clic derecho → Texturas → Textura 1**. Si aun así no cargan, verifica en `igvEscena3D.cpp` si las rutas tienen `../stpark.png` o `stpark.png` respecto al directorio desde el que lanzas `pr2b.exe`.