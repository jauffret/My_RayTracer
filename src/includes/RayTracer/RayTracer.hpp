#ifndef RAYTRACER_HPP
#define RAYTRACER_HPP

#include <vector>
#include <memory>
#include <atomic>
#include "Ray.hpp"
#include "../Utils/Color.hpp"
#include "Object.hpp"
#include "Light.hpp"
#include "../Utils/Int2.hpp"

class Camera;
class FrameBuffer;

// Déclaration des fonctions
Color ray_color(const Ray& ray, int depth = 0);
void RayTracingLoop(int iterations = 1, int size_per_thread = 255);

// Variables externes
extern std::vector<std::shared_ptr<Object>> g_objects;
extern std::vector<std::shared_ptr<Light>> g_lights;
extern std::atomic<bool> g_isRendering;
extern std::atomic<bool> g_stopRendering;
extern std::atomic<int> g_framesToRender;
extern std::atomic<int> g_sectionSize;
extern std::atomic<double> g_lastRenderTime;
extern Camera* g_camera;
extern FrameBuffer* g_frameBuffer;

#endif // RAYTRACER_HPP
