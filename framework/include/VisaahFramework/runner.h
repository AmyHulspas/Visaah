#ifndef VISAAH_RUNNER_H
#define VISAAH_RUNNER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <VisaahFramework/renderer.h>

class Runner {
public:
    Runner();
    ~Runner();

    void run();

private:
    Renderer* renderer;
};

#endif