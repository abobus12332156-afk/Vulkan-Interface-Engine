#pragma once
#include "vulkan_swapchain.hpp"
#include "vulkan/vulkan_context.hpp"

namespace DestroyVkHPP
{
    void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, VkDevice device, VkSurfaceKHR surface, VkSwapchainKHR& swapChain, VkSwapChainHPP::SwapChainContext& context, VulkanContext::VulkanContext vulkan_context);
}
