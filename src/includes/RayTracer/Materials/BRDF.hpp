#pragma once

#include "../Material.hpp"

class BRDF : public Material {
public:
    BRDF(const Color& albedo, 
         double roughness = 0.0,
         double metallic = 0.0);

    Color indirectColor(const Ray& incidentRay, 
                   [[maybe_unused]] const Vec3& hitPoint, 
                   const Vec3& normal, 
                   const Color& indirectCol,
                   const Color& reflectionCol ) const override;
    
    Color directColor([[maybe_unused]] const Vec3& hitPoint, 
                    const Vec3& normal,
                    const Ray& incidentRay,
                    const Vec3& lightDir,
                    [[maybe_unused]] const double& lightDist,
                    const Color& lightCol) const override;

    Ray reflectionRay([[maybe_unused]] const Ray& incidentRay, 
                        [[maybe_unused]] const Vec3& hitPoint, 
                        [[maybe_unused]] const Vec3& normal) const override;
};
