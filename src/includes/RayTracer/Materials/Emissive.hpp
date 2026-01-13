#pragma once

#include "../Material.hpp"

class Emissive : public Material {
public:
    Emissive(const Color& albedo, double emissionStrength);

    Color indirectColor([[maybe_unused]] const Ray& incidentRay, 
                   [[maybe_unused]] const Vec3& hitPoint, 
                   [[maybe_unused]] const Vec3& normal, 
                   [[maybe_unused]] const Color& indirectCol,
                   [[maybe_unused]] const Color& reflectionCol) const override;
};