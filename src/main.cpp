#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>
#include <iostream>
#include <oneapi/tbb/detail/_task.h>
#include <vulkan/vulkan_core.h>
#include "window/window.hpp"
#include "vulkan/init_vulkan.hpp"
#include "vulkan/destroy_vulkan.hpp"
#include "vulkan/vulkan_context.hpp"

Window::GLFW_WINDOW initGLFW()
{
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_WAYLAND);

    if (!glfwInit())
    {
        std::cerr << "Cannot initialize window!";
        return {800, 600, nullptr};
    }

    Window::GLFW_WINDOW glfwWindow = Window::initWindow();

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

void startMainLoop(Window::GLFW_WINDOW glfwWindow, VulkanContext::VulkanContext& context)
{

    if (glfwWindow.window == nullptr)
    {
        std::cerr << "Window is nullptr!\n";
    }

    Window::mainLoop(glfwWindow.window, context);
}

int main()
{
    Window::GLFW_WINDOW glfwWindow = initGLFW();

    if (glfwWindow.window == nullptr)
    {
        std::cerr << "Window is nullptr!\n";
        return 1;
    }
        
    VulkanContext::VulkanContext vulkan = InitVkHPP::initVulkan(glfwWindow.wlSurface, glfwWindow.window);

    if (vulkan.instance == nullptr) 
    {
        std::cerr << "Cannot initialize instance!\n";
        Window::glfwDestroy(glfwWindow.window);
        return 1;
    }

    startMainLoop(glfwWindow, vulkan);

    VkDevice device = vulkan.device;

    DestroyVkHPP::destroyVk(vulkan.instance, vulkan.debugMessenger, device, vulkan.surface, vulkan.swapchain.handle, vulkan.swapchain, vulkan);

    Window::glfwDestroy(glfwWindow.window);

    return 0;
}
