#include "vulkan/init_vulkan.hpp"
#define VK_USE_PLATFORM_WAYLAND_KHR
#include <vulkan/vulkan_core.h>
#include "GLFW/glfw3.h"
#include <iostream>
#include <vulkan/vulkan_wayland.h>
#include "vulkan/vulkan_swapchain.hpp"
#include "vulkan/vulkan_debug_messenger.hpp"
#include "vulkan/vulkan_context.hpp"
#include "vulkan/vulkan_surface.hpp"
#include "vulkan/vulkan_instance.hpp"
#include "vulkan/vulkan_image_views.hpp"

namespace InitVkHPP
{
    VulkanContext::VulkanContext initVulkan(wl_surface *wlSurface, GLFWwindow *window)
    {
        VulkanContext::VulkanContext context{};

        VkApplicationInfo appInfo = VulkanInstance::createApplicationInfo();
        context.instance = VulkanInstance::createInstance(appInfo);

        if (context.instance == nullptr)
        {
            std::cout << "Failed to create instance info!\n";
            return {nullptr, nullptr};
        }

        VkDebugMessengerHPP::setupDebugMessenger(context.instance, context.debugMessenger);

        VulkanSurface::createWaylandSurfaceKHR(wlSurface, context);

        context = VkDeviceHPP::pickPhysicalDevice(context);

        context.score = VkDeviceHPP::rateDeviceSuitability(context.physicalDevice);

        VkDeviceHPP::createLogicalDevice(context);

        VkSwapChainHPP::SwapChainContext swapContext = VkSwapChainHPP::createSwapChain(context.physicalDevice, context.device, context.surface, window);

        context.swapchain = swapContext;

        swapContext = VkImageViewsHPP::createImageViews(context.swapchain, context);

        return context;
    }
}
