#ifndef VISAAH_RENDERER_H
#define VISAAH_RENDERER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include <fstream>
#include <sstream>
#include <string>

const unsigned int screenWidth = 800;
const unsigned int screenHeight = 600;

class Renderer {
public:
    Renderer();
    ~Renderer();

    void initialize();
    void update();
    void render();
    void cleanup();

    bool isRunning();

private:
    GLFWwindow* _window = nullptr;
    unsigned int _shaderProgram = 0;

    unsigned int _VAO = 0;
    unsigned int _VBO = 0;
    unsigned int _EBO = 0;

    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    void processInput(GLFWwindow *window);

};

#endif
