# Trazador de rayos recursivo

Trazador de rayos (*ray tracer*) en C++ basado en el modelo de Whitted: iluminación de
Phong, sombras, reflexión y refracción con trazado recursivo. Escribe cada escena en un
archivo PNG y reparte el trabajo entre los núcleos del procesador con OpenMP.

Hecho para **Computación Gráfica y Ambientes Virtuales** (Ingeniería en Informática,
Instituto Universitario Aeronáutico, 2026).

![Escena de ejemplo](doc/escena-portada.png)

## Qué implementa

- **Geometría:** esferas, planos infinitos y triángulos.
- **Materiales:**
  - difuso con Phong (ambiental, difuso y especular);
  - tablero de ajedrez como textura procedural;
  - espejo o metal, con un rayo reflejado;
  - dieléctrico (vidrio o agua): refleja y refracta según la aproximación de Schlick
    a Fresnel, con reflexión interna total.
- **Luces puntuales** con atenuación por distancia y **sombras** con rayos de sombra.
- **Recursión** con profundidad máxima configurable.
- **Fondo** liso o en degradé de horizonte a cenit.
- **Supermuestreo** (N×N rayos por píxel) contra el escalonado de los bordes.
- **Corrección gamma** (2,2): se calcula en espacio lineal y se codifica al guardar.
- **Render en paralelo:** las filas se reparten entre núcleos con OpenMP.

## Compilar y usar

Requisitos: `g++`, `make`, GLM (`libglm-dev`) y OpenMP. No abre ninguna ventana, así que
no hace falta OpenGL; para escribir los PNG usa `stb_image_write`, que viene en
`third_party/`.

```sh
make                              # compila bin/rrt
./bin/rrt -l                      # lista las escenas
./bin/rrt 4                       # renderiza la escena 4 en escena-04.png
./bin/rrt 4 -ss 3 -r 1280 720     # en alta calidad: 3x3 rayos por píxel, 1280x720
./bin/rrt 0 -n                    # vista de normales como color
```

Otras opciones: `-o archivo.png` para elegir el nombre de la salida. La resolución por
defecto es 800×600.

## Escenas

| 2: Espejos paralelos | 3: Pasillo de espejos |
|---|---|
| ![Espejos paralelos](escena-02.png) | ![Pasillo de espejos](escena-03.png) |
| **4: Esferas de vidrio y de agua** | **8: Matrioska de vidrio** |
| ![Esferas de vidrio y de agua](escena-04.png) | ![Matrioska de vidrio](escena-08.png) |

Cada escena es una función `build_scene_NN(Scene&, Camera&)` en `src/escenas/`. Para
agregar una, se crea el archivo, se declara en `escenas.h` y se suma a la tabla de
`escenas.cpp`; el `Makefile` compila solo cualquier `.cpp` nuevo.

## Código

| Archivo | Contenido |
|---|---|
| `src/main.cpp` | Opciones, recorrido de los píxeles, supermuestreo y escritura de la imagen |
| `src/rt/scene.cpp` | El trazado recursivo: intersección más cercana, Phong, sombras y rayos secundarios |
| `src/rt/sphere.h`, `plane.h`, `triangle.h` | Intersección de cada geometría con un rayo |
| `src/rt/material.h`, `checker.h`, `mirror.h`, `dielectric.cpp` | Los materiales |
| `src/rt/camera.h`, `ray.h`, `light.h` | Cámara, rayo y luz puntual |
| `src/rt/image.cpp` | Corrección gamma y salida a PNG |
| `src/escenas/` | Una función por escena |

## Documentación

- `doc/RT.md`: el recorrido de un rayo paso a paso, de la cámara al color final.
- `LEEME.md`: la consigna del taller, con los pasos para construir el trazador.
- `soluciones-practico10/`: las escenas del Práctico 10.
