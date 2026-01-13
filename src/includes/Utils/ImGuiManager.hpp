#pragma once

#include <GLFW/glfw3.h>
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

/**
 * @class ImGuiManager
 * @brief Manages the initialization, rendering, and shutdown of Dear ImGui
 */
class ImGuiManager {
private:
    GLFWwindow* m_window;
    bool m_initialized;

public:
    /**
     * @brief Constructor
     * @param window GLFW window to attach ImGui to
     */
    ImGuiManager(GLFWwindow* window);

    /**
     * @brief Destructor
     */
    ~ImGuiManager();

    /**
     * @brief Initialize ImGui
     * @return true if initialization was successful
     */
    bool init();

    /**
     * @brief Begin a new ImGui frame
     */
    void newFrame();

    /**
     * @brief Render ImGui
     */
    void render();

    /**
     * @brief Shutdown ImGui
     */
    void shutdown();
};
