#pragma once
#include "vulkan_swapchain.hpp"
#include <vector>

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

        VkShaderModule vertShader = VK_NULL_HANDLE;
        VkShaderModule fragShader = VK_NULL_HANDLE;

        std::vector<VkPipelineShaderStageCreateInfo> shaderStages;

        VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;

        VkRenderPass renderPass = VK_NULL_HANDLE;

        VkPipeline pipeline = VK_NULL_HANDLE;

        VkCommandPool commandPool = VK_NULL_HANDLE;

        VkCommandBuffer commandBuffer = VK_NULL_HANDLE;

        VkSemaphore imageAvailableSemaphore = VK_NULL_HANDLE;
        VkSemaphore renderFinishedSemaphore = VK_NULL_HANDLE;
        VkFence inFlightFence = VK_NULL_HANDLE;
    };
}