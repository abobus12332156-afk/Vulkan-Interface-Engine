#pragma once

#include <vector>
#include <vulkan/vulkan_core.h>

namespace VulkanInstance
{
    VkApplicationInfo createApplicationInfo();
    std::vector<const char *> getRequiredExtensions();
    VkInstance createInstance(VkApplicationInfo &appInfo);
}