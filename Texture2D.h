#pragma once

#include <glad/gl.h>

#include <string>

class Texture2D {
public:
    Texture2D();
    ~Texture2D();

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;

    Texture2D(Texture2D&& other) noexcept;
    Texture2D& operator=(Texture2D&& other) noexcept;

    // Loads an image file and uploads it to GPU memory.
    // Returns true on success, false on failure.
    bool loadFromFile(const std::string& filePath, bool flipVertically = true);

    // Binds this texture to a given texture unit (default unit 0).
    void bind(GLuint textureUnit = 0) const;

    // Unbinds any texture from GL_TEXTURE_2D target.
    static void unbind();

    GLuint id() const { return m_textureID; }
    int width() const { return m_width; }
    int height() const { return m_height; }
    int channels() const { return m_channels; }
    bool isLoaded() const { return m_textureID != 0; }

private:
    void release();

private:
    GLuint m_textureID;
    int m_width;
    int m_height;
    int m_channels;
};
