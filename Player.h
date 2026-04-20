#pragma once

#include <glm/glm.hpp>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

class TileMap;

class Player {
public:
    glm::vec2 Position;
    glm::vec2 Velocity;

    Player(
        const glm::vec2& position = glm::vec2(0.0f),
        const glm::vec2& size = glm::vec2(1.0f),
        float moveSpeed = 8.0f
    );

    void SetSize(const glm::vec2& size);
    const glm::vec2& GetSize() const;

    void SetMoveSpeed(float moveSpeed);
    float GetMoveSpeed() const;

    // Reads WASD input and applies delta-time movement with wall collision.
    void Update(GLFWwindow* window, float deltaTime, const TileMap& tileMap);

    // Basic AABB overlap test.
    static bool CheckAABBCollision(
        const glm::vec2& aPos,
        const glm::vec2& aSize,
        const glm::vec2& bPos,
        const glm::vec2& bSize
    );

private:
    void resolveHorizontalCollision(glm::vec2& candidatePosition, const TileMap& tileMap) const;
    void resolveVerticalCollision(glm::vec2& candidatePosition, const TileMap& tileMap) const;

private:
    glm::vec2 m_size;
    float m_moveSpeed;
};
