#include <iostream>
#include "window.hpp"
#include "vulkan-initialization.hpp"

void initGLFW()
{
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);

    if (!glfwInit())
    {
        std::cerr << "Cannot initialize window!";
        return;
    }

    GLFW_WINDOW glfwWindow = initWindow();

    if (!glfwWindow.window)
    {
        std::cerr << "Window is empty";
        return;
    }

    std::cout << "Window created\n";

    mainLoop(glfwWindow.window);

    glfwDestroy(glfwWindow.window);

    return;

}

int main()
{
    initVulkan();

    initGLFW();

    return 0;
}
