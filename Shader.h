#pragma once

#include <glad/gl.h>

#include <glm/glm.hpp>

class Shader {
public:
    Shader();
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    bool CompileFromSource(const char* vertexSource, const char* fragmentSource);

    void Use() const;

    void SetInteger(const char* name, int value) const;
    void SetVector3f(const char* name, const glm::vec3& value) const;
    void SetMatrix4(const char* name, const glm::mat4& value) const;

    GLuint ID() const { return m_programID; }
    bool IsValid() const { return m_programID != 0; }

private:
    void release();

private:
    GLuint m_programID;
};
