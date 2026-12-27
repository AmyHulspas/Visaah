cmake_minimum_required(VERSION 3.20)
project(Visaah LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Copy shaders into the build directory
file(COPY
    ${CMAKE_SOURCE_DIR}/framework/shaders
    DESTINATION ${CMAKE_BINARY_DIR}
)

set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL REQUIRED)

add_subdirectory(external)

#Framework
add_library(Visaah
    framework/src/renderer.cpp
    framework/src/runner.cpp
)

target_include_directories(Visaah PUBLIC
    framework/include
)

target_link_libraries(Visaah
    PUBLIC
        glfw
        glad
        OpenGL::GL
        glm::glm
        imgui
)

#Demo
add_executable(demo
    demo/main.cpp
)

target_link_libraries(demo
    Visaah
)
