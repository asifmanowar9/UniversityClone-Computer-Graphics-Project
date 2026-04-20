#pragma once

#include <glm/glm.hpp>

class Camera2D {
public:
    glm::vec2 Position;

    Camera2D(
        float left,
        float right,
        float bottom,
        float top,
        float nearPlane = -1.0f,
        float farPlane = 1.0f,
        const glm::vec2& position = glm::vec2(0.0f)
    );

    void SetProjection(
        float left,
        float right,
        float bottom,
        float top,
        float nearPlane = -1.0f,
        float farPlane = 1.0f
    );

    const glm::mat4& GetProjectionMatrix() const;
    glm::mat4 GetViewMatrix() const;

private:
    glm::mat4 m_projection;
};
