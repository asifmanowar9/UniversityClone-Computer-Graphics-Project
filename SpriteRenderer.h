#pragma once

#include <glad/gl.h>

#include <glm/glm.hpp>

class Shader;
class Texture2D;

class SpriteRenderer {
public:
    explicit SpriteRenderer(Shader& shader);
    ~SpriteRenderer();

    SpriteRenderer(const SpriteRenderer&) = delete;
    SpriteRenderer& operator=(const SpriteRenderer&) = delete;

    // Draws a textured sprite at position with size/rotation/tint color.
    void DrawSprite(
        const Texture2D& texture,
        const glm::vec2& position,
        const glm::vec2& size,
        float rotation,
        const glm::vec3& color
    );

private:
    void initRenderData();

private:
    Shader& m_shader;
    GLuint m_quadVAO;
    GLuint m_quadVBO;
};
