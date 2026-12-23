#pragma once
#include "vulkan_swapchain.hpp"

namespace VulkanContext
{
    struct VulkanContext
    {
        VkInstance instance = VK_NULL_HANDLE;
        VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;
        VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;

        VkPhysicalDeviceProperties deviceProperties{};
        VkPhysicalDeviceFeatures deviceFeatures{};

        int score = 0;

        VkDevice device = VK_NULL_HANDLE;
        VkSurfaceKHR surface = VK_NULL_HANDLE;

        VkSwapChainHPP::SwapChainContext swapchain{};

        VkImageView imageView = VK_NULL_HANDLE;
    };
}
