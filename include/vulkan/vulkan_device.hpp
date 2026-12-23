#pragma once

#include <optional>
#include "vulkan/vulkan_context.hpp"
#include <vector>

namespace VkDeviceHPP
{
    inline std::vector<const char *> kDeviceExtensions = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};

    struct QueueFamilyIndices
    {
        std::optional<uint32_t> graphicsFamily;
        std::optional<uint32_t> presentFamily;

        [[nodiscard]] bool isComplete() const noexcept
        {
            return graphicsFamily.has_value() && presentFamily.has_value();
        }
    };

    int rateDeviceSuitability(VkPhysicalDevice device);
    VulkanContext::VulkanContext pickPhysicalDevice(VulkanContext::VulkanContext& vulkan);
    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface);
    std::vector<VkDeviceQueueCreateInfo> createPresentationQueue(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, float *queuePriority);
    void createLogicalDevice(VulkanContext::VulkanContext &vulkan);
    bool checkDeviceExtensionSupport(VkPhysicalDevice device, std::vector<const char *> &deviceExtensions);
    bool isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR surface);
}