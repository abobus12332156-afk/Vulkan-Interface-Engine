#include "window.hpp"
#include <cstdint>
#include <iostream>

GLFW_WINDOW initWindow()
{
    GLFW_WINDOW glfwWindow;

    const uint32_t WIDTH = 800;
    const uint32_t HEIGHT = 600;


    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);

    // for prototipe
    glfwWindowHint(GLFW_RESIZABLE,  GLFW_FALSE);

    glfwWindow.window = glfwCreateWindow(WIDTH, HEIGHT, "VulkanInterfaceEngine", nullptr, nullptr);
    
    return {glfwWindow.WIDTH, glfwWindow.HEIGHT, glfwWindow.window};
}

void mainLoop(GLFWwindow* window)
{
    std::cout << "Starting event loop\n";
    while (!glfwWindowShouldClose(window)) 
    {
        glfwPollEvents();
    }
}
