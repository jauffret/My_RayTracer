#include "../includes/RayTracer/Camera.hpp"
#include "../includes/Utils/Random.hpp"
#include <cmath>

// Constantes
constexpr double PI = 3.14159265358979323846f;
constexpr double DEG_TO_RAD = PI / 180.0f;
constexpr double RAD_TO_DEG = 180.0f / PI;

// Constructeurs et destructeur
Camera::Camera() 
    : m_position(0.0f, 0.0f, 0.0f),
      m_forward(0.0f, 0.0f, -1.0f),
      m_up(0.0f, 1.0f, 0.0f),
      m_right(1.0f, 0.0f, 0.0f),
      m_fov(60.0f),
      m_aspectRatio(1.0f),
      m_near(0.1f),
      m_far(1000.0f),
      m_yaw(-90.0f * DEG_TO_RAD),
      m_pitch(0.0f)
{
    updateVectors();
}

Camera::Camera(const Vec3& position, const Vec3& lookAt, const Vec3& up, double fov, double aspectRatio, double near, double far)
    : m_position(position),
      m_fov(fov),
      m_aspectRatio(aspectRatio),
      m_near(near),
      m_far(far)
{
    // Calculer la direction vers laquelle la caméra regarde
    m_forward = (lookAt - position).normalized();
    
    // Calculer le vecteur droit (perpendiculaire à forward et up)
    m_right = m_forward.cross(up).normalized();
    m_up = m_right.cross(m_forward).normalized();
    
    // Calculer les angles d'orientation à partir de la direction
    m_yaw = atan2(m_forward.z, m_forward.x);
    m_pitch = asin(m_forward.y);
}

Camera::~Camera() {

}

void Camera::setPosition(const Vec3& position) {
    m_position = position;
}

void Camera::setLookAt(const Vec3& lookAt) {
    m_forward = (lookAt - m_position).normalized();
    
    // Mettre à jour les autres vecteurs
    updateVectors();
    
    // Mettre à jour les angles
    m_yaw = atan2(m_forward.z, m_forward.x);
    m_pitch = asin(m_forward.y);
}

void Camera::setUp(const Vec3& up) {
    // Calculer le vecteur droit (perpendiculaire à forward et up)
    m_right = m_forward.cross(up).normalized();
    
    // Recalculer le vecteur haut pour qu'il soit perpendiculaire à forward et right
    m_up = m_right.cross(m_forward).normalized();
}

void Camera::setFov(double fov) {
    m_fov = fov;
}

void Camera::setAspectRatio(double aspectRatio) {
    m_aspectRatio = aspectRatio;
}

void Camera::setNearFar(double near, double far) {
    m_near = near;
    m_far = far;
}

void Camera::moveForward(double distance) {
    m_position += m_forward * distance;
}

void Camera::moveRight(double distance) {
    m_position += m_right * distance;
}

void Camera::moveUp(double distance) {
    m_position += m_up * distance;
}

void Camera::rotate(double yaw, double pitch) {
    // Convertir les angles de degrés en radians
    double yawRad = yaw * DEG_TO_RAD;
    double pitchRad = pitch * DEG_TO_RAD;
    
    // Mettre à jour les angles
    m_yaw += yawRad;
    m_pitch += pitchRad;
    
    // Limiter le pitch pour éviter le gimbal lock
    if (m_pitch > PI / 2.0f - 0.01f)
        m_pitch = PI / 2.0f - 0.01f;
    if (m_pitch < -PI / 2.0f + 0.01f)
        m_pitch = -PI / 2.0f + 0.01f;
    
    // Mettre à jour les vecteurs de la caméra
    updateVectors();
}

void Camera::updateVectors() {
    // Calculer la direction à partir des angles d'orientation
    m_forward.x = cos(m_yaw) * cos(m_pitch);
    m_forward.y = sin(m_pitch);
    m_forward.z = sin(m_yaw) * cos(m_pitch);
    m_forward = m_forward.normalized();
    
    // Recalculer les vecteurs right et up
    m_right = Vec3(0.0f, 1.0f, 0.0f).cross(m_forward).normalized();
    m_up = m_forward.cross(m_right).normalized();
}

Ray Camera::generateRay(double u, double v) const {
    // u et v sont des coordonnées normalisées dans [0,1]
    // Convertir en coordonnées dans [-1,1]
    double x = 2.0f * u - 1.0f;
    double y = 1.0f - 2.0f * v;  // Inverser y pour que (0,0) soit en haut à gauche
    
    // Ajuster en fonction du champ de vision et du aspect ratio
    double tanHalfFov = tan(m_fov * 0.5f * DEG_TO_RAD);
    x *= tanHalfFov * m_aspectRatio;
    y *= tanHalfFov;
    
    // Calculer la direction du rayon dans l'espace de la caméra
    Vec3 rayDir = m_forward + m_right * x + m_up * y;

    // Ajout d'aleatoire pour l'anti-aliasing. est lourd, A optimiser plus tard
    //rayDir += Random::getVec3OnUnitSphere() * 0.001f;

    rayDir = rayDir.normalized();
    
    // Créer et retourner le rayon
    return Ray(m_position, rayDir);
}

Ray Camera::generateRay(int x, int y, int width, int height) const {
    // Convertir les coordonnées en pixels en coordonnées normalisées
    double u = static_cast<double>(x) / static_cast<double>(width);
    double v = static_cast<double>(y) / static_cast<double>(height);
    
    // Utiliser la méthode existante pour générer le rayon
    return generateRay(u, v);
}
