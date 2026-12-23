#include "../../include/window/window.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <csignal>
#include <vulkan/vulkan_wayland.h>
#include <GLFW/glfw3native.h>

volatile std::sig_atomic_t running = 1;

void signalHandler(int signal)
{
    running = 0;
}

void glfwDestroy(GLFWwindow* window)
{
    std::cout << "=== Destroying GLFW ===\n";
    std::cout << "Destroying all...\n";
    glfwDestroyWindow(window);
    glfwTerminate();
    std::cout << "All destroyed\n";
}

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

    if (glfwWindow.window == nullptr)
    {
        std::cerr << "Failed to create GLFW window!\n";
    }
    
    return {glfwWindow.WIDTH, glfwWindow.HEIGHT, glfwWindow.window};
}

wl_surface* glfwGetWindowWayland(GLFWwindow* window)
{
    return glfwGetWaylandWindow(window);
}

void mainLoop(GLFWwindow* window)
{
    std::signal(SIGINT, signalHandler);
    std::cout << "Starting event loop\n";
    while (!glfwWindowShouldClose(window) && running) 
    {
        glfwPollEvents();
    }
}
