#include <iostream>
#include <vulkan/vulkan_core.h>
#include "window.hpp"
#include "vulkan-initialization.hpp"

GLFW_WINDOW initGLFW()
{
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);

    if (!glfwInit())
    {
        std::cerr << "Cannot initialize window!";
        return {800, 600, nullptr};
    }

    GLFW_WINDOW glfwWindow = initWindow();

    if (!glfwWindow.window)
    {
        std::cerr << "Window is empty";
        return {glfwWindow.WIDTH, glfwWindow.HEIGHT, nullptr};
    }

    std::cout << "Window created\n";

    return glfwWindow; 

}

void startMainLoop(GLFW_WINDOW glfwWindow)
{

    if (glfwWindow.window == nullptr)
    {
        std::cerr << "Window is nullptr!\n";
    }

    mainLoop(glfwWindow.window);

    std::cout << "=== Destroying GLFW ===\n";
    glfwDestroy(glfwWindow.window);
}

int main()
{
    GLFW_WINDOW glfwWindow = initGLFW();

    if (glfwWindow.window == nullptr)
    {
        std::cerr << "Window is nullptr!\n";
        return 1;
    }
        
    VkInstance instance = initVulkan();

    startMainLoop(glfwWindow);

    std::cout << "=== Destroying Vulkan ===\n";
    destroyVk(instance);

    return 0;
}
