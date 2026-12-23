#include <iostream>

#include "vulkan/destroy_vulkan.hpp"

#include "vulkan/vulkan_debug_messenger.hpp"
#include "vulkan/vulkan_validation_layers.hpp"

namespace DestroyVkHPP
{
    void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, VkDevice device, VkSurfaceKHR surface, VkSwapchainKHR& swapChain, VkSwapChainHPP::SwapChainContext& context)
    {
        std::cout << "=== Destroying Vulkan ===\n";
        std::cout << "Destoying all...\n";
        for (auto imageView : context.imageViews)
        {
            vkDestroyImageView(device, imageView, nullptr);
        }
        if (swapChain != VK_NULL_HANDLE) vkDestroySwapchainKHR(device, swapChain, nullptr);
        if (surface != VK_NULL_HANDLE) vkDestroySurfaceKHR(instance, surface, nullptr);
        if (device != VK_NULL_HANDLE) vkDestroyDevice(device, nullptr);
        if (VkValidLayers::enableValidationLayers)
        {
            VkDebugMessengerHPP::DestroyDebugUtilsMessengerETX(instance, debugMessenger, nullptr);
        }
        vkDestroyInstance(instance, nullptr);
        std::cout << "All destroyed\n";
    }
}
