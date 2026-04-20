cmake_minimum_required(VERSION 3.10)
project(UniversityClone)

set(CMAKE_CXX_STANDARD 17)

# 1. Include paths
include_directories(external/glfw/glfw-3.4.bin.WIN64/include)
include_directories(external/glad/include)
include_directories(external/glm)

# 2. Source Files
set(SOURCE_FILES
	main.cpp
	Camera2D.cpp
	Player.cpp
	Shader.cpp
	Texture2D.cpp
	SpriteRenderer.cpp
	TileMap.cpp
	external/glad/src/gl.c
)

add_executable(UniversityClone WIN32 ${SOURCE_FILES})

# 3. Linking the GLFW library
target_link_libraries(UniversityClone "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw/glfw-3.4.bin.WIN64/lib-mingw-w64/libglfw3.a")
target_link_libraries(UniversityClone opengl32 gdi32)