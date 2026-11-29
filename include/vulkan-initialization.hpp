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
};

struct QueueFamilyIndices
{
    std::optional<uint32_t> graphicsFamily;

    bool isComplete()
    {
        return graphicsFamily.has_value();
    }
};

VkApplicationInfo createInstance();
VkInstance instanceCreateInfo(VkApplicationInfo& appInfo);
bool isDeviceSuitable(VkPhysicalDevice device);
int rateDeviceSuitability(VkPhysicalDevice device);
void pickPhysicalDevice(VulkanContext& vulkan);
void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger);
VulkanContext initVulkan();
