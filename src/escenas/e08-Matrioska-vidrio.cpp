// Escena 0: corresponde al taller 1, iluminación local con sombras.
//
// Base para la composición de la imagen "Spheres and Checkerboard" (Whitted,
// 1980). Lo que se construye en el taller 1: un plano infinito con tablero y dos
// esferas difusas con brillo de Phong, iluminadas por una luz puntual que hace
// sombra. En la imagen de Whitted el piso es un rectángulo finito, la esfera
// de adelante es de vidrio y la de atrás, un espejo.

#include <memory>
#include <escenas.h>
#include <plane.h>
#include <sphere.h>
#include <checker.h>
#include <mirror.h>
#include <dielectric.h>

void build_scene_08(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(0.0f, 2.0f, 6.0f),     // ojo
                   glm::vec3(0.0f, 1.5f, 0.0f),     // hacia dónde mira     
                   glm::vec3(0.0f, 1.0f, 0.0f),     // arriba
                   45.0f);                          // fov vertical [grados]

    // Celeste (valores lineales; aproximadamente (25,160,200) después de la gamma)
    scene.set_background(glm::vec3(0.05f, 0.07f, 0.1f));

    // --- Materiales -----------------------------------------------------------

    auto floor = std::make_shared<Checker>();
    floor->size = 0.4f;
    floor->kd   = glm::vec3(0.85f);   
    floor->ka   = glm::vec3(0.05f);
    floor->kd2  = glm::vec3(0.08f, 0.08f, 0.3f);    // amarillo
    floor->ka2  = glm::vec3(0.005f, 0.005f, 0.018f);

    const glm::vec3 centro = glm::vec3(0.0f, 1.6f, 0.0f);
    
    // superficies exteriores.
    auto exterior = std::make_shared<Dielectric>();
    exterior->ior = 1.5f;
    exterior->transparency = 0.9f;
    exterior->ks = glm::vec3(1.0f); 
    exterior->shininess = 150;

    //superficies interiores.
    auto interior = std::make_shared<Dielectric>();
    interior->ior = 1/1.5f;
    interior->transparency = 0.9f;
    interior->ks = glm::vec3(0.0f); 

    //nucleo
    auto nucleo = std::make_shared<Diffuse>();
    nucleo->kd   = glm::vec3(0.85f, 0.08f, 0.05f);   
    nucleo->ka   = glm::vec3(0.05f, 0.0f, 0.0f);
    nucleo->ks   = glm::vec3(0.5f,0.5f, 0.5f);
    nucleo->shininess = 40;

    // --- Geometría ------------------------------------------------------------

    //piso
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), floor));

    //exteriores
    scene.add_object(std::make_shared<Sphere>(centro, 1.5f, exterior));
    scene.add_object(std::make_shared<Sphere>(centro, 1.0f, exterior));
    scene.add_object(std::make_shared<Sphere>(centro, 0.6f, exterior));

    //interiores
    scene.add_object(std::make_shared<Sphere>(centro, 1.44f, interior));
    scene.add_object(std::make_shared<Sphere>(centro, 0.96f, interior));
    scene.add_object(std::make_shared<Sphere>(centro, 0.576f,interior));

    //nucleo
    scene.add_object(std::make_shared<Sphere>(centro, 0.3f, nucleo));

    // --- Luces ----------------------------------------------------------------
    const glm::vec3 fatt = glm::vec3(1.0f, 0.12f, 0.02f);
    scene.add_light(Light(glm::vec3(-3.0f, 6.0f, 4.0f), glm::vec3(2.8f), fatt));
    scene.add_light(Light(glm::vec3(4.0f, 4.0f, 3.0f), glm::vec3(1.0f), fatt));

    scene.set_max_depth(8U);

}
