#pragma once

#include "../Material.hpp"

class Diffuse : public Material {
public:
    Diffuse(const Color& albedo);

    Color indirectColor([[maybe_unused]] const Ray& incidentRay, 
                   [[maybe_unused]] const Vec3& hitPoint, 
                   [[maybe_unused]] const Vec3& normal, 
                   const Color& indirectCol,
                   const Color& reflectionCol ) const override;
    
    Color directColor([[maybe_unused]] const Vec3& hitPoint, 
                    const Vec3& normal,
                    const Ray& incidentRay,
                    const Vec3& lightDir,
                    [[maybe_unused]] const double& lightDist,
                    const Color& lightCol) const override;
};
