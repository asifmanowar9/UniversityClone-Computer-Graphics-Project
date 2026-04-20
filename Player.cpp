#include "Player.h"

#include "TileMap.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr int WALL_TILE_ID = 2;
constexpr float COLLISION_EPSILON = 0.0001f;

int floorToInt(float value) {
    return static_cast<int>(std::floor(value));
}

} // namespace

Player::Player(const glm::vec2& position, const glm::vec2& size, float moveSpeed)
    : Position(position), Velocity(0.0f), m_size(size), m_moveSpeed(moveSpeed) {
}

void Player::SetSize(const glm::vec2& size) {
    m_size = size;
}

const glm::vec2& Player::GetSize() const {
    return m_size;
}

void Player::SetMoveSpeed(float moveSpeed) {
    if (moveSpeed > 0.0f) {
        m_moveSpeed = moveSpeed;
    }
}

float Player::GetMoveSpeed() const {
    return m_moveSpeed;
}

void Player::Update(GLFWwindow* window, float deltaTime, const TileMap& tileMap) {
    glm::vec2 input(0.0f);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) input.y += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) input.y -= 1.0f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) input.x -= 1.0f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) input.x += 1.0f;

    if (glm::length(input) > 0.0f) {
        input = glm::normalize(input);
    }

    Velocity = input * m_moveSpeed;

    glm::vec2 candidatePosition = Position;

    // Move on X then resolve X-axis collision.
    candidatePosition.x += Velocity.x * deltaTime;
    resolveHorizontalCollision(candidatePosition, tileMap);

    // Move on Y then resolve Y-axis collision.
    candidatePosition.y += Velocity.y * deltaTime;
    resolveVerticalCollision(candidatePosition, tileMap);

    Position = candidatePosition;
}

bool Player::CheckAABBCollision(
    const glm::vec2& aPos,
    const glm::vec2& aSize,
    const glm::vec2& bPos,
    const glm::vec2& bSize
) {
    const bool overlapX = aPos.x < (bPos.x + bSize.x) && (aPos.x + aSize.x) > bPos.x;
    const bool overlapY = aPos.y < (bPos.y + bSize.y) && (aPos.y + aSize.y) > bPos.y;
    return overlapX && overlapY;
}

void Player::resolveHorizontalCollision(glm::vec2& candidatePosition, const TileMap& tileMap) const {
    if (Velocity.x == 0.0f) {
        return;
    }

    const int rows = tileMap.GetRowCount();
    const int columns = tileMap.GetColumnCount();
    if (rows <= 0 || columns <= 0) {
        return;
    }

    const float tileSize = tileMap.GetTileSize();

    glm::vec2 playerMin = candidatePosition;
    glm::vec2 playerMax = candidatePosition + m_size;

    const int minCol = std::max(0, floorToInt(playerMin.x / tileSize));
    const int maxCol = std::min(columns - 1, floorToInt((playerMax.x - COLLISION_EPSILON) / tileSize));

    const int minRowFromBottom = std::max(0, floorToInt(playerMin.y / tileSize));
    const int maxRowFromBottom = std::min(rows - 1, floorToInt((playerMax.y - COLLISION_EPSILON) / tileSize));

    for (int rowFromBottom = minRowFromBottom; rowFromBottom <= maxRowFromBottom; ++rowFromBottom) {
        const int mapRow = rows - 1 - rowFromBottom;

        for (int col = minCol; col <= maxCol; ++col) {
            if (tileMap.GetTileAt(mapRow, col) != WALL_TILE_ID) {
                continue;
            }

            const glm::vec2 wallPos(
                static_cast<float>(col) * tileSize,
                static_cast<float>(rowFromBottom) * tileSize
            );
            const glm::vec2 wallSize(tileSize, tileSize);

            if (!CheckAABBCollision(candidatePosition, m_size, wallPos, wallSize)) {
                continue;
            }

            if (Velocity.x > 0.0f) {
                candidatePosition.x = wallPos.x - m_size.x;
            } else {
                candidatePosition.x = wallPos.x + wallSize.x;
            }

            playerMin = candidatePosition;
            playerMax = candidatePosition + m_size;
        }
    }
}

void Player::resolveVerticalCollision(glm::vec2& candidatePosition, const TileMap& tileMap) const {
    if (Velocity.y == 0.0f) {
        return;
    }

    const int rows = tileMap.GetRowCount();
    const int columns = tileMap.GetColumnCount();
    if (rows <= 0 || columns <= 0) {
        return;
    }

    const float tileSize = tileMap.GetTileSize();

    glm::vec2 playerMin = candidatePosition;
    glm::vec2 playerMax = candidatePosition + m_size;

    const int minCol = std::max(0, floorToInt(playerMin.x / tileSize));
    const int maxCol = std::min(columns - 1, floorToInt((playerMax.x - COLLISION_EPSILON) / tileSize));

    const int minRowFromBottom = std::max(0, floorToInt(playerMin.y / tileSize));
    const int maxRowFromBottom = std::min(rows - 1, floorToInt((playerMax.y - COLLISION_EPSILON) / tileSize));

    for (int rowFromBottom = minRowFromBottom; rowFromBottom <= maxRowFromBottom; ++rowFromBottom) {
        const int mapRow = rows - 1 - rowFromBottom;

        for (int col = minCol; col <= maxCol; ++col) {
            if (tileMap.GetTileAt(mapRow, col) != WALL_TILE_ID) {
                continue;
            }

            const glm::vec2 wallPos(
                static_cast<float>(col) * tileSize,
                static_cast<float>(rowFromBottom) * tileSize
            );
            const glm::vec2 wallSize(tileSize, tileSize);

            if (!CheckAABBCollision(candidatePosition, m_size, wallPos, wallSize)) {
                continue;
            }

            if (Velocity.y > 0.0f) {
                candidatePosition.y = wallPos.y - m_size.y;
            } else {
                candidatePosition.y = wallPos.y + wallSize.y;
            }

            playerMin = candidatePosition;
            playerMax = candidatePosition + m_size;
        }
    }
}
