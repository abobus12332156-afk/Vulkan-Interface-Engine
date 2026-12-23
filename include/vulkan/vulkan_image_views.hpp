#pragma once
#include "vulkan_context.hpp"


namespace VkImageViewsHPP
{
    VkSwapChainHPP::SwapChainContext createImageViews(VkSwapChainHPP::SwapChainContext context, VulkanContext::VulkanContext vulkan_context);
}
