#include "Shader.h"

#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <string>

namespace {

GLuint compileSingleShader(GLenum type, const char* source) {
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
        std::cerr << "Shader compile error: " << log << "\n";
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

} // namespace

Shader::Shader() : m_programID(0) {
}

Shader::~Shader() {
    release();
}

Shader::Shader(Shader&& other) noexcept : m_programID(other.m_programID) {
    other.m_programID = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    release();
    m_programID = other.m_programID;
    other.m_programID = 0;
    return *this;
}

bool Shader::CompileFromSource(const char* vertexSource, const char* fragmentSource) {
    release();

    const GLuint vertex = compileSingleShader(GL_VERTEX_SHADER, vertexSource);
    const GLuint fragment = compileSingleShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (vertex == 0 || fragment == 0) {
        if (vertex != 0) glDeleteShader(vertex);
        if (fragment != 0) glDeleteShader(fragment);
        return false;
    }

    m_programID = glCreateProgram();
    glAttachShader(m_programID, vertex);
    glAttachShader(m_programID, fragment);
    glLinkProgram(m_programID);

    GLint success = 0;
    glGetProgramiv(m_programID, GL_LINK_STATUS, &success);
    if (!success) {
        GLint logLength = 0;
        glGetProgramiv(m_programID, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(static_cast<size_t>(logLength), '\0');
        glGetProgramInfoLog(m_programID, logLength, nullptr, log.data());
        std::cerr << "Program link error: " << log << "\n";

        glDeleteProgram(m_programID);
        m_programID = 0;
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return m_programID != 0;
}

void Shader::Use() const {
    glUseProgram(m_programID);
}

void Shader::SetInteger(const char* name, int value) const {
    const GLint location = glGetUniformLocation(m_programID, name);
    glUniform1i(location, value);
}

void Shader::SetVector3f(const char* name, const glm::vec3& value) const {
    const GLint location = glGetUniformLocation(m_programID, name);
    glUniform3fv(location, 1, glm::value_ptr(value));
}

void Shader::SetMatrix4(const char* name, const glm::mat4& value) const {
    const GLint location = glGetUniformLocation(m_programID, name);
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::release() {
    if (m_programID != 0) {
        glDeleteProgram(m_programID);
        m_programID = 0;
    }
}
