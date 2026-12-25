#ifndef VISAAH_RENDERER_H
#define VISAAH_RENDERER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

const unsigned int screenWidth = 800;
const unsigned int screenHeight = 600;

int renderWindow();

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

#endif