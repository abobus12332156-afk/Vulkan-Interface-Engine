#include "vulkan/vulkan_synchronization.hpp"

#include <iostream>
#include <stdexcept>
#include <vulkan/vulkan_core.h>
#include "vulkan/vulkan_context.hpp"
#include "vulkan/vulkan_device.hpp"

namespace VkSyncHPP
{
    VulkanContext::VulkanContext createSyncObjects(
     VulkanContext::VulkanContext context)
    {
        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        if (vkCreateSemaphore(
            context.device,
            &semaphoreInfo,
            nullptr,
            &context.imageAvailableSemaphore
        ) != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to create imageAvailableSemaphore");
        }

        if (vkCreateSemaphore(
            context.device,
            &semaphoreInfo,
            nullptr,
            &context.renderFinishedSemaphore
        ) != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to create renderFinishedSemaphore");
        }

        if (vkCreateFence(
            context.device,
            &fenceInfo,
            nullptr,
            &context.inFlightFence
        ) != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to create inFlightFence");
        }

        return context;
    }
}
