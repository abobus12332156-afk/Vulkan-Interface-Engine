#include "vulkan/vulkan_render_pass.hpp"

#include <iostream>
#include <ostream>

#include "vulkan/vulkan_device.hpp"

namespace VkRenderPassHPP
{
    VulkanContext::VulkanContext createRenderPass(VulkanContext::VulkanContext context)
    {
        VkAttachmentDescription colorAttachments{};
        colorAttachments.format = context.swapchain.format;
        colorAttachments.samples = VK_SAMPLE_COUNT_1_BIT;
        colorAttachments.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachments.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachments.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachments.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachments.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachments.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference colorAttachmentRef{};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpasses{};
        subpasses.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpasses.colorAttachmentCount = 1;
        subpasses.pColorAttachments = &colorAttachmentRef;

        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.srcAccessMask = 0;
        dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

        VkRenderPass renderPass{};

        VkRenderPassCreateInfo renderPassCreateInfo{};
        renderPassCreateInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassCreateInfo.pNext = nullptr;
        renderPassCreateInfo.attachmentCount = 1;
        renderPassCreateInfo.pAttachments = &colorAttachments;
        renderPassCreateInfo.subpassCount = 1;
        renderPassCreateInfo.pSubpasses = &subpasses;
        renderPassCreateInfo.dependencyCount = 1;
        renderPassCreateInfo.pDependencies = &dependency;

        if (vkCreateRenderPass(context.device, &renderPassCreateInfo, nullptr, &renderPass) != VK_SUCCESS)
        {
            std::cerr << "Failed to create render pass\n";
        }

        context.renderPass = renderPass;

        return context;
    }

    void startRenderPass(VulkanContext::VulkanContext context, uint32_t imageIndex)
    {
        VkRenderPassBeginInfo renderPassBeginInfo{};
        renderPassBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassBeginInfo.renderPass = context.renderPass;
        renderPassBeginInfo.framebuffer = context.swapchain.framebuffers.at(imageIndex);
        renderPassBeginInfo.renderArea.offset = { 0, 0 };
        renderPassBeginInfo.renderArea.extent = context.swapchain.extent;
        VkClearValue clearColor = {{{0.0f, 0.0f, 0.0f, 1.0f}}};
        renderPassBeginInfo.clearValueCount = 1;
        renderPassBeginInfo.pClearValues = &clearColor;

        vkCmdBeginRenderPass(context.commandBuffer, &renderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);

        vkCmdBindPipeline(context.commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, context.pipeline);

        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = context.swapchain.extent.width;
        viewport.height = context.swapchain.extent.height;
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;
        vkCmdSetViewport(context.commandBuffer, 0, 1, &viewport);

        VkRect2D scissor{};
        scissor.offset = { 0, 0 };
        scissor.extent = context.swapchain.extent;
        vkCmdSetScissor(context.commandBuffer, 0, 1, &scissor);
    }

    void drawRenderPass(VulkanContext::VulkanContext context)
    {
        vkCmdDraw(context.commandBuffer, 3, 1, 0, 0);
    }

    void endRenderPass(VulkanContext::VulkanContext context)
    {
        vkCmdEndRenderPass(context.commandBuffer);
    }
}
