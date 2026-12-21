#pragma once

#include <GLFW/glfw3.h>
#include <cstdint>
#include <optional>
#include <vector>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_wayland.h>

struct SwapChainContext
{
    VkSwapchainKHR handle = VK_NULL_HANDLE;
    std::vector<VkImage> images;
    VkSurfaceFormatKHR surfaceFormat{};
    VkFormat format = VK_FORMAT_UNDEFINED;
    std::vector<VkImageView> imageViews;
};

struct VulkanContext
{
    VkInstance instance = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;

    VkPhysicalDeviceProperties deviceProperties{};
    VkPhysicalDeviceFeatures deviceFeatures{};

    int score = 0;

    VkDevice device = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    SwapChainContext swapchain{};
};

struct QueueFamilyIndices
{
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;

    bool isComplete()
    {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }
};

struct SwapChainSupportDetails
{
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

VkApplicationInfo createApplicationInfo();
VkInstance createInstance(VkApplicationInfo& appInfo);
int rateDeviceSuitability(VkPhysicalDevice device);
VulkanContext pickPhysicalDevice(VulkanContext& vulkan);
QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface);
void createLogicalDevice(VulkanContext& vulkan);
bool isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR surface);
void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, VkDevice device, VkSurfaceKHR surface, VkSwapchainKHR& swapChain, SwapChainContext& context);
VulkanContext initVulkan(wl_surface* wlSurface, GLFWwindow *window);
