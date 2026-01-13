#include "../includes/Debug/DebugRenderer.hpp"
#include <GLFW/glfw3.h>
#include <algorithm>

DebugRenderer& DebugRenderer::getInstance() {
    static DebugRenderer instance;
    return instance;
}

DebugRenderer::ElementID DebugRenderer::generateID() {
    return m_nextID++;
}

DebugRenderer::ElementID DebugRenderer::addRectangle(const Int2& start, const Int2& end, const Color& color, float duration) {
    if (!m_enabled) return 0;
    
    std::lock_guard<std::mutex> lock(m_mutex);
    Rectangle rect;
    rect.id = generateID(); // Générer un ID unique
    rect.start = start;
    rect.end = end;
    rect.color = color;
    rect.duration = duration;
    rect.timestamp = glfwGetTime();
    m_rectangles.push_back(rect);
    
    return rect.id; // Retourner l'ID pour que l'utilisateur puisse gérer cet élément
}

bool DebugRenderer::removeRectangle(ElementID id) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = std::find_if(m_rectangles.begin(), m_rectangles.end(), 
                           [id](const Rectangle& rect) { return rect.id == id; });
    
    if (it != m_rectangles.end()) {
        m_rectangles.erase(it);
        return true;
    }
    return false;
}

DebugRenderer::ElementID DebugRenderer::addLine(const Int2& start, const Int2& end, const Color& color, float duration) {
    if (!m_enabled) return 0;
    
    std::lock_guard<std::mutex> lock(m_mutex);
    Line line;
    line.id = generateID(); // Générer un ID unique
    line.start = start;
    line.end = end;
    line.color = color;
    line.duration = duration;
    line.timestamp = glfwGetTime();
    m_lines.push_back(line);
    
    return line.id; // Retourner l'ID pour que l'utilisateur puisse gérer cet élément
}

bool DebugRenderer::removeLine(ElementID id) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = std::find_if(m_lines.begin(), m_lines.end(), 
                          [id](const Line& line) { return line.id == id; });
    
    if (it != m_lines.end()) {
        m_lines.erase(it);
        return true;
    }
    return false;
}

void DebugRenderer::render(int windowWidth, int windowHeight) {
    if (!m_enabled) return;
    
    std::lock_guard<std::mutex> lock(m_mutex);
    float currentTime = glfwGetTime();
    
    // Supprimer les éléments expirés
    auto removeExpired = [currentTime](const auto& item) {
        return item.duration > 0 && (currentTime - item.timestamp) > item.duration;
    };
    
    m_rectangles.erase(
        std::remove_if(m_rectangles.begin(), m_rectangles.end(), removeExpired),
        m_rectangles.end()
    );
    
    m_lines.erase(
        std::remove_if(m_lines.begin(), m_lines.end(), removeExpired),
        m_lines.end()
    );
    
    // Sauvegarder l'état OpenGL actuel
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    
    // Configurer pour le dessin 2D
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, windowWidth, windowHeight, 0, -1, 1);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    
    // Dessiner les rectangles
    for (const auto& rect : m_rectangles) {
        glColor4f(rect.color.r, rect.color.g, rect.color.b, rect.color.a * 0.3f); // Semi-transparent
        
        // Remplissage
        glBegin(GL_QUADS);
        glVertex2i(rect.start.x, rect.start.y);
        glVertex2i(rect.end.x, rect.start.y);
        glVertex2i(rect.end.x, rect.end.y);
        glVertex2i(rect.start.x, rect.end.y);
        glEnd();
        
        // Bordure
        glColor4f(rect.color.r, rect.color.g, rect.color.b, rect.color.a);
        glBegin(GL_LINE_LOOP);
        glVertex2i(rect.start.x, rect.start.y);
        glVertex2i(rect.end.x, rect.start.y);
        glVertex2i(rect.end.x, rect.end.y);
        glVertex2i(rect.start.x, rect.end.y);
        glEnd();
    }
    
    // Dessiner les lignes
    for (const auto& line : m_lines) {
        glColor4f(line.color.r, line.color.g, line.color.b, line.color.a);
        glBegin(GL_LINES);
        glVertex2i(line.start.x, line.start.y);
        glVertex2i(line.end.x, line.end.y);
        glEnd();
    }
    
    // Restaurer l'état OpenGL
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glPopAttrib();
}

void DebugRenderer::clear() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_rectangles.clear();
    m_lines.clear();
}
