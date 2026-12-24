#pragma once

#include <GLFW/glfw3.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_wayland.h>

#include "vulkan_context.hpp"

namespace InitVkHPP
{
    VkApplicationInfo createApplicationInfo();
    VkInstance createInstance(VkApplicationInfo& appInfo);
    VulkanContext::VulkanContext initVulkan(wl_surface* wlSurface, GLFWwindow *window);
}
