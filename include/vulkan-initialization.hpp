#pragma once

#include <cstdint>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

struct VulkanContext
{
    VkInstance instance = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;
};

VkApplicationInfo createInstance();
VkInstance instanceCreateInfo(VkApplicationInfo& appInfo);
void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger);
VulkanContext initVulkan();
