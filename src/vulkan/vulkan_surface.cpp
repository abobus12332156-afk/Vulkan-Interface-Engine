#include <iostream>
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include "vulkan/init_vulkan.hpp"

namespace VulkanSurface
{
    VkSurfaceKHR createWaylandSurfaceKHR(wl_surface *wlSurface, VulkanContext::VulkanContext &vulkan) {
        VkWaylandSurfaceCreateInfoKHR createInfo{};
        createInfo.sType =
                VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR;
        createInfo.surface =
                wlSurface;
        createInfo.display =
                glfwGetWaylandDisplay();

        if (vkCreateWaylandSurfaceKHR(vulkan.instance, &createInfo, nullptr, &vulkan.surface) != VK_SUCCESS) {
            std::cerr << "failed to create window surface!\n";
        }

        return vulkan.surface;
    }
}