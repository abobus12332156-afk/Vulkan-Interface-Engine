#pragma once

#include <cstdint>
#include <GLFW/glfw3.h>

struct GLFW_WINDOW
{
    const uint32_t WIDTH = 800;
    const uint32_t HEIGHT = 600;

    GLFWwindow* window;
};

GLFW_WINDOW initWindow();
void mainLoop(GLFWwindow* window);
