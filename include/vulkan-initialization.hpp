#pragma once

#include <cstdint>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
VkApplicationInfo createInstance();
VkInstance instanceCreateInfo(VkApplicationInfo& appInfo);
void initVulkan();
