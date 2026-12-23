#include <iostream>
#include <vulkan/vulkan.h>
#include "vulkan/vulkan_image_views.hpp"
#include "vulkan/init_vulkan.hpp"
#include "vulkan/vulkan_context.hpp"

namespace VulkanImageViews
{
    VkSwapChainHPP::SwapChainContext createImageViews(VkSwapChainHPP::SwapChainContext context, VulkanContext::VulkanContext vulkan_context)
    {
        context.imageViews.resize(context.imageViews.size());

        for (size_t i = 0; i < context.imageViews.size(); i++)
        {
            VkImageViewCreateInfo createInfo = {};
            createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            createInfo.image = context.images[i];
            createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            createInfo.format = context.format;
            createInfo.components.r = VK_COMPONENT_SWIZZLE_R;
            createInfo.components.g = VK_COMPONENT_SWIZZLE_G;
            createInfo.components.b = VK_COMPONENT_SWIZZLE_B;
            createInfo.components.a = VK_COMPONENT_SWIZZLE_A;
            createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            createInfo.subresourceRange.baseMipLevel = 0;
            createInfo.subresourceRange.levelCount = 1;
            createInfo.subresourceRange.baseArrayLayer = 0;
            createInfo.subresourceRange.layerCount = 1;

            if (vkCreateImageView(vulkan_context.device, &createInfo, nullptr, &context.imageViews[i]) != VK_SUCCESS)
            {
                std::cerr << "failed to create image views!\n";
            }
        }

        return context;
    }
}
