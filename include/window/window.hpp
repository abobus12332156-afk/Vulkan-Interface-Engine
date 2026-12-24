#pragma once

#include <cstdint>
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_wayland.h>
#include <wayland-client-protocol.h>
#include "vulkan/vulkan_context.hpp"

namespace Window
{
    struct GLFW_WINDOW
    {
        const uint32_t WIDTH = 800;
        const uint32_t HEIGHT = 600;

        GLFWwindow* window;

        wl_surface* wlSurface;
    };

    GLFW_WINDOW initWindow();

    wl_surface* glfwGetWindowWayland(GLFWwindow* window);

    void glfwDestroy(GLFWwindow* window);
    void mainLoop(GLFWwindow* window, VulkanContext::VulkanContext context);
}