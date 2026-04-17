#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr int INITIAL_WIDTH = 1280;
constexpr int INITIAL_HEIGHT = 720;

constexpr float WORLD_WIDTH = 120.0f;
constexpr float WORLD_HEIGHT = 80.0f;
constexpr float PLAYER_SPEED = 28.0f;

struct Building {
    std::string name;
    std::string desc;
    glm::vec2 position;
    glm::vec2 size;
    glm::vec3 color;
    float infoA;
    float infoB;
};

GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<size_t>(logLength), '\0');
        glGetShaderInfoLog(shader, logLength, nullptr, log.data());
        std::cerr << "Shader compilation failed: " << log << '\n';
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint createProgram(const char* vertexSource, const char* fragmentSource) {
    const GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    const GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    if (vertexShader == 0 || fragmentShader == 0) {
        if (vertexShader != 0) glDeleteShader(vertexShader);
        if (fragmentShader != 0) glDeleteShader(fragmentShader);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLint logLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<size_t>(logLength), '\0');
        glGetProgramInfoLog(program, logLength, nullptr, log.data());
        std::cerr << "Program link failed: " << log << '\n';
        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return program;
}

void appendQuad(std::vector<float>& out, float x, float y, float w, float h, const glm::vec3& color) {
    const float x2 = x + w;
    const float y2 = y + h;

    const float quad[] = {
        x, y, color.r, color.g, color.b,
        x2, y, color.r, color.g, color.b,
        x2, y2, color.r, color.g, color.b,

        x, y, color.r, color.g, color.b,
        x2, y2, color.r, color.g, color.b,
        x, y2, color.r, color.g, color.b,
    };

    out.insert(out.end(), std::begin(quad), std::end(quad));
}

float clampf(float value, float minV, float maxV) {
    return std::max(minV, std::min(value, maxV));
}

} // namespace

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(INITIAL_WIDTH, INITIAL_HEIGHT, "University Clone - 2D Hybrid", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoaderLoadGL()) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, INITIAL_WIDTH, INITIAL_HEIGHT);
    glfwSetFramebufferSizeCallback(window, [](GLFWwindow*, int w, int h) {
        glViewport(0, 0, w, h);
    });

    const char* vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec2 aPos;
        layout (location = 1) in vec3 aColor;

        uniform mat4 uProjection;

        out vec3 vColor;

        void main() {
            vColor = aColor;
            gl_Position = uProjection * vec4(aPos, 0.0, 1.0);
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 330 core
        in vec3 vColor;
        out vec4 FragColor;

        void main() {
            FragColor = vec4(vColor, 1.0);
        }
    )";

    const GLuint program = createProgram(vertexShaderSource, fragmentShaderSource);
    if (program == 0) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    GLuint vao = 0;
    GLuint vbo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 4096 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void*>(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    const GLint projectionLoc = glGetUniformLocation(program, "uProjection");

    const std::vector<Building> buildings = {
        {"Library", "Books + Study Halls", {18.0f, 24.0f}, {14.0f, 10.0f}, {0.23f, 0.45f, 0.90f}, 0.85f, 0.60f},
        {"Engineering", "Labs + Makerspace", {44.0f, 45.0f}, {16.0f, 12.0f}, {0.90f, 0.56f, 0.18f}, 0.78f, 0.72f},
        {"Student Center", "Cafeteria + Events", {72.0f, 20.0f}, {18.0f, 11.0f}, {0.20f, 0.72f, 0.44f}, 0.66f, 0.94f},
    };

    glm::vec2 playerPosition = {10.0f, 10.0f};
    const glm::vec2 playerSize = {3.0f, 3.0f};

    double lastTime = glfwGetTime();
    int activeBuilding = -1;

    while (!glfwWindowShouldClose(window)) {
        const double now = glfwGetTime();
        const float dt = static_cast<float>(now - lastTime);
        lastTime = now;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        glm::vec2 movement(0.0f);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) movement.y += 1.0f;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) movement.y -= 1.0f;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) movement.x -= 1.0f;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) movement.x += 1.0f;

        if (glm::length(movement) > 0.0f) {
            movement = glm::normalize(movement);
        }

        playerPosition += movement * PLAYER_SPEED * dt;
        playerPosition.x = clampf(playerPosition.x, 0.0f, WORLD_WIDTH - playerSize.x);
        playerPosition.y = clampf(playerPosition.y, 0.0f, WORLD_HEIGHT - playerSize.y);

        activeBuilding = -1;
        for (int i = 0; i < static_cast<int>(buildings.size()); ++i) {
            const Building& b = buildings[i];
            const glm::vec2 playerCenter = playerPosition + (playerSize * 0.5f);
            const glm::vec2 buildingCenter = b.position + (b.size * 0.5f);
            if (glm::distance(playerCenter, buildingCenter) < 10.0f) {
                activeBuilding = i;
                break;
            }
        }

        if (activeBuilding >= 0) {
            const std::string title = "University Clone - Near: " + buildings[activeBuilding].name + " | " + buildings[activeBuilding].desc;
            glfwSetWindowTitle(window, title.c_str());
        } else {
            glfwSetWindowTitle(window, "University Clone - 2D Hybrid");
        }

        int fbWidth = 0;
        int fbHeight = 0;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);

        const float aspect = static_cast<float>(fbWidth) / static_cast<float>(fbHeight);
        const float camHeight = 42.0f;
        const float camWidth = camHeight * aspect;

        glm::vec2 cameraCenter = playerPosition + (playerSize * 0.5f);
        cameraCenter.x = clampf(cameraCenter.x, camWidth * 0.5f, WORLD_WIDTH - camWidth * 0.5f);
        cameraCenter.y = clampf(cameraCenter.y, camHeight * 0.5f, WORLD_HEIGHT - camHeight * 0.5f);

        const glm::mat4 worldProjection = glm::ortho(
            cameraCenter.x - camWidth * 0.5f,
            cameraCenter.x + camWidth * 0.5f,
            cameraCenter.y - camHeight * 0.5f,
            cameraCenter.y + camHeight * 0.5f,
            -1.0f,
            1.0f
        );

        const glm::mat4 uiProjection = glm::ortho(0.0f, static_cast<float>(fbWidth), 0.0f, static_cast<float>(fbHeight), -1.0f, 1.0f);

        glClearColor(0.08f, 0.11f, 0.14f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(vao);

        // ---------------------------
        // World Layer (top-down map)
        // ---------------------------
        std::vector<float> worldVertices;
        worldVertices.reserve(8192);

        // Grass base
        appendQuad(worldVertices, 0.0f, 0.0f, WORLD_WIDTH, WORLD_HEIGHT, {0.12f, 0.45f, 0.16f});

        // Roads
        appendQuad(worldVertices, 0.0f, 37.0f, WORLD_WIDTH, 6.0f, {0.23f, 0.25f, 0.27f});
        appendQuad(worldVertices, 54.0f, 0.0f, 7.0f, WORLD_HEIGHT, {0.23f, 0.25f, 0.27f});

        // Buildings
        for (int i = 0; i < static_cast<int>(buildings.size()); ++i) {
            const Building& b = buildings[i];
            glm::vec3 drawColor = b.color;
            if (i == activeBuilding) {
                drawColor = glm::min(drawColor + glm::vec3(0.18f), glm::vec3(1.0f));
            }
            appendQuad(worldVertices, b.position.x, b.position.y, b.size.x, b.size.y, drawColor);
        }

        // Player
        appendQuad(worldVertices, playerPosition.x, playerPosition.y, playerSize.x, playerSize.y, {0.95f, 0.95f, 0.12f});

        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(worldProjection));
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(worldVertices.size() * sizeof(float)), worldVertices.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(worldVertices.size() / 5));

        // ---------------------------
        // UI Layer (screen-space)
        // ---------------------------
        std::vector<float> uiVertices;
        uiVertices.reserve(1024);

        const float panelW = 330.0f;
        const float panelH = 150.0f;
        const float panelX = static_cast<float>(fbWidth) - panelW - 20.0f;
        const float panelY = static_cast<float>(fbHeight) - panelH - 20.0f;

        // Base panel
        appendQuad(uiVertices, panelX, panelY, panelW, panelH, {0.08f, 0.10f, 0.12f});

        if (activeBuilding >= 0) {
            const Building& b = buildings[activeBuilding];
            appendQuad(uiVertices, panelX + 10.0f, panelY + panelH - 26.0f, panelW - 20.0f, 16.0f, b.color);
            appendQuad(uiVertices, panelX + 16.0f, panelY + 78.0f, (panelW - 32.0f) * b.infoA, 14.0f, {0.20f, 0.75f, 0.98f});
            appendQuad(uiVertices, panelX + 16.0f, panelY + 48.0f, (panelW - 32.0f) * b.infoB, 14.0f, {0.94f, 0.72f, 0.18f});
            appendQuad(uiVertices, panelX + 16.0f, panelY + 18.0f, panelW - 32.0f, 8.0f, {0.25f, 0.33f, 0.28f});
        } else {
            appendQuad(uiVertices, panelX + 10.0f, panelY + panelH - 26.0f, panelW - 20.0f, 16.0f, {0.26f, 0.28f, 0.31f});
            appendQuad(uiVertices, panelX + 16.0f, panelY + 68.0f, panelW - 32.0f, 10.0f, {0.25f, 0.33f, 0.28f});
            appendQuad(uiVertices, panelX + 16.0f, panelY + 44.0f, panelW - 32.0f, 10.0f, {0.25f, 0.33f, 0.28f});
        }

        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(uiProjection));
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(uiVertices.size() * sizeof(float)), uiVertices.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(uiVertices.size() / 5));

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(program);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}