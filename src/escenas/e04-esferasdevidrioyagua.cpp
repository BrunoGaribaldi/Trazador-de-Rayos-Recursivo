// src/escenas/e01-sombras-color.cpp
#include <memory>
#include <escenas.h>
#include <plane.h>
#include <sphere.h>
#include <checker.h>
#include <mirror.h>
#include <dielectric.h>
void build_scene_04(Scene& scene, Camera& camera)
{
    camera.look_at(glm::vec3(0.0f, 2.4f, 9.0f), // ojo
                   glm::vec3(0.0f, 1.0f, 0.0f), // hacia donde mira
                   glm::vec3(0.0f, 1.0f, 0.0f), // arriba
                   40.0f);                      // fov vertical
                                      
                                      
    scene.set_background(glm::vec3(0.55f, 0.65f, 0.8f), glm::vec3(0.05f, 0.12f, 0.35f));                            

    //piso
    auto floor = std::make_shared<Checker>();
    floor->size = 1.0f;
    floor->kd   = glm::vec3(0.75f);   
    floor->ka   = glm::vec3(0.12f);
    floor->kd2  = glm::vec3(0.05f, 0.15f, 0.45f);    
    floor->ka2  = glm::vec3(0.01f, 0.03f, 0.08f);
    scene.add_object(std::make_shared<Plane>(glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), floor));

    //esfera de vidrio maciza
    auto  esfera = std::make_shared<Dielectric>();
    esfera->ior = 1.5f;
    esfera->transparency = 0.8f;
    esfera->ks = glm::vec3(1.0f);
    esfera->shininess = 100.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-1.3f, 1.2f, 2.5f), 1.2f, esfera));

    // esfera maciza de agua
    auto  esferaa = std::make_shared<Dielectric>();
    esferaa->ior = 1.33f;
    esferaa->transparency = 0.9f;
    esferaa->ks = glm::vec3(1.0f);
    esferaa->shininess = 100.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(1.7f, 0.8f, 3.0f), 0.8f, esferaa));

    // esferita roja
    auto  esfera1 = std::make_shared<Diffuse>();
    esfera1->kd = glm::vec3(0.75f, 0.1f, 0.08f);
    esfera1->ka = 0.1f * esfera1->kd;
    esfera1->ks = glm::vec3(0.4f);
    esfera1->shininess = 50.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-2.6f, 0.8f, -1.5f), 0.8f, esfera1));

    // esferita amarilla
    auto  esfera2 = std::make_shared<Diffuse>();
    esfera2->kd = glm::vec3(0.85f, 0.6f, 0.05f);
    esfera2->ka = 0.1f * esfera2->kd;
    esfera2->ks = glm::vec3(0.4f);
    esfera2->shininess = 50.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(-0.5f, 0.8f, -2.0f), 0.8f, esfera2));

    // esferita verde
    auto  esfera3 = std::make_shared<Diffuse>();
    esfera3->kd = glm::vec3(0.1f, 0.55f, 0.2f);
    esfera3->ka = 0.1f * esfera3->kd;
    esfera3->ks = glm::vec3(0.4f);
    esfera3->shininess = 50.0f;
    scene.add_object(std::make_shared<Sphere>(glm::vec3(1.8f, 0.8f, -1.0f), 0.8f, esfera3));



    //luz
    const glm::vec3 att(1.0f, 0.12f, 0.02f);

    scene.add_light(Light(glm::vec3(-5.0f, 9.0f, 7.0f), glm::vec3(3.0f, 3.0f, 3.0f), att));

    scene.add_light(Light(glm::vec3(6.0f, 7.0f, 5.0f), glm::vec3(2.0f, 2.0f, 2.0f), att));

    scene.set_max_depth(8U);
}