#include "Camera2D.h"

#include <glm/gtc/matrix_transform.hpp>

Camera2D::Camera2D(
    float left,
    float right,
    float bottom,
    float top,
    float nearPlane,
    float farPlane,
    const glm::vec2& position
) : Position(position), m_projection(1.0f) {
    SetProjection(left, right, bottom, top, nearPlane, farPlane);
}

void Camera2D::SetProjection(
    float left,
    float right,
    float bottom,
    float top,
    float nearPlane,
    float farPlane
) {
    m_projection = glm::ortho(left, right, bottom, top, nearPlane, farPlane);
}

const glm::mat4& Camera2D::GetProjectionMatrix() const {
    return m_projection;
}

glm::mat4 Camera2D::GetViewMatrix() const {
    glm::mat4 view(1.0f);
    view = glm::translate(view, glm::vec3(-Position, 0.0f));
    return view;
}
