# Visualizador de Campos Escalares y Vectoriales en OpenGL

Este proyecto implementa un visualizador interactivo para campos escalares y vectoriales en 3D. La visualización utiliza un grid configurable sobre el cual se muestran funciones matemáticas y sus gradientes. El sistema permite modificar tamaño, resolución, densidad, modo de render y colormaps en tiempo real.

---

## Características principales

* Campo escalar mostrado mediante color por altura.

* Colormaps disponibles: Rainbow, Viridis, CoolWarm.

* Campo vectorial basado en el gradiente de la función escalar.

* Modos de vector field: líneas (flechas simples) o glifos (flechas con punta).

* Grid dinámico con controles para tamaño, resolución y densidad.

* Funciones matemáticas seleccionables.

* Cámara automática ajustada al modelo.

* Ejes globales y móviles opcionales.

---

## Funciones matemáticas disponibles

* cos(x) + sin(z)

* exp( -k(x² + z²) )

* sin( freq * sqrt(x² + z²) )

---

## Dependencias
El proyecto utiliza las siguientes librerías:

* **OpenGL**
* **GLFW**
* **GLEW**
* **GLM**
* Compilador C++ compatible con **C++20**
* CMAKE versión **3.24** o superior

---

## Compilación y ejecución
Desde la carpeta raíz del proyecto:

```bash
mkdir build
cd build
cmake ..
make
./visualizadorFunciones
```
---


## Controles del visualizador

| Tecla | Acción                         |
| :---  | :---                           |
| X     | Rotar sobre eje X              |
| Y     | Rotar sobre eje Y              |
| Z     | Rotar sobre eje Z              |
| N     | Siguiente grid          |
| P     | Grid anterior           |
| 1     | Modo `GL_POINTS`               |
| 2     | Modo `GL_LINES`                |
| 3     | Modo `GL_TRIANGLES`            |
| 4     | Colormap Rainbow               |
| 5     | Colormap Viridis               |
| 6     | Colormap CoolWarm              |
| 7     | Campo vectorial: Flechas simples |
| 8     | Campo vectorial: Glifos        |
| 9     | Campo vectorial: Oculto        |
| F1    | Zoom in                        |
| F2    | Zoom out                       |
| F3    | Disminuir tamaño del grid      |
| F4    | Aumentar tamaño del grid       |
| Flecha izquierda  | Disminuir resolución del grid   |
| Flecha derecha   | Aumentar resolución del grid    |
| Flecha arriba    | Aumentar densidad del grid      |
| Flecha abajo     | Disminuir densidad del grid     |
| H     | Mostrar/Ocultar ejes principales |
| J     | Mostrar/Ocultar ejes móviles     |
| ESC   | Cerrar ventana                 |

---