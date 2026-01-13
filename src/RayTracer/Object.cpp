#include "../includes/RayTracer/Object.hpp"

Object::Object() : m_position(0.0f, 0.0f, 0.0f), m_material(nullptr) {}

Object::~Object() {}

const Vec3& Object::getPosition() const {
    return m_position;
}

void Object::setPosition(const Vec3& position) {
    m_position = position;
}

Material* Object::getMaterial() const {
    return m_material;
}

void Object::setMaterial(Material* material) {
    m_material = material;
}
