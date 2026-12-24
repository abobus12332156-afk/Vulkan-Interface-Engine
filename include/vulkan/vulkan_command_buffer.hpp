#include "vulkan_context.hpp"

namespace VkCommandBufferHPP
{
    VulkanContext::VulkanContext createCommandBuffer(VulkanContext::VulkanContext context);
    void recordCommandBuffer(VulkanContext::VulkanContext context, uint32_t imageIndex);
    void endCommandBuffer(VulkanContext::VulkanContext context);
}
