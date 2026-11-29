#pragma once

#include <cstdint>
#include <optional>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

struct VulkanContext
{
    VkInstance instance = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;

    VkPhysicalDeviceProperties deviceProperties{};
    VkPhysicalDeviceFeatures deviceFeatures{};

    int score = 0;

    VkDevice device = VK_NULL_HANDLE;
};

struct QueueFamilyIndices
{
    std::optional<uint32_t> graphicsFamily;

    bool isComplete()
    {
        return graphicsFamily.has_value();
    }
};

VkApplicationInfo createApplicationInfo();
VkInstance createInstance(VkApplicationInfo& appInfo);
int rateDeviceSuitability(VkPhysicalDevice device);
VulkanContext pickPhysicalDevice(VulkanContext& vulkan);
QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);
void createLogicalDevice(VulkanContext& vulkan);
bool isDeviceSuitable(VkPhysicalDevice device);
void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, VkDevice device);
VulkanContext initVulkan();
