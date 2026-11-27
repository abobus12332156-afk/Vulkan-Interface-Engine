#include <cstdint>
#include <iostream>
#include <GLFW/glfw3.h>

struct GLFW_WINDOW
{
    const uint32_t WIDTH = 800;
    const uint32_t HEIGHT = 600;

    GLFWwindow* window;
};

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

int main()
{
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);

    if (!glfwInit())
    {
        std::cerr << "Cannot initializze window!";
        return 1;
    }

    GLFW_WINDOW glfwWindow = initWindow();

    if (!glfwWindow.window)
    {
        std::cerr << "Window is empty";
        return 1;
    }

    std::cout << "Window created\n";

    mainLoop(glfwWindow.window);

    glfwDestroyWindow(glfwWindow.window);
    glfwTerminate();

    return 0;
}
