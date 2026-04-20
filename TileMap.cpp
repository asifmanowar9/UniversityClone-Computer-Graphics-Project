#include "TileMap.h"

#include "SpriteRenderer.h"
#include "Texture2D.h"

#include <fstream>
#include <sstream>

TileMap::TileMap(float tileSize)
    : m_grid(),
      m_tileSize(tileSize),
      m_grassTexture(nullptr),
      m_pathTexture(nullptr),
      m_wallTexture(nullptr) {
}

void TileMap::SetGrid(const std::vector<std::vector<int>>& grid) {
    m_grid = grid;
}

const std::vector<std::vector<int>>& TileMap::GetGrid() const {
    return m_grid;
}

bool TileMap::LoadFromTextFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    std::vector<std::vector<int>> loadedGrid;
    std::string line;
    int expectedColumns = -1;

    while (std::getline(file, line)) {
        const std::size_t commentPos = line.find('#');
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }

        std::istringstream rowStream(line);
        std::vector<int> row;
        int tileValue = 0;

        while (rowStream >> tileValue) {
            row.push_back(tileValue);
        }

        if (row.empty()) {
            continue;
        }

        if (expectedColumns < 0) {
            expectedColumns = static_cast<int>(row.size());
        } else if (expectedColumns != static_cast<int>(row.size())) {
            // Non-rectangular maps are rejected.
            return false;
        }

        loadedGrid.push_back(std::move(row));
    }

    if (loadedGrid.empty()) {
        return false;
    }

    m_grid = std::move(loadedGrid);
    return true;
}

void TileMap::SetTileTextures(
    const Texture2D* grassTexture,
    const Texture2D* pathTexture,
    const Texture2D* wallTexture
) {
    m_grassTexture = grassTexture;
    m_pathTexture = pathTexture;
    m_wallTexture = wallTexture;
}

void TileMap::SetTileSize(float tileSize) {
    if (tileSize > 0.0f) {
        m_tileSize = tileSize;
    }
}

float TileMap::GetTileSize() const {
    return m_tileSize;
}

void TileMap::Draw(
    SpriteRenderer& renderer,
    const glm::vec2& origin,
    const glm::vec3& color
) const {
    if (m_grid.empty()) {
        return;
    }

    const int rows = static_cast<int>(m_grid.size());

    // Row 0 in data is treated as the top row.
    for (int row = 0; row < rows; ++row) {
        const int columns = static_cast<int>(m_grid[row].size());

        for (int column = 0; column < columns; ++column) {
            const int tileId = m_grid[row][column];
            const Texture2D* tileTexture = textureForTile(tileId);
            if (tileTexture == nullptr || !tileTexture->isLoaded()) {
                continue;
            }

            const float x = origin.x + static_cast<float>(column) * m_tileSize;
            const float y = origin.y + static_cast<float>(rows - 1 - row) * m_tileSize;

            renderer.DrawSprite(
                *tileTexture,
                glm::vec2(x, y),
                glm::vec2(m_tileSize, m_tileSize),
                0.0f,
                color
            );
        }
    }
}

int TileMap::GetTileAt(int row, int column) const {
    if (row < 0 || column < 0 || row >= static_cast<int>(m_grid.size())) {
        return -1;
    }

    const auto& r = m_grid[static_cast<std::size_t>(row)];
    if (column >= static_cast<int>(r.size())) {
        return -1;
    }

    return r[static_cast<std::size_t>(column)];
}

int TileMap::GetRowCount() const {
    return static_cast<int>(m_grid.size());
}

int TileMap::GetColumnCount() const {
    if (m_grid.empty()) {
        return 0;
    }
    return static_cast<int>(m_grid.front().size());
}

glm::vec2 TileMap::GetWorldSize() const {
    return glm::vec2(
        static_cast<float>(GetColumnCount()) * m_tileSize,
        static_cast<float>(GetRowCount()) * m_tileSize
    );
}

const Texture2D* TileMap::textureForTile(int tileId) const {
    switch (tileId) {
    case 0:
        return m_grassTexture;
    case 1:
        return m_pathTexture;
    case 2:
        return m_wallTexture;
    default:
        return nullptr;
    }
}
