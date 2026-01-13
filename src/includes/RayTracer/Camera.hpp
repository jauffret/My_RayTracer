#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "../Utils/Vectors.hpp"
#include "Ray.hpp"

class Camera {
public:
    // Constructeurs et destructeur
    Camera();
    Camera(const Vec3& position, const Vec3& lookAt, const Vec3& up, double fov, double aspectRatio, double near = 0.1f, double far = 1000.0f);
    ~Camera();

    // Méthodes de configuration
    void setPosition(const Vec3& position);
    void setLookAt(const Vec3& lookAt);
    void setUp(const Vec3& up);
    void setFov(double fov);
    void setAspectRatio(double aspectRatio);
    void setNearFar(double near, double far);
    
    // Méthodes de mouvement
    void moveForward(double distance);
    void moveRight(double distance);
    void moveUp(double distance);
    void rotate(double yaw, double pitch);
    
    // Méthodes d'accès
    const Vec3& getPosition() const { return m_position; }
    const Vec3& getForward() const { return m_forward; }
    const Vec3& getUp() const { return m_up; }
    const Vec3& getRight() const { return m_right; }
    double getFov() const { return m_fov; }
    double getAspectRatio() const { return m_aspectRatio; }
    double getNear() const { return m_near; }
    double getFar() const { return m_far; }
    
    // Méthodes spécifiques au ray tracing
    Ray generateRay(double u, double v) const;
    Ray generateRay(int x, int y, int width, int height) const;
    
    // Mise à jour des vecteurs de la caméra
    void updateVectors();

private:
    Vec3 m_position;    // Position de la caméra
    Vec3 m_forward;     // Direction vers laquelle la caméra regarde (normalisée)
    Vec3 m_up;          // Vecteur "haut" de la caméra (normalisé)
    Vec3 m_right;       // Vecteur "droite" de la caméra (normalisé)
    double m_fov;        // Champ de vision vertical en degrés
    double m_aspectRatio; // Ratio largeur/hauteur
    double m_near;       // Distance du plan proche
    double m_far;        // Distance du plan lointain
    
    // Angles d'orientation (en radians)
    double m_yaw;        // Rotation autour de l'axe Y (gauche/droite)
    double m_pitch;      // Rotation autour de l'axe X (haut/bas)
};

#endif // CAMERA_HPP