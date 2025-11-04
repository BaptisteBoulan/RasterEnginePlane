# Setup CMAKE for the project
cmake_minimum_required(VERSION 3.26.0)
project(renderze VERSION 1.0.0)
cmake_policy(SET CMP0072 NEW)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include GLFW, GLAD and GLM
include(FetchContent)

# GLFW
FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG latest
)
FetchContent_MakeAvailable(glfw)

# GLAD
FetchContent_Declare(
  glad
  GIT_REPOSITORY https://github.com/Dav1dde/glad.git
  GIT_TAG master
)
FetchContent_MakeAvailable(glad)

# GLM
FetchContent_Declare(
  glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG        0.9.9.8
)
FetchContent_MakeAvailable(glm)

add_executable(renderze
    src/config.h
    src/main.cpp
    src/config.cpp
    src/stb_image.h
    src/perlin.h
    src/perlin.cpp

    src/view/renderer.h
    src/view/renderer.cpp
    src/view/shadow_map.h
    src/view/shadow_map.cpp
    src/view/material.h
    src/view/material.cpp
    src/view/shader.h
    src/view/shader.cpp
    src/view/mesh.h
    src/view/mesh.cpp

    src/view/meshes/plane_mesh.h
    src/view/meshes/plane_mesh.cpp
    src/view/meshes/cube_mesh.h
    src/view/meshes/cube_mesh.cpp
    src/view/meshes/sphere_mesh.h
    src/view/meshes/sphere_mesh.cpp
    src/view/meshes/terrain_mesh.h
    src/view/meshes/terrain_mesh.cpp
    src/view/meshes/obj_mesh.h
    src/view/meshes/obj_mesh.cpp

    src/model/scene.h
    src/model/scene.cpp
    src/model/camera.h
    src/model/camera.cpp
    src/model/obj.h
    src/model/obj.cpp
    src/model/player.h
    src/model/player.cpp

    src/controller/app.h
    src/controller/app.cpp
)

target_link_libraries(renderze PRIVATE glfw glad)

if(WIN32)
  target_link_libraries(renderze PRIVATE opengl32)
endif()

target_include_directories(renderze PRIVATE ${glm_SOURCE_DIR})
