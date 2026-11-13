#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <object.h>

/// Triángulo de vértices v0, v1, v2. Intersección de Möller-Trumbore: resuelve
/// o + t d = (1 - u - v) v0 + u v1 + v v2, con u = β y v = γ (coordenadas
/// baricéntricas). El punto está adentro si u >= 0, v >= 0 y u + v <= 1.
/// Es de dos caras: set_face orienta la normal hacia el lado del rayo, por lo
/// que el orden de los vértices no cambia la imagen
class Triangle : public Object {
public:
    Triangle(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2,
             std::shared_ptr<Material> m) :
        Object(std::move(m)), v0_(v0), e1_(v1 - v0), e2_(v2 - v0),
        n_(glm::normalize(glm::cross(v1 - v0, v2 - v0))) {}

    bool intersect(const Ray& r, Hit& out) const override {
        const glm::vec3 pvec = glm::cross(r.d(), e2_);
        const float det = glm::dot(e1_, pvec);
        if( glm::abs(det) < 1e-8f ) return false;      // rayo paralelo al plano
        const float inv_det = 1.0f / det;

        const glm::vec3 tvec = r.o() - v0_;
        const float u = glm::dot(tvec, pvec) * inv_det;
        if( u < 0.0f || u > 1.0f ) return false;

        const glm::vec3 qvec = glm::cross(tvec, e1_);
        const float v = glm::dot(r.d(), qvec) * inv_det;
        if( v < 0.0f || u + v > 1.0f ) return false;

        const float t = glm::dot(e2_, qvec) * inv_det;
        if( t <= EPSILON ) return false;

        out.t   = t;
        out.p   = r.at(t);
        out.mat = mat_.get();
        out.set_face(r, n_);
        return true;
    }

private:
    glm::vec3 v0_, e1_, e2_, n_;
};

#endif // TRIANGLE_H
