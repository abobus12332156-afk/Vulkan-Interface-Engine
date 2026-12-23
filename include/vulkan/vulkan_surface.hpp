#pragma once

#include "vulkan/vulkan_context.hpp"

namespace VulkanSurface
{
    VkSurfaceKHR createWaylandSurfaceKHR(wl_surface *wlSurface, VulkanContext::VulkanContext &vulkan);
}
