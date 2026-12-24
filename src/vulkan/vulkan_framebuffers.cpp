#include "vulkan/vulkan_framebuffers.hpp"

#include <iostream>
#include <ostream>
#include <vector>
#include <oneapi/tbb/detail/_task.h>
#include <vulkan/vulkan_core.h>
#include "vulkan/vulkan_swapchain.hpp"
#include "vulkan/vulkan_context.hpp"

namespace VkFramebuffersHPP
{
    VkSwapChainHPP::SwapChainContext createFramebuffers(
    VkSwapChainHPP::SwapChainContext swapContext,
    VulkanContext::VulkanContext context)
    {
        swapContext.framebuffers.clear();
        swapContext.framebuffers.resize(swapContext.imageViews.size());

        std::cout << "Image views: " << swapContext.imageViews.size() << '\n';

        for (size_t i = 0; i < swapContext.imageViews.size(); i++)
        {
            VkImageView attachments[] = {
                swapContext.imageViews[i]
            };

            VkFramebufferCreateInfo framebufferCreateInfo{};
            framebufferCreateInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            framebufferCreateInfo.renderPass = context.renderPass;
            framebufferCreateInfo.attachmentCount = 1;
            framebufferCreateInfo.pAttachments = attachments;
            framebufferCreateInfo.width = swapContext.extent.width;
            framebufferCreateInfo.height = swapContext.extent.height;
            framebufferCreateInfo.layers = 1;

            if (vkCreateFramebuffer(
                context.device,
                &framebufferCreateInfo,
                nullptr,
                &swapContext.framebuffers[i]
            ) != VK_SUCCESS)
            {
                throw std::runtime_error("Failed to create framebuffer");
            }
        }

        return swapContext;
    }
}
