#ifndef MATERIAL_H
#define MATERIAL_H

#include <glm/glm.hpp>

#include <hit.h>
#include <ray.h>

class Scene;

/// Iluminación local de Phong separada en sus tres términos, para que cada
/// material pueda hacer uso del que necesite
struct LocalTerms {
    glm::vec3 ambient  = glm::vec3(0.0f);
    glm::vec3 diffuse  = glm::vec3(0.0f);
    glm::vec3 specular = glm::vec3(0.0f);

    glm::vec3 total(void) const { return ambient + diffuse + specular; }
};

/// Rayo secundario que genera un material (reflejado o refractado) y el peso
/// con el que su color entra en el del punto:  I = I_local + suma(w_i * I(rayo_i))
struct Secondary {
    Ray ray;
    float weight = 0.0f;
};

/// Clase base de los materiales: los coeficientes del modelo de iluminación de
/// Phong y las tres preguntas que responde cada material:
///   local()                qué parte de Phong usa
///   secondary()            qué rayos secundarios genera y con qué peso
///   shadow_transmission()  qué fracción de luz deja pasar a un rayo de sombra
/// Las implementaciones por defecto son las del material difuso
class Material {
public:
    glm::vec3 ka = glm::vec3(0.02f);    ///< ambiente
    glm::vec3 kd = glm::vec3(0.8f);     ///< difuso
    glm::vec3 ks = glm::vec3(0.0f);     ///< especular (brillo de Phong)
    float shininess = 32.0f;            ///< exponente de Phong

    virtual ~Material() = default;

    /// Coeficientes en el punto p: una textura los hace variar con p
    virtual glm::vec3 ka_at(const glm::vec3& /*p*/) const { return ka; }
    virtual glm::vec3 kd_at(const glm::vec3& /*p*/) const { return kd; }

    /// Iluminación local en un punto. Le pide a la escena los términos de
    /// Phong (que trazan los rayos de sombra)
    virtual glm::vec3 local(const Scene& scene, const Ray& r, const Hit& h) const;

    /// Rayos secundarios: los escribe en out y devuelve cuántos son (0, 1 o 2).
    /// Difuso: ninguno
    virtual int secondary(const Ray& /*in*/, const Hit& /*h*/, Secondary /*out*/[2]) const {
        return 0;
    }

    /// Fracción de la luz que deja pasar cada superficie que cruza un rayo de
    /// sombra. Opaco: 0
    virtual float shadow_transmission(void) const { return 0.0f; }
};

/// Difuso: Phong completo. Es el comportamiento de la clase base; la clase
/// existe para que la escena diga qué material usa
class Diffuse : public Material {};

#endif // MATERIAL_H
