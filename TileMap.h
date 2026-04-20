#pragma once

#include <glm/glm.hpp>

#include <string>
#include <vector>

class SpriteRenderer;
class Texture2D;

class TileMap {
public:
    explicit TileMap(float tileSize = 32.0f);

    // Grid API: 0=grass, 1=path, 2=building wall.
    void SetGrid(const std::vector<std::vector<int>>& grid);
    const std::vector<std::vector<int>>& GetGrid() const;

    // Text file format: whitespace-separated integers, one row per line.
    // Supports comments using '#'. Returns true if load succeeds.
    bool LoadFromTextFile(const std::string& filePath);

    void SetTileTextures(
        const Texture2D* grassTexture,
        const Texture2D* pathTexture,
        const Texture2D* wallTexture
    );

    void SetTileSize(float tileSize);
    float GetTileSize() const;

    // Draw all tiles using SpriteRenderer at world-space origin.
    void Draw(
        SpriteRenderer& renderer,
        const glm::vec2& origin = glm::vec2(0.0f),
        const glm::vec3& color = glm::vec3(1.0f)
    ) const;

    int GetTileAt(int row, int column) const;
    int GetRowCount() const;
    int GetColumnCount() const;
    glm::vec2 GetWorldSize() const;

private:
    const Texture2D* textureForTile(int tileId) const;

private:
    std::vector<std::vector<int>> m_grid;
    float m_tileSize;

    const Texture2D* m_grassTexture;
    const Texture2D* m_pathTexture;
    const Texture2D* m_wallTexture;
};
