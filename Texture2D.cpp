#include "Texture2D.h"

// Define STB_IMAGE_IMPLEMENTATION in exactly one .cpp file of your project.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>

Texture2D::Texture2D()
    : m_textureID(0), m_width(0), m_height(0), m_channels(0) {
}

Texture2D::~Texture2D() {
    release();
}

Texture2D::Texture2D(Texture2D&& other) noexcept
    : m_textureID(other.m_textureID),
      m_width(other.m_width),
      m_height(other.m_height),
      m_channels(other.m_channels) {
    other.m_textureID = 0;
    other.m_width = 0;
    other.m_height = 0;
    other.m_channels = 0;
}

Texture2D& Texture2D::operator=(Texture2D&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    release();

    m_textureID = other.m_textureID;
    m_width = other.m_width;
    m_height = other.m_height;
    m_channels = other.m_channels;

    other.m_textureID = 0;
    other.m_width = 0;
    other.m_height = 0;
    other.m_channels = 0;

    return *this;
}

bool Texture2D::loadFromFile(const std::string& filePath, bool flipVertically) {
    release();

    stbi_set_flip_vertically_on_load(flipVertically ? 1 : 0);

    unsigned char* pixels = stbi_load(filePath.c_str(), &m_width, &m_height, &m_channels, 0);
    if (!pixels) {
        const char* reason = stbi_failure_reason();
        std::cerr << "Texture2D: failed to load image: " << filePath;
        if (reason) {
            std::cerr << " (" << reason << ")";
        }
        std::cerr << "\n";
        m_width = 0;
        m_height = 0;
        m_channels = 0;
        return false;
    }

    GLenum format = GL_RGB;
    GLenum internalFormat = GL_RGB8;

    if (m_channels == 1) {
        format = GL_RED;
        internalFormat = GL_R8;
    } else if (m_channels == 3) {
        format = GL_RGB;
        internalFormat = GL_RGB8;
    } else if (m_channels == 4) {
        format = GL_RGBA;
        internalFormat = GL_RGBA8;
    } else {
        std::cerr << "Texture2D: unsupported channel count (" << m_channels << ") in: " << filePath << "\n";
        stbi_image_free(pixels);
        m_width = 0;
        m_height = 0;
        m_channels = 0;
        return false;
    }

    glGenTextures(1, &m_textureID);
    glBindTexture(GL_TEXTURE_2D, m_textureID);

    // Crisp pixel-art style settings for 2D.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(internalFormat), m_width, m_height, 0, format, GL_UNSIGNED_BYTE, pixels);
    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(pixels);
    return true;
}

void Texture2D::bind(GLuint textureUnit) const {
    glActiveTexture(GL_TEXTURE0 + textureUnit);
    glBindTexture(GL_TEXTURE_2D, m_textureID);
}

void Texture2D::unbind() {
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture2D::release() {
    if (m_textureID != 0) {
        glDeleteTextures(1, &m_textureID);
        m_textureID = 0;
    }

    m_width = 0;
    m_height = 0;
    m_channels = 0;
}
