#include "../includes/RayTracer/Light.hpp"

Light::Light() : m_position(0.0f, 0.0f, 0.0f), m_color(1.0f, 1.0f, 1.0f), m_intensity(1.0f) {}

Light::Light(const Vec3& position, const Color& color, double intensity) 
    : m_position(position), m_color(color), m_intensity(intensity) {}

Light::~Light() {}

const Vec3& Light::getPosition() const {
    return m_position;
}

void Light::setPosition(const Vec3& position) {
    m_position = position;
}

const Color& Light::getColor() const {
    return m_color;
}

void Light::setColor(const Color& color) {
    m_color = color;
}

double Light::getIntensity() const {
    return m_intensity;
}

void Light::setIntensity(double intensity) {
    m_intensity = intensity;
}
