#ifndef FRAMEBUFFER_HPP
#define FRAMEBUFFER_HPP

#include <GLFW/glfw3.h>
#include <vector>
#include "../Utils/Int2.hpp"
#include "../Utils/Color.hpp"

class FrameBuffer {
public:
    // Constructeurs et destructeur
    FrameBuffer();
    FrameBuffer(int width, int height);
    ~FrameBuffer();

    // Méthodes
    void resize(int width, int height);
    void setPixel(const Int2& coords, const Color& color);
    void clear(const Color& color = Color(0.0f, 0.0f, 0.0f, 1.0f));
    void sendBuffer();  // Envoie le buffer à OpenGL et dessine en plein écran
    
    // Callback de redimensionnement pour GLFW
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);

    // Accesseurs et mutateurs pour le facteur de résolution
    void setFactor(int factor);
    int getFactor() const { return m_factor; }

    // Accesseurs
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    int getNumberOfFrames() const { return m_number_of_frames; }
    void addFrame() { m_number_of_frames++; }
    double getAspectRatio() const { return m_aspectRatio; }
    const std::vector<Color>& getBuffer() const { return m_buffer; }

private:
    int m_width;
    int m_height;
    double m_aspectRatio;
    GLuint m_textureID;
    int m_number_of_frames;
    std::vector<Color> m_buffer;
    int m_factor;

    void initTexture();
    
    // Fonction de tone mapping ACES (Academy Color Encoding System)
    // Convertit les couleurs HDR en couleurs LDR avec une courbe de réponse cinématographique
    Color AcesTonemapping(const Color& hdrColor) const;
};

#endif // FRAMEBUFFER_HPP
