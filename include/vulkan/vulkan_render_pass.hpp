#pragma once
#include "vulkan_context.hpp"

namespace VkRenderPassHPP
{
    VulkanContext::VulkanContext createRenderPass(VulkanContext::VulkanContext context);
    void startRenderPass(VulkanContext::VulkanContext context, uint32_t imageIndex);
    void drawRenderPass(VulkanContext::VulkanContext context);
    void endRenderPass(VulkanContext::VulkanContext context);
}
