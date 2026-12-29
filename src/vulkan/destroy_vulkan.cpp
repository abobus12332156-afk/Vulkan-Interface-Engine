#include <iostream>
#include "vulkan/destroy_vulkan.hpp"
#include "vulkan/vulkan_debug_messenger.hpp"
#include "vulkan/vulkan_validation_layers.hpp"
#include "vulkan/vulkan_context.hpp"

namespace DestroyVkHPP
{
    void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, VkDevice device, VkSurfaceKHR surface, VkSwapchainKHR& swapChain, VkSwapChainHPP::SwapChainContext& context, VulkanContext::VulkanContext vulkan_context)
    {
        std::cout << "=== Destroying Vulkan ===\n";
        std::cout << "Destoying all...\n";
        vkDeviceWaitIdle(vulkan_context.device);
        vkDestroySemaphore(device, vulkan_context.imageAvailableSemaphore, nullptr);
        vkDestroySemaphore(device, vulkan_context.renderFinishedSemaphore, nullptr);
        vkDestroyFence(device, vulkan_context.inFlightFence, nullptr);
        vkDestroyCommandPool(vulkan_context.device, vulkan_context.commandPool, nullptr);
        for (auto framebuffer : context.framebuffers)
        {
            vkDestroyFramebuffer(device, framebuffer, nullptr);
        }
        vkDestroyPipeline(vulkan_context.device, vulkan_context.pipeline, nullptr);
        vkDestroyPipelineLayout(vulkan_context.device, vulkan_context.pipelineLayout, nullptr);
        vkDestroyRenderPass(vulkan_context.device, vulkan_context.renderPass, nullptr);
        vkDestroyShaderModule(vulkan_context.device, vulkan_context.vertShader, nullptr);
        vkDestroyShaderModule(vulkan_context.device, vulkan_context.fragShader, nullptr);
        for (auto imageView : context.imageViews)
        {
            vkDestroyImageView(device, imageView, nullptr);
        }
        if (swapChain != VK_NULL_HANDLE) vkDestroySwapchainKHR(device, swapChain, nullptr);
        if (surface != VK_NULL_HANDLE) vkDestroySurfaceKHR(instance, surface, nullptr);
        if (device != VK_NULL_HANDLE) vkDestroyDevice(device, nullptr);
        if (VkValidLayers::enableValidationLayers)
        {
            VkDebugMessengerHPP::DestroyDebugUtilsMessengerETX(instance, debugMessenger, nullptr);
        }
        vkDestroyInstance(instance, nullptr);
        std::cout << "All destroyed\n";
    }
}
