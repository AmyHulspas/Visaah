#ifndef VISAAH_RENDERER_H
#define VISAAH_RENDERER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

const unsigned int screenWidth = 800;
const unsigned int screenHeight = 600;

class Renderer {
public:
    Renderer();
    ~Renderer();

    void initialize();
    void update();
    void render();

private:
    int renderWindow();
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int EBO = 0;

    void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    void processInput(GLFWwindow *window);

}

#endif