#pragma once

#include <vector>
#include <mutex>
#include <GL/gl.h>
#include <map>
#include "../Utils/Color.hpp"
#include "../Utils/Int2.hpp"

class DebugRenderer {
public:
    // Type pour identifier les rectangles et lignes
    using ElementID = unsigned int;

    struct Rectangle {
        ElementID id;  // Identifiant unique
        Int2 start;
        Int2 end;
        Color color;
        float duration;  // Durée d'affichage en secondes (0 = permanent)
        float timestamp; // Moment de création
    };
    
    struct Line {
        ElementID id;  // Identifiant unique
        Int2 start;
        Int2 end;
        Color color;
        float duration;
        float timestamp;
    };

    static DebugRenderer& getInstance();
    
    // Méthodes traditionnelles - renvoient maintenant l'ID de l'élément créé
    ElementID addRectangle(const Int2& start, const Int2& end, const Color& color, float duration = 0.0f);
    ElementID addLine(const Int2& start, const Int2& end, const Color& color, float duration = 0.0f);
    
    // Nouvelles méthodes pour gérer manuellement les éléments
    bool removeRectangle(ElementID id);
    bool removeLine(ElementID id);
    
    void render(int windowWidth, int windowHeight);
    void clear();
    void setEnabled(bool enabled) { m_enabled = enabled; }
    bool isEnabled() const { return m_enabled; }

private:
    DebugRenderer() : m_enabled(true), m_nextID(1) {} // Activé par défaut
    ~DebugRenderer() {}
    
    ElementID generateID();
    
    std::vector<Rectangle> m_rectangles;
    std::vector<Line> m_lines;
    std::mutex m_mutex;
    bool m_enabled;
    ElementID m_nextID;  // Pour générer des IDs uniques
};
