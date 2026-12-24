#include "vulkan/vulkan_command_buffer.hpp"
#include <iostream>
#include <ostream>
#include "vulkan/vulkan_context.hpp"
#include <stdexcept>
#include "vulkan/vulkan_render_pass.hpp"

namespace VkCommandBufferHPP
{
    VulkanContext::VulkanContext createCommandBuffer(VulkanContext::VulkanContext context)
    {
        VkCommandBufferAllocateInfo commandBufferAllocateInfo{};

        commandBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        commandBufferAllocateInfo.commandPool = context.commandPool;
        commandBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        commandBufferAllocateInfo.commandBufferCount = 1;

        if (vkAllocateCommandBuffers(
            context.device,
            &commandBufferAllocateInfo,
            &context.commandBuffer
        ) != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to allocate command buffer");
        }

        return context;
    }

    void endCommandBuffer(VulkanContext::VulkanContext context)
    {
        vkEndCommandBuffer(context.commandBuffer);
    }

    void recordCommandBuffer(VulkanContext::VulkanContext context, uint32_t imageIndex)
    {
        VkCommandBufferBeginInfo beginInfo;
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.pNext = nullptr;
        beginInfo.flags = 0;
        beginInfo.pInheritanceInfo = nullptr;

        if (vkBeginCommandBuffer(context.commandBuffer, &beginInfo) != VK_SUCCESS)
        {
            std::cerr << "Failed to begin command buffer\n";
        }
        VkRenderPassHPP::startRenderPass(context, imageIndex);
        VkRenderPassHPP::drawRenderPass(context);
        VkRenderPassHPP::endRenderPass(context);

        endCommandBuffer(context);
    }
}