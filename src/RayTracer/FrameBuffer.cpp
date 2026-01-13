#include "../includes/RayTracer/FrameBuffer.hpp"
#include "../includes/RayTracer/Camera.hpp"
#include <iostream>
#include <vector>
#include <algorithm>

FrameBuffer::FrameBuffer() : m_width(0), m_height(0), m_aspectRatio(1.0f), m_textureID(0),
    m_number_of_frames(0), m_factor(1) {
}

FrameBuffer::FrameBuffer(int width, int height) : m_width(0), m_height(0), m_aspectRatio(1.0f), m_textureID(0),
    m_number_of_frames(0), m_factor(1) {
    resize(width, height);
}

FrameBuffer::~FrameBuffer() {
    // Libérer la texture OpenGL
    if (m_textureID != 0) {
        glDeleteTextures(1, &m_textureID);
        m_textureID = 0;
    }
    
    // Libérer la mémoire du buffer
    m_buffer.clear();
    m_buffer.shrink_to_fit();
    
    // Réinitialiser les dimensions
    m_width = 0;
    m_height = 0;
    m_aspectRatio = 1.0f;
}

void FrameBuffer::resize(int width, int height) {
    if (width <= 0 || height <= 0) {
        std::cerr << "FrameBuffer error: Invalid dimensions (" << width << "x" << height << ")" << std::endl;
        return;
    }

    m_width = width;
    m_height = height;
    m_aspectRatio = static_cast<double>(width) / static_cast<double>(height);
    m_buffer.resize(width * height, Color(0.0f, 0.0f, 0.0f, 1.0f));

    // Initialiser ou réinitialiser la texture OpenGL
    initTexture();
}

void FrameBuffer::setPixel(const Int2& coords, const Color& color) {
    // Vérifier si les coordonnées sont dans les limites
    if (coords.x < 0 || coords.x >= m_width || coords.y < 0 || coords.y >= m_height) {
        return;
    }

    // Calculer l'index dans le buffer
    size_t index = static_cast<size_t>(coords.y) * static_cast<size_t>(m_width) + static_cast<size_t>(coords.x);
    
    // Vérification supplémentaire pour éviter les dépassements de buffer
    if (index >= m_buffer.size()) {
        return;
    }

    Vec3 colorVec(color.r, color.g, color.b);
    Vec3 oldColorVec(m_buffer[index].r, m_buffer[index].g, m_buffer[index].b);

    Vec3 newColorVec = (colorVec + (oldColorVec * m_number_of_frames)) / (m_number_of_frames + 1.0f);
    
    m_buffer[index] = Color(newColorVec.r, newColorVec.g, newColorVec.b, 1.0f);
}

void FrameBuffer::clear(const Color& color) {
    std::fill(m_buffer.begin(), m_buffer.end(), color);
    m_number_of_frames = 0;
}

Color FrameBuffer::AcesTonemapping(const Color& hdrColor) const {
    // Paramètres de l'algorithme ACES
    const double a = 2.51f;
    const double b = 0.03f;
    const double c = 2.43f;
    const double d = 0.59f;
    const double e = 0.14f;
    
    // Appliquer la formule ACES à chaque composante de couleur
    // x(ax+b)/(x(cx+d)+e)
    Color result;
    result.r = (hdrColor.r * (a * hdrColor.r + b)) / (hdrColor.r * (c * hdrColor.r + d) + e);
    result.g = (hdrColor.g * (a * hdrColor.g + b)) / (hdrColor.g * (c * hdrColor.g + d) + e);
    result.b = (hdrColor.b * (a * hdrColor.b + b)) / (hdrColor.b * (c * hdrColor.b + d) + e);
    result.a = hdrColor.a; // Le canal alpha reste inchangé
    
    return result;
}

void FrameBuffer::initTexture() {
    // Si une texture existe déjà, la supprimer
    if (m_textureID != 0) {
        glDeleteTextures(1, &m_textureID);
    }

    // Générer une nouvelle texture
    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    // Configurer les paramètres de la texture
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Allouer la mémoire pour la texture (sans données pour l'instant)
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
}

void FrameBuffer::sendBuffer() {
    if (m_width == 0 || m_height == 0 || m_buffer.empty() || m_buffer.size() != static_cast<size_t>(m_width) * static_cast<size_t>(m_height)) {
        std::cerr << "FrameBuffer error: Buffer is empty, not initialized, or has incorrect size" << std::endl;
        return;
    }

    // Lier la texture
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    // Convertir les valeurs flottantes en valeurs entières pour OpenGL
    std::vector<unsigned char> pixelData(m_width * m_height * 4);
    
    // a faire dans le gpu
    for (size_t i = 0; i < m_buffer.size(); ++i) {
        // Appliquer le tone mapping ACES aux couleurs HDR
        Color toneMappedColor = AcesTonemapping(m_buffer[i]);
        
        // Clamper les valeurs entre 0 et 1 pour éviter les overflow
        double r = std::clamp(toneMappedColor.r, 0.0, 1.0);
        double g = std::clamp(toneMappedColor.g, 0.0, 1.0);
        double b = std::clamp(toneMappedColor.b, 0.0, 1.0);
        double a = std::clamp(toneMappedColor.a, 0.0, 1.0);
        
        // Convertir les valeurs flottantes [0,1] en valeurs entières [0,255]
        pixelData[i * 4 + 0] = static_cast<unsigned char>(r * 255.0f);
        pixelData[i * 4 + 1] = static_cast<unsigned char>(g * 255.0f);
        pixelData[i * 4 + 2] = static_cast<unsigned char>(b * 255.0f);
        pixelData[i * 4 + 3] = static_cast<unsigned char>(a * 255.0f);
    }
    
    // Mettre à jour la texture avec les données converties
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_width, m_height, GL_RGBA, GL_UNSIGNED_BYTE, pixelData.data());

    // Configurer le viewport pour couvrir toute la fenêtre
    int windowWidth, windowHeight;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &windowWidth, &windowHeight);
    glViewport(0, 0, windowWidth, windowHeight);

    // Désactiver les tests de profondeur pour le rendu 2D
    glDisable(GL_DEPTH_TEST);

    // Configurer la matrice de projection orthographique
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Activer les textures 2D
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    // Dessiner un quad plein écran
    glBegin(GL_QUADS);
    glTexCoord2f(0, 1); glVertex2f(-1, -1);
    glTexCoord2f(1, 1); glVertex2f(1, -1);
    glTexCoord2f(1, 0); glVertex2f(1, 1);
    glTexCoord2f(0, 0); glVertex2f(-1, 1);
    glEnd();

    // Désactiver les textures 2D
    glDisable(GL_TEXTURE_2D);
}

void FrameBuffer::setFactor(int factor) {
    if (factor <= 0) {
        // Éviter les valeurs négatives ou nulles
        factor = 1;
    }
    m_factor = factor;
    // Lors du changement de facteur, on pourrait redimensionner le buffer ici,
    // mais c'est généralement mieux de laisser l'appelant le faire explicitement
}

void FrameBuffer::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // Mettre à jour le viewport OpenGL
    glViewport(0, 0, width, height);
    
    // Récupérer les pointeurs globaux depuis le userPointer de la fenêtre
    void** userData = static_cast<void**>(glfwGetWindowUserPointer(window));
    if (!userData) {
        return;
    }
    
    FrameBuffer* frameBuffer = static_cast<FrameBuffer*>(userData[0]);
    Camera* camera = static_cast<Camera*>(userData[1]);
    
    // Redimensionner notre buffer personnalisé
    if (frameBuffer && window && camera) {
        // Adapter la résolution en fonction du facteur de résolution
        int factor = frameBuffer->getFactor();
        if (factor <= 0) factor = 1; // Sécurité pour éviter une division par zéro
        
        // Calcul d'une résolution proportionnelle divisée par le facteur
        int newWidth = width / factor;
        int newHeight = height / factor;
        
        // S'assurer que les dimensions minimales sont respectées
        newWidth = std::max(newWidth, 10);
        newHeight = std::max(newHeight, 10);

        // Mettre à jour la caméra
        camera->setAspectRatio(static_cast<double>(newWidth) / newHeight);
        
        frameBuffer->resize(newWidth, newHeight);
        frameBuffer->clear(Color(0.0f, 0.0f, 0.0f, 1.0f));
    }
}
