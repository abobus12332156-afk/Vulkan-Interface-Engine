#include "vulkan/vulkan_command_pool.hpp"

#include <iostream>
#include <ostream>

#include "vulkan/vulkan_device.hpp"

namespace VkCommandPoolHPP
{
    VulkanContext::VulkanContext createCommandPool(VulkanContext::VulkanContext context)
    {
        VkCommandPool commandPool;

        VkDeviceHPP::QueueFamilyIndices queueFamilyIndices = VkDeviceHPP::findQueueFamilies(context.physicalDevice, context.surface);

        VkCommandPoolCreateInfo commandPoolCreateInfo{};
        commandPoolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        commandPoolCreateInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        commandPoolCreateInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily.value();

        if (vkCreateCommandPool(context.device, &commandPoolCreateInfo, nullptr, &commandPool) != VK_SUCCESS)
        {
            std::cout << "Failed to create command pool\n";
        }
        context.commandPool = commandPool;

        return context;
    }
}
