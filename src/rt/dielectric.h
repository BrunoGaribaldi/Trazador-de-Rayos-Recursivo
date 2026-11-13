#ifndef DIELECTRIC_H
#define DIELECTRIC_H

#include <material.h>

/// Dieléctrico (vidrio, agua): refleja con peso F y refracta con peso 1 - F,
/// con F de la aproximación de Schlick. De Phong sólo usa el brillo (ks y
/// shininess); no usa ka ni kd.
///
/// ior es relativo: índice del medio de adentro de la superficie dividido el de
/// afuera. Objeto macizo en aire: el del material. Superficie interior de una
/// esfera hueca de vidrio: 1/1.5. Burbuja de aire en agua: 1/1.33
class Dielectric : public Material {
public:
    float ior = 1.5f;           ///< índice de refracción relativo
    float transparency = 0.9f;  ///< fracción que deja pasar a un rayo de sombra

    glm::vec3 local(const Scene& scene, const Ray& r, const Hit& h) const override;
    int secondary(const Ray& in, const Hit& h, Secondary out[2]) const override;
    float shadow_transmission(void) const override { return transparency; }
};

#endif // DIELECTRIC_H
