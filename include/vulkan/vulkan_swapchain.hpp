#pragma once

#include <cstdint>
#include <vector>
#include <vulkan/vulkan.h>

struct GLFWwindow;

namespace VkSwapChainHPP
{
    struct SwapChainContext
    {
        VkSwapchainKHR handle = VK_NULL_HANDLE;
        std::vector<VkImage> images;
        VkSurfaceFormatKHR surfaceFormat{};
        VkFormat format = VK_FORMAT_UNDEFINED;
        std::vector<VkImageView> imageViews;
        VkExtent2D extent{};

        std::vector<VkFramebuffer> framebuffers;
    };

    struct SwapChainSupportDetails
    {
        VkSurfaceCapabilitiesKHR capabilities{};
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presentModes;
    };

    SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR surface);
    VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
    VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, GLFWwindow* window);
    SwapChainContext createSwapChain(VkPhysicalDevice physicalDevice, VkDevice device, VkSurfaceKHR surface, GLFWwindow* window);
}