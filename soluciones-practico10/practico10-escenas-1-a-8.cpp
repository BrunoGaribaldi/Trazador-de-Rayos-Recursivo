// =============================================================================
// Práctico 10: soluciones de las escenas 1 a 8
//
// Todas verificadas: renderizadas con  ./bin/rrt N -r 1280 720 -ss 3  dan la
// misma imagen que las de referencia de la guía.
//
// Cómo usarlas: este archivo NO se compila (está fuera de src/). Para probar
// una escena, copiá su función a un archivo propio en src/escenas/ (por ej.
// src/escenas/e05-banco-indices.cpp) con los #include de abajo, declarala en
// escenas.h y agregala a la tabla de escenas.cpp.
// No copies el archivo entero a src/escenas/ si ya tenés tus propias escenas:
// habría dos build_scene_0N iguales y no linkea.
//
// Reglas que valen para TODAS las escenas (Parte 2 de la guía):
//   - Las luces se atenúan con att = (1, 0.12, 0.02): tercer argumento de Light.
//   - max_depth = 8.
//   - Si el enunciado da un parámetro, se escribe aunque parezca obvio: los
//     materiales arrancan con ka=0.02, kd=0.8, ks=0, shininess=32 (y kr=0.8 en
//     Mirror), y esos valores por defecto casi nunca son los del enunciado.
// =============================================================================

#include <memory>
#include <escenas.h>
#include <plane.h>       // Plane
#include <sphere.h>      // Sphere
#include <triangle.h>    // Triangle
#include <checker.h>     // Checker (Diffuse viene con escenas.h)
#include <mirror.h>      // Mirror
#include <dielectric.h>  // Dielectric


// =============================================================================
// Escena 1: Luces y sombras de colores
// Concepto: un rayo de sombra por cada luz. Tres luces de colores, cada una
// hace su propia sombra.
// =============================================================================
void build_scene_01(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(0.0f, 6.0f, 7.0f),     // ojo
                   glm::vec3(0.0f, 0.3f, 0.0f),     // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   45.0f);                          // fov vertical

    // fondo uniforme (0.02, 0.02, 0.02)
    scene.set_background(glm::vec3(0.02f));

    // piso: plano por (0,0,0) con normal (0,1,0). Diffuse sin brillo (ks = 0)
    auto piso = std::make_shared<Diffuse>();
    piso->ka = glm::vec3(0.02f);
    piso->kd = glm::vec3(0.8f);
    piso->ks = glm::vec3(0.0f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), piso));

    // esfera blanca: centro (0,1,0), radio 1
    auto blanca = std::make_shared<Diffuse>();
    blanca->ka = glm::vec3(0.02f);
    blanca->kd = glm::vec3(0.8f);
    blanca->ks = glm::vec3(0.3f);
    blanca->shininess = 30.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 1.0f, 0.0f), 1.0f, blanca));

    // luces: roja, verde y azul, a 120 grados entre sí y a la misma altura
    const glm::vec3 att(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(0.0f, 5.0f, -4.0f),   glm::vec3(2.4f, 0.0f, 0.0f), att)); // roja
    scene.add_light(Light(glm::vec3(-3.464f, 5.0f, 2.0f), glm::vec3(0.0f, 2.4f, 0.0f), att)); // verde
    scene.add_light(Light(glm::vec3(3.464f, 5.0f, 2.0f),  glm::vec3(0.0f, 0.0f, 2.4f), att)); // azul

    scene.set_max_depth(8U);
}


// =============================================================================
// Escena 2: Espejos paralelos
// Concepto: pérdida de energía en cada rebote. Cada copia de la esfera llega
// multiplicada por kr^n (n = cantidad de rebotes).
// =============================================================================
void build_scene_02(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(2.0f, 1.6f, 2.5f),     // ojo
                   glm::vec3(-6.0f, 0.7f, -1.5f),   // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   55.0f);                          // fov vertical

    // fondo uniforme
    scene.set_background(glm::vec3(0.02f, 0.02f, 0.03f));

    // piso: tablero. kd/ka = una casilla, kd2/ka2 = la otra, size = lado
    auto piso = std::make_shared<Checker>();
    piso->size = 0.5f;
    piso->kd   = glm::vec3(0.85f);
    piso->ka   = glm::vec3(0.05f);
    piso->kd2  = glm::vec3(0.1f);
    piso->ka2  = glm::vec3(0.006f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), piso));

    // espejos: sin Phong propio (ka = kd = ks = 0), solo reflejan con kr = 0.8.
    // Hay que poner los ceros: si no, quedan ka=0.02 y kd=0.8 por defecto.
    // Los dos espejos usan el mismo material ("mismo material que el izquierdo")
    auto espejo = std::make_shared<Mirror>();
    espejo->ka = glm::vec3(0.0f);
    espejo->kd = glm::vec3(0.0f);
    espejo->ks = glm::vec3(0.0f);
    espejo->kr = 0.8f;

    // espejo izquierdo: plano por (-2.5,0,0), normal (1,0,0)
    scene.add_object(std::make_shared<Plane>(glm::vec3(-2.5f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f), espejo));
    // espejo derecho: plano por (2.5,0,0), normal (-1,0,0)
    scene.add_object(std::make_shared<Plane>(glm::vec3(2.5f, 0.0f, 0.0f), glm::vec3(-1.0f, 0.0f, 0.0f), espejo));

    // esfera naranja: centro (0,0.7,-1), radio 0.7
    auto naranja = std::make_shared<Diffuse>();
    naranja->ka = glm::vec3(0.05f, 0.02f, 0.0f);
    naranja->kd = glm::vec3(0.9f, 0.45f, 0.05f);
    naranja->ks = glm::vec3(0.5f);
    naranja->shininess = 50.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 0.7f, -1.0f), 0.7f, naranja));

    // luz
    const glm::vec3 att(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(0.0f, 5.0f, 2.0f), glm::vec3(3.5f), att));

    // 8 para la imagen principal. Para las otras de referencia: 2U o 15U
    scene.set_max_depth(8U);
}


// =============================================================================
// Escena 3: Pasillo de espejos
// Concepto: rectángulos hechos con dos triángulos y una esfera espejo.
// =============================================================================
void build_scene_03(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(-2.0f, 2.0f, 7.5f),    // ojo
                   glm::vec3(3.0f, 1.4f, 0.0f),     // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   45.0f);                          // fov vertical

    // fondo uniforme
    scene.set_background(glm::vec3(0.02f, 0.03f, 0.08f));

    // piso: tablero
    auto piso = std::make_shared<Checker>();
    piso->size = 1.0f;
    piso->kd   = glm::vec3(0.7f);
    piso->ka   = glm::vec3(0.07f);
    piso->kd2  = glm::vec3(0.1f);
    piso->ka2  = glm::vec3(0.01f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), piso));

    // paredes: espejo casi sin Phong (kd = 0.02). Las dos usan el mismo material
    auto pared = std::make_shared<Mirror>();
    pared->ka = glm::vec3(0.0f);
    pared->kd = glm::vec3(0.02f);
    pared->ks = glm::vec3(0.0f);
    pared->kr = 0.9f;

    // Cada pared es un rectángulo de vértices a, b, c, d (en orden, recorriendo
    // el borde). Se arma con los triángulos a-b-c y a-c-d, que comparten la
    // diagonal a-c. El orden horario/antihorario no cambia la imagen.

    // pared izquierda (x = -3)
    glm::vec3 a_izq(-3.0f, 0.0f, 14.0f);
    glm::vec3 b_izq(-3.0f, 0.0f, -12.0f);
    glm::vec3 c_izq(-3.0f, 5.0f, -12.0f);
    glm::vec3 d_izq(-3.0f, 5.0f, 14.0f);
    scene.add_object(std::make_shared<Triangle>(a_izq, b_izq, c_izq, pared));   // a-b-c
    scene.add_object(std::make_shared<Triangle>(a_izq, c_izq, d_izq, pared));   // a-c-d

    // pared derecha (x = 3)
    glm::vec3 a_der(3.0f, 0.0f, 14.0f);
    glm::vec3 b_der(3.0f, 0.0f, -12.0f);
    glm::vec3 c_der(3.0f, 5.0f, -12.0f);
    glm::vec3 d_der(3.0f, 5.0f, 14.0f);
    scene.add_object(std::make_shared<Triangle>(a_der, b_der, c_der, pared));   // a-b-c
    scene.add_object(std::make_shared<Triangle>(a_der, c_der, d_der, pared));   // a-c-d

    // esfera roja: centro (0.2,1,0), radio 1
    auto roja = std::make_shared<Diffuse>();
    roja->ka = glm::vec3(0.08f, 0.01f, 0.01f);
    roja->kd = glm::vec3(0.75f, 0.08f, 0.06f);
    roja->ks = glm::vec3(0.5f);
    roja->shininess = 60.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.2f, 1.0f, 0.0f), 1.0f, roja));

    // esfera verde: centro (1.2,0.6,2.5), radio 0.6
    auto verde = std::make_shared<Diffuse>();
    verde->ka = glm::vec3(0.01f, 0.06f, 0.02f);
    verde->kd = glm::vec3(0.1f, 0.6f, 0.2f);
    verde->ks = glm::vec3(0.4f);
    verde->shininess = 40.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(1.2f, 0.6f, 2.5f), 0.6f, verde));

    // esfera espejo: centro (-1.3,0.9,-2.5), radio 0.9.
    // Tiene ks = 1 para que se vea el brillo de la luz: el rayo reflejado
    // nunca choca con una luz puntual, así que ese brillo solo lo da Phong
    auto esfera_espejo = std::make_shared<Mirror>();
    esfera_espejo->ka = glm::vec3(0.02f);
    esfera_espejo->kd = glm::vec3(0.1f);
    esfera_espejo->ks = glm::vec3(1.0f);
    esfera_espejo->shininess = 150.0f;
    esfera_espejo->kr = 0.85f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-1.3f, 0.9f, -2.5f), 0.9f, esfera_espejo));

    // luz
    const glm::vec3 att(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(0.0f, 9.0f, 5.0f), glm::vec3(4.0f), att));

    // 8 para la imagen principal. Para la otra de referencia: 1U
    scene.set_max_depth(8U);
}


// =============================================================================
// Escena 4: Esferas de vidrio y de agua
// Concepto: rayo refractado y sombra de objetos transparentes.
// =============================================================================
void build_scene_04(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(0.0f, 2.4f, 9.0f),     // ojo
                   glm::vec3(0.0f, 1.0f, 0.0f),     // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   40.0f);                          // fov vertical

    // fondo degradado: PRIMERO el horizonte, DESPUÉS el cenit
    scene.set_background(glm::vec3(0.55f, 0.65f, 0.8f),     // horizonte
                         glm::vec3(0.05f, 0.12f, 0.35f));   // cenit

    // piso: tablero blanco y azul
    auto piso = std::make_shared<Checker>();
    piso->size = 1.0f;
    piso->kd   = glm::vec3(0.75f);
    piso->ka   = glm::vec3(0.12f);
    piso->kd2  = glm::vec3(0.05f, 0.15f, 0.45f);
    piso->ka2  = glm::vec3(0.01f, 0.03f, 0.08f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), piso));

    // esfera de vidrio maciza: centro (-1.3,1.2,2.5), radio 1.2.
    // Dielectric no usa ka ni kd. A un rayo de sombra le deja pasar 0.8 * 0.8
    auto vidrio = std::make_shared<Dielectric>();
    vidrio->ior = 1.5f;
    vidrio->transparency = 0.8f;
    vidrio->ks = glm::vec3(1.0f);
    vidrio->shininess = 100.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-1.3f, 1.2f, 2.5f), 1.2f, vidrio));

    // esfera de agua maciza: centro (1.7,0.8,3), radio 0.8
    auto agua = std::make_shared<Dielectric>();
    agua->ior = 1.33f;
    agua->transparency = 0.9f;
    agua->ks = glm::vec3(1.0f);
    agua->shininess = 100.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(1.7f, 0.8f, 3.0f), 0.8f, agua));

    // esferas opacas: radio 0.8, ka = 0.1 * kd (se calcula DESPUÉS de poner kd)

    // roja
    auto roja = std::make_shared<Diffuse>();
    roja->kd = glm::vec3(0.75f, 0.1f, 0.08f);
    roja->ka = 0.1f * roja->kd;
    roja->ks = glm::vec3(0.4f);
    roja->shininess = 50.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-2.6f, 0.8f, -1.5f), 0.8f, roja));

    // amarilla
    auto amarilla = std::make_shared<Diffuse>();
    amarilla->kd = glm::vec3(0.85f, 0.6f, 0.05f);
    amarilla->ka = 0.1f * amarilla->kd;
    amarilla->ks = glm::vec3(0.4f);
    amarilla->shininess = 50.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-0.5f, 0.8f, -2.0f), 0.8f, amarilla));

    // verde
    auto verde = std::make_shared<Diffuse>();
    verde->kd = glm::vec3(0.1f, 0.55f, 0.2f);
    verde->ka = 0.1f * verde->kd;
    verde->ks = glm::vec3(0.4f);
    verde->shininess = 50.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(1.8f, 0.8f, -1.0f), 0.8f, verde));

    // luces
    const glm::vec3 att(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(-5.0f, 9.0f, 7.0f), glm::vec3(3.0f), att));   // luz 1
    scene.add_light(Light(glm::vec3(6.0f, 7.0f, 5.0f),  glm::vec3(2.0f), att));   // luz 2

    scene.set_max_depth(8U);
}


// =============================================================================
// Escena 5: Banco de índices de refracción
// Concepto: efecto del ior. Cuatro esferas iguales que solo cambian el ior:
// aire, agua, vidrio y diamante.
// =============================================================================
void build_scene_05(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(0.0f, 1.8f, 5.0f),     // ojo
                   glm::vec3(0.0f, 0.7f, 0.0f),     // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   45.0f);                          // fov vertical

    // fondo uniforme
    scene.set_background(glm::vec3(0.05f, 0.07f, 0.1f));

    // piso: tablero blanco y violeta
    auto piso = std::make_shared<Checker>();
    piso->size = 0.4f;
    piso->kd   = glm::vec3(0.85f);
    piso->ka   = glm::vec3(0.05f);
    piso->kd2  = glm::vec3(0.08f, 0.08f, 0.3f);
    piso->ka2  = glm::vec3(0.005f, 0.005f, 0.018f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), piso));

    // Las 4 esferas: centro (x, 0.8, 0), radio 0.7. Dielectric con ks = 1,
    // shininess = 150 y transparency = 0.9. Solo cambia el ior

    // aire: ior = 1 (no desvía los rayos)
    auto aire = std::make_shared<Dielectric>();
    aire->ior = 1.0f;
    aire->transparency = 0.9f;
    aire->ks = glm::vec3(1.0f);
    aire->shininess = 150.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-2.4f, 0.8f, 0.0f), 0.7f, aire));

    // agua: ior = 1.33
    auto agua = std::make_shared<Dielectric>();
    agua->ior = 1.33f;
    agua->transparency = 0.9f;
    agua->ks = glm::vec3(1.0f);
    agua->shininess = 150.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-0.8f, 0.8f, 0.0f), 0.7f, agua));

    // vidrio: ior = 1.5
    auto vidrio = std::make_shared<Dielectric>();
    vidrio->ior = 1.5f;
    vidrio->transparency = 0.9f;
    vidrio->ks = glm::vec3(1.0f);
    vidrio->shininess = 150.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.8f, 0.8f, 0.0f), 0.7f, vidrio));

    // diamante: ior = 2.42 (el que más desvía y más refleja)
    auto diamante = std::make_shared<Dielectric>();
    diamante->ior = 2.42f;
    diamante->transparency = 0.9f;
    diamante->ks = glm::vec3(1.0f);
    diamante->shininess = 150.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(2.4f, 0.8f, 0.0f), 0.7f, diamante));

    // luces
    const glm::vec3 att(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(-3.0f, 6.0f, 4.0f), glm::vec3(2.6f), att));   // luz 1
    scene.add_light(Light(glm::vec3(4.0f, 4.0f, 3.0f),  glm::vec3(1.0f), att));   // luz 2

    scene.set_max_depth(8U);
}


// =============================================================================
// Escena 6: Esfera maciza, hueca y burbuja
// Concepto: qué significa un ior menor que 1. El ior es relativo:
// (índice de ADENTRO de la superficie) / (índice de AFUERA).
// =============================================================================
void build_scene_06(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(0.0f, 2.2f, 6.0f),     // ojo
                   glm::vec3(0.0f, 0.8f, 0.0f),     // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   45.0f);                          // fov vertical

    // fondo uniforme
    scene.set_background(glm::vec3(0.05f, 0.07f, 0.1f));

    // piso: tablero blanco y verde
    auto piso = std::make_shared<Checker>();
    piso->size = 0.4f;
    piso->kd   = glm::vec3(0.85f);
    piso->ka   = glm::vec3(0.05f);
    piso->kd2  = glm::vec3(0.06f, 0.3f, 0.1f);
    piso->ka2  = glm::vec3(0.004f, 0.018f, 0.006f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), piso));

    // Todas las esferas: centro (x, 0.9, 0). Dielectric con ks = 1,
    // shininess = 150 y transparency = 0.9, salvo lo indicado

    // esfera maciza de vidrio: x = -2, radio 0.8, ior = 1.5
    auto maciza = std::make_shared<Dielectric>();
    maciza->ior = 1.5f;
    maciza->transparency = 0.9f;
    maciza->ks = glm::vec3(1.0f);
    maciza->shininess = 150.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-2.0f, 0.9f, 0.0f), 0.8f, maciza));

    // esfera HUECA = DOS esferas concéntricas en x = 0

    // superficie exterior: radio 0.8, ior = 1.5 (de aire a vidrio)
    auto hueca_ext = std::make_shared<Dielectric>();
    hueca_ext->ior = 1.5f;
    hueca_ext->transparency = 0.9f;
    hueca_ext->ks = glm::vec3(1.0f);
    hueca_ext->shininess = 150.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 0.9f, 0.0f), 0.8f, hueca_ext));

    // superficie interior: radio 0.768, ior = 1/1.5 (adentro aire, afuera
    // vidrio) y ks = 0 (la luz le llega refractada por la cáscara)
    auto hueca_int = std::make_shared<Dielectric>();
    hueca_int->ior = 1.0f / 1.5f;
    hueca_int->transparency = 0.9f;
    hueca_int->ks = glm::vec3(0.0f);
    hueca_int->shininess = 150.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 0.9f, 0.0f), 0.768f, hueca_int));

    // burbuja de aire en agua: x = 2, radio 0.8, ior = 1/1.33
    // (adentro aire, afuera agua). Funciona como lente divergente
    auto burbuja = std::make_shared<Dielectric>();
    burbuja->ior = 1.0f / 1.33f;
    burbuja->transparency = 0.9f;
    burbuja->ks = glm::vec3(1.0f);
    burbuja->shininess = 150.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(2.0f, 0.9f, 0.0f), 0.8f, burbuja));

    // luces
    const glm::vec3 att(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(-3.0f, 6.0f, 4.0f), glm::vec3(2.6f), att));   // luz 1
    scene.add_light(Light(glm::vec3(4.0f, 4.0f, 3.0f),  glm::vec3(1.0f), att));   // luz 2

    scene.set_max_depth(8U);
}


// =============================================================================
// Escena 7: La piscina
// Concepto: la reflectancia (F de Schlick) depende del ángulo. Cerca de la
// cámara el agua deja ver el fondo; a lo lejos refleja casi todo.
// =============================================================================
void build_scene_07(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(0.0f, 0.9f, 6.0f),     // ojo
                   glm::vec3(0.0f, 0.35f, -4.0f),   // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   50.0f);                          // fov vertical

    // fondo uniforme celeste
    scene.set_background(glm::vec3(0.35f, 0.55f, 0.8f));

    // fondo de la piscina: tablero en y = -1
    auto baldosas = std::make_shared<Checker>();
    baldosas->size = 0.5f;
    baldosas->kd   = glm::vec3(0.85f);
    baldosas->ka   = glm::vec3(0.05f);
    baldosas->kd2  = glm::vec3(0.08f, 0.3f, 0.55f);
    baldosas->ka2  = glm::vec3(0.005f, 0.02f, 0.035f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), baldosas));

    // superficie del agua: plano dieléctrico en y = 0.
    // OJO: en un Dielectric la normal SÍ importa, apunta hacia "afuera" (el
    // aire). Con (0,1,0) el agua queda abajo; con (0,-1,0) quedaría arriba.
    auto agua = std::make_shared<Dielectric>();
    agua->ior = 1.33f;
    agua->transparency = 0.9f;
    agua->ks = glm::vec3(1.0f);
    agua->shininess = 300.0f;
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), agua));

    // esfera roja: centro (0.2,0.7,1.5), radio 0.5 (cerca de la cámara)
    auto roja = std::make_shared<Diffuse>();
    roja->ka = glm::vec3(0.04f, 0.0f, 0.0f);
    roja->kd = glm::vec3(0.8f, 0.1f, 0.1f);
    roja->ks = glm::vec3(0.4f);
    roja->shininess = 40.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.2f, 0.7f, 1.5f), 0.5f, roja));

    // esfera amarilla: centro (-4.5,2.2,-16), radio 2 (lejos)
    auto amarilla = std::make_shared<Diffuse>();
    amarilla->ka = glm::vec3(0.04f, 0.04f, 0.0f);
    amarilla->kd = glm::vec3(0.85f, 0.75f, 0.1f);
    amarilla->ks = glm::vec3(0.4f);
    amarilla->shininess = 40.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-4.5f, 2.2f, -16.0f), 2.0f, amarilla));

    // esfera verde: centro (4,1.6,-11), radio 1.4 (lejos)
    auto verde = std::make_shared<Diffuse>();
    verde->ka = glm::vec3(0.0f, 0.04f, 0.0f);
    verde->kd = glm::vec3(0.1f, 0.7f, 0.2f);
    verde->ks = glm::vec3(0.4f);
    verde->shininess = 40.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(4.0f, 1.6f, -11.0f), 1.4f, verde));

    // luz (una sola, bien fuerte y levemente amarilla)
    const glm::vec3 att(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(-6.0f, 10.0f, 4.0f), glm::vec3(13.5f, 13.5f, 12.6f), att));

    scene.set_max_depth(8U);
}


// =============================================================================
// Escena 8: Matrioshka de vidrio
// Concepto: profundidad del árbol de rayos y su costo. Tres cáscaras huecas
// (= 6 esferas) una dentro de otra y un núcleo rojo en el centro.
// =============================================================================
void build_scene_08(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(0.0f, 2.0f, 6.0f),     // ojo
                   glm::vec3(0.0f, 1.5f, 0.0f),     // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   45.0f);                          // fov vertical

    // fondo uniforme
    scene.set_background(glm::vec3(0.05f, 0.07f, 0.1f));

    // piso: tablero blanco y violeta
    auto piso = std::make_shared<Checker>();
    piso->size = 0.4f;
    piso->kd   = glm::vec3(0.85f);
    piso->ka   = glm::vec3(0.05f);
    piso->kd2  = glm::vec3(0.08f, 0.08f, 0.3f);
    piso->ka2  = glm::vec3(0.005f, 0.005f, 0.018f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), piso));

    // Todas las cáscaras tienen centro (0, 1.6, 0). Cada cáscara hueca son dos
    // esferas: una exterior (de aire a vidrio) y una interior (de vidrio a aire).
    // Las 3 exteriores comparten material, y las 3 interiores también.

    // material de las superficies exteriores
    auto vidrio_ext = std::make_shared<Dielectric>();
    vidrio_ext->ior = 1.5f;
    vidrio_ext->transparency = 0.9f;
    vidrio_ext->ks = glm::vec3(1.0f);
    vidrio_ext->shininess = 150.0f;

    // material de las superficies interiores: ior = 1/1.5 y ks = 0
    auto vidrio_int = std::make_shared<Dielectric>();
    vidrio_int->ior = 1.0f / 1.5f;
    vidrio_int->transparency = 0.9f;
    vidrio_int->ks = glm::vec3(0.0f);

    // cáscara grande: radios 1.5 (exterior) y 1.44 (interior)
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 1.6f, 0.0f), 1.5f,  vidrio_ext));
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 1.6f, 0.0f), 1.44f, vidrio_int));

    // cáscara mediana: radios 1 (exterior) y 0.96 (interior)
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 1.6f, 0.0f), 1.0f,  vidrio_ext));
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 1.6f, 0.0f), 0.96f, vidrio_int));

    // cáscara chica: radios 0.6 (exterior) y 0.576 (interior)
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 1.6f, 0.0f), 0.6f,   vidrio_ext));
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 1.6f, 0.0f), 0.576f, vidrio_int));

    // núcleo rojo: radio 0.3
    auto nucleo = std::make_shared<Diffuse>();
    nucleo->ka = glm::vec3(0.05f, 0.0f, 0.0f);
    nucleo->kd = glm::vec3(0.85f, 0.08f, 0.05f);
    nucleo->ks = glm::vec3(0.5f);
    nucleo->shininess = 40.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(0.0f, 1.6f, 0.0f), 0.3f, nucleo));

    // luces
    const glm::vec3 att(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(-3.0f, 6.0f, 4.0f), glm::vec3(2.8f), att));   // luz 1
    scene.add_light(Light(glm::vec3(4.0f, 4.0f, 3.0f),  glm::vec3(1.0f), att));   // luz 2

    // Las imágenes de referencia usan 3U, 6U, 8U y 12U. Con 12 tarda bastante:
    // probá primero a baja resolución (-r 640 360 -ss 1)
    scene.set_max_depth(8U);
}
