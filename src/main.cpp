#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>
#include <iostream>
#include <oneapi/tbb/detail/_task.h>
#include <vulkan/vulkan_core.h>
#include "window/window.hpp"
#include "vulkan/init_vulkan.hpp"
#include "vulkan/destroy_vulkan.hpp"
#include "vulkan/vulkan_context.hpp"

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
        glfwTerminate();
        return {glfwWindow.WIDTH, glfwWindow.HEIGHT, nullptr};
    }

    std::cout << "Window created\n";

    glfwWindow.wlSurface = glfwGetWaylandWindow(glfwWindow.window);

    return glfwWindow; 

}

void startMainLoop(GLFW_WINDOW glfwWindow)
{

    if (glfwWindow.window == nullptr)
    {
        std::cerr << "Window is nullptr!\n";
    }

    mainLoop(glfwWindow.window);
}

int main()
{
    GLFW_WINDOW glfwWindow = initGLFW();

    if (glfwWindow.window == nullptr)
    {
        std::cerr << "Window is nullptr!\n";
        return 1;
    }
        
    VulkanContext::VulkanContext vulkan = InitVkHPP::initVulkan(glfwWindow.wlSurface, glfwWindow.window);

    if (vulkan.instance == nullptr) 
    {
        std::cerr << "Cannot initialize instance!\n";
        glfwDestroy(glfwWindow.window);
        return 1;
    }

    startMainLoop(glfwWindow);

    VkDevice device = vulkan.device;

    DestroyVkHPP::destroyVk(vulkan.instance, vulkan.debugMessenger, device, vulkan.surface, vulkan.swapchain.handle, vulkan.swapchain);

    glfwDestroy(glfwWindow.window);

    return 0;
}
