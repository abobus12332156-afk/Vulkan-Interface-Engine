#pragma once
#include <string>
#include <vector>

#include "vulkan_context.hpp"

namespace VkGraphicsPipelineHPP
{
    static std::vector<char> readFile(const std::string& filename);
    VkShaderModule createShaderModule(const std::vector<char>& code, VulkanContext::VulkanContext context);
    VulkanContext::VulkanContext createGraphicsPipeline(VulkanContext::VulkanContext context);
}
