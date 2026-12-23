#pragma once
#include "vulkan_swapchain.hpp"


namespace DestroyVkHPP
{
    void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, VkDevice device, VkSurfaceKHR surface, VkSwapchainKHR& swapChain, VkSwapChainHPP::SwapChainContext& context);
}
