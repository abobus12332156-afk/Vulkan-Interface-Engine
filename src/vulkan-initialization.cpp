#include "vulkan-initialization.hpp"
#include "window.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <ios>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>
#include <wayland-client-protocol.h>
#define VK_USE_PLATFORM_WAYLAND_KHR
#include <vulkan/vulkan.h>
#include <vulkan/vk_platform.h>
#include <vulkan/vulkan_core.h>
#include <algorithm>

#include "GLFW/glfw3.h"
#include <GLFW/glfw3native.h>
#include <iostream>
#include <vulkan/vulkan_wayland.h>

const std::vector<const char *> validationLayers = {
    "VK_LAYER_KHRONOS_validation"
};

std::vector<const char *> deviceExtensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME
};

#ifdef NDEBUG
const bool enableValidationLayers = false;
#else
const bool enableValidationLayers = true;
#endif

bool checkValidationLayerSupport() {
    uint32_t layerCount;
    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);
    vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

    for (const char *layerName: validationLayers) {
        bool layerFound = false;

        for (const auto &layerProperties: availableLayers) {
            if (strcmp(layerName, layerProperties.layerName) == 0) {
                layerFound = true;
                std::cout << "validation layers available\n";
                break;
            }
        }

        if (!layerFound) {
            return false;
        }
    }
    return true;
}

std::vector<const char *> getRequiredExtensions() {
    uint32_t glfwExtensionCount = 0;
    const char **glfwExtensions;
    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    std::vector<const char *> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

    if (enableValidationLayers) {
        extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    }

    return extensions;
}

static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageType,
    const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
    void *pUserData
) {
    std::cerr << "validation layer: " << pCallbackData->pMessage << '\n';

    return VK_FALSE;
}

VkResult createDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT *pCreateInfo,
                                      const VkAllocationCallbacks *pAllocator,
                                      VkDebugUtilsMessengerEXT *pDebugMessenger) {
    auto func = (PFN_vkCreateDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
    if (func != nullptr) {
        return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
    } else {
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
}

void setupDebugMessenger(VkInstance instance, VkDebugUtilsMessengerEXT &debugMessenger) {
    if (!enableValidationLayers) {
        return;
    }

    VkDebugUtilsMessengerCreateInfoEXT createInfo{};
    createInfo.sType =
            VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    createInfo.messageSeverity =
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    createInfo.messageType =
            VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    createInfo.pfnUserCallback =
            debugCallback;
    createInfo.pUserData =
            nullptr;

    if (createDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger) != VK_SUCCESS) {
        std::cerr << "failed to set up debug messenger!\n";
        return;
    }
}

void DestroyDebugUtilsMessengerETX(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger,
                                   const VkAllocationCallbacks *pAllocator) {
    auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)
            vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
    if (func != nullptr) {
        func(instance, debugMessenger, pAllocator);
    }
}

VkApplicationInfo createApplicationInfo() {
    if (enableValidationLayers && !checkValidationLayerSupport()) {
        std::cerr << "Validation layers requested, but not available!\n";
    }

    VkApplicationInfo appInfo{};
    appInfo.sType =
            VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName =
            "Vulkan Interface Engine";
    appInfo.applicationVersion =
            VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName =
            "VIE";
    appInfo.engineVersion =
            VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion =
            VK_API_VERSION_1_4;

    return appInfo;
}

VkInstance createInstance(VkApplicationInfo &appInfo) {
    auto requiredExtensions = getRequiredExtensions();

    VkInstanceCreateInfo createInfo{};
    createInfo.sType =
            VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo =
            &appInfo;
    createInfo.enabledExtensionCount =
            static_cast<uint32_t>(requiredExtensions.size());
    createInfo.ppEnabledExtensionNames =
            requiredExtensions.data();

    uint32_t extensionCount = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);

    std::vector<VkExtensionProperties> extensions(extensionCount);

    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data());

    std::cout << "Available extensions:\n";

    for (const auto &extension: extensions) {
        std::cout << '\t' << extension.extensionName << '\n';
    }

    if (enableValidationLayers) {
        createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
        createInfo.ppEnabledLayerNames = validationLayers.data();
    } else {
        createInfo.enabledLayerCount = 0;
    }

    uint32_t glfwExtensionCount = 0;
    const char **glfwExtensions;

    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    if (glfwExtensions == nullptr) {
        std::cerr << "Cannot get instance extensions!\n";
        return nullptr;
    }

    VkInstance instance;

    VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);

    if (result != VK_SUCCESS) {
        std::cout << "Failed to create instance!\n";
        return nullptr;
    }

    return instance;
}

int rateDeviceSuitability(VkPhysicalDevice device) {
    VulkanContext vulkan{};

    vkGetPhysicalDeviceProperties(device, &vulkan.deviceProperties);
    vkGetPhysicalDeviceFeatures(device, &vulkan.deviceFeatures);

    vulkan.score = 0;

    if (vulkan.deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
        vulkan.score += 1000;
    }

    vulkan.score += vulkan.deviceProperties.limits.maxImageDimension2D;

    if (!vulkan.deviceFeatures.geometryShader) {
        return 0;
    }

    return vulkan.score;
}

VulkanContext pickPhysicalDevice(VulkanContext &vulkan) {
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(vulkan.instance, &deviceCount, nullptr);

    if (deviceCount == 0) {
        std::cerr << "failed to find GPUs with Vulkan support!\n";
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    VkResult result = vkEnumeratePhysicalDevices(vulkan.instance, &deviceCount, devices.data());

    std::cout << result << '\n';

    int bestScore = 0;

    for (const auto &device : devices)
    {
        if (!isDeviceSuitable(device, vulkan.surface))
        {
            continue;
        }

        int score = rateDeviceSuitability(device);

        if (score > bestScore)
        {
            bestScore = score;
            vulkan.physicalDevice = device;
        }
    }

    if (vulkan.physicalDevice == VK_NULL_HANDLE) {
        std::cerr << "failed to find a suitable device!\n";
        return vulkan;
    }

    for (const auto &device: devices) {
        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(device, &properties);

        std::cout << properties.deviceName << '\n';
    }

    return vulkan;
}

QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface) {
    QueueFamilyIndices indices;

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

    std::cout << "Queue Families: " << queueFamilyCount << '\n';

    for (size_t i = 0; i < queueFamilies.size(); i++) {
        const auto &queue = queueFamilies[i];

        std::cout << "\nFamily " << i << '\n';
        std::cout << "  Queue Count: " << queue.queueCount << '\n';
        std::cout << "  Capabilities:\n";

        if (queue.queueFlags & VK_QUEUE_GRAPHICS_BIT)
            std::cout << "    Graphics\n";

        if (queue.queueFlags & VK_QUEUE_COMPUTE_BIT)
            std::cout << "    Compute\n";

        if (queue.queueFlags & VK_QUEUE_TRANSFER_BIT)
            std::cout << "    Transfer\n";

        if (queue.queueFlags & VK_QUEUE_SPARSE_BINDING_BIT)
            std::cout << "    Sparce Binding\n";

        if (queue.queueFlags & VK_QUEUE_PROTECTED_BIT)
            std::cout << "    Protected\n";
    }

    int i = 0;

    for (const auto &queueFamily: queueFamilies) {
        VkBool32 presentSupport = false;

        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            indices.graphicsFamily = i;
        }

        if (indices.isComplete()) {
            break;
        }

        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
        if (presentSupport) {
            indices.presentFamily = i;
        }

        i++;
    }

    return indices;
}

std::vector<VkDeviceQueueCreateInfo> createPresentationQueue(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, float *queuePriority) {
    VkQueue presentQueue;

    QueueFamilyIndices indices = findQueueFamilies(physicalDevice, surface);

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;

    std::vector<uint32_t> uniqueQueueFamilies = {
        indices.graphicsFamily.value()
    };

    if (indices.graphicsFamily.value() != indices.presentFamily.value()) {
        uniqueQueueFamilies.push_back(indices.presentFamily.value());
    }

    for (uint32_t queueFamily: uniqueQueueFamilies) {
        VkDeviceQueueCreateInfo queueCreateInfo{};
        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = queueFamily;
        queueCreateInfo.queueCount = 1;
        queueCreateInfo.pQueuePriorities = queuePriority;
        queueCreateInfos.push_back(queueCreateInfo);
    }

    return queueCreateInfos;
}

void createLogicalDevice(VulkanContext &vulkan) {
    QueueFamilyIndices indices = findQueueFamilies(vulkan.physicalDevice, vulkan.surface);

    VkDeviceQueueCreateInfo queueCreateInfo{};
    queueCreateInfo.sType =
            VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queueCreateInfo.queueFamilyIndex =
            indices.graphicsFamily.value();
    queueCreateInfo.queueCount = 1;

    float queuePriority = 1.0f;
    queueCreateInfo.pQueuePriorities =
            &queuePriority;

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos = createPresentationQueue(
        vulkan.physicalDevice, vulkan.surface, &queuePriority);

    VkDeviceCreateInfo createInfo{};
    createInfo.sType =
            VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    createInfo.pQueueCreateInfos =
            &queueCreateInfo;
    createInfo.queueCreateInfoCount =
            1;
    createInfo.pEnabledFeatures =
            &vulkan.deviceFeatures;
    createInfo.queueCreateInfoCount =
            static_cast<uint32_t>(queueCreateInfos.size());
    createInfo.pQueueCreateInfos =
            queueCreateInfos.data();

    createInfo.enabledExtensionCount =
        static_cast<uint32_t>(deviceExtensions.size());

    createInfo.ppEnabledExtensionNames =
        deviceExtensions.data();

    createInfo.enabledLayerCount = 0;
    createInfo.ppEnabledLayerNames = nullptr;

    if (vkCreateDevice(vulkan.physicalDevice, &createInfo, nullptr, &vulkan.device) != VK_SUCCESS) {
        std::cerr << "failed to create logical device!\n";
        return;
    }
}

VkSurfaceKHR createWaylandSurfaceKHR(wl_surface *wlSurface, VulkanContext &vulkan) {
    VkWaylandSurfaceCreateInfoKHR createInfo{};
    createInfo.sType =
            VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR;
    createInfo.surface =
            wlSurface;
    createInfo.display =
            glfwGetWaylandDisplay();

    if (vkCreateWaylandSurfaceKHR(vulkan.instance, &createInfo, nullptr, &vulkan.surface) != VK_SUCCESS) {
        std::cerr << "failed to create window surface!\n";
    }

    return vulkan.surface;
}

bool checkDeviceExtensionSupport(VkPhysicalDevice device, std::vector<const char *> &deviceExtensions) {
    uint32_t extensionCount;
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);
    std::vector<VkExtensionProperties> availableExtensions(extensionCount);
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

    std::set<std::string> requiredExtensions(deviceExtensions.begin(), deviceExtensions.end());

    for (const auto &extension : availableExtensions)
    {
        requiredExtensions.erase(extension.extensionName);
    }

    return requiredExtensions.empty();
}

SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR surface) {
    SwapChainSupportDetails details;

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &details.capabilities);

    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);

    if (formatCount != 0) {
        details.formats.resize(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, details.formats.data());
    }

    uint32_t presentModeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, nullptr);

    if (presentModeCount != 0) {
        details.presentModes.resize(presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, details.presentModes.data());
    }

    return details;
}

VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR> &availableFormats) {
    for (const auto &availableFormat: availableFormats) {
        if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB && availableFormat.colorSpace ==
            VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            return availableFormat;
        }
    }

    return availableFormats[0];
}

VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes)
{
    for (const auto availablePresentMode : availablePresentModes)
    {
        if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
        {
            return availablePresentMode;
        }
    }

    return VK_PRESENT_MODE_FIFO_KHR;
}

VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, GLFWwindow* window)
{
    if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
    {
        return capabilities.currentExtent;
    }

    int width = 0;
    int height = 0;
    glfwGetFramebufferSize(window, &width, &height);

    VkExtent2D actualExtent = {
        static_cast<uint32_t>(width),
        static_cast<uint32_t>(height)
    };

    actualExtent.width = std::clamp(
        actualExtent.width,
        capabilities.minImageExtent.width,
        capabilities.maxImageExtent.width
    );
    actualExtent.height = std::clamp(
        actualExtent.height,
        capabilities.minImageExtent.height,
        capabilities.maxImageExtent.height
    );

    return actualExtent;
}

SwapChainContext createSwapChain(VkPhysicalDevice physicalDevice, VkDevice device, VkSurfaceKHR surface, GLFWwindow *window)
{
    SwapChainSupportDetails swapChainSupport = querySwapChainSupport(physicalDevice, surface);

    SwapChainContext context;

    VkSurfaceFormatKHR surfaceFormat = chooseSwapSurfaceFormat(swapChainSupport.formats);
    VkPresentModeKHR presentMode = chooseSwapPresentMode(swapChainSupport.presentModes);
    VkExtent2D extent = chooseSwapExtent(swapChainSupport.capabilities, window);

    uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;

    if (swapChainSupport.capabilities.maxImageCount > 0 && imageCount > swapChainSupport.capabilities.maxImageCount)
    {
        imageCount = swapChainSupport.capabilities.maxImageCount;
    }

    VkSwapchainCreateInfoKHR createInfo = {};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.pNext = nullptr;
    createInfo.flags = 0;
    createInfo.surface = surface;
    createInfo.imageFormat = surfaceFormat.format;
    createInfo.imageColorSpace = surfaceFormat.colorSpace;
    createInfo.imageExtent = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    createInfo.minImageCount = imageCount;

    QueueFamilyIndices indices = findQueueFamilies(physicalDevice, surface);

    uint32_t queueFamilyIndices[] = {indices.graphicsFamily.value(), indices.presentFamily.value()};

    if (indices.graphicsFamily != indices.presentFamily)
    {
        createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = 2;
        createInfo.pQueueFamilyIndices = queueFamilyIndices;
    }
    else
    {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    createInfo.preTransform = swapChainSupport.capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = presentMode;
    createInfo.clipped = VK_TRUE;
    createInfo.oldSwapchain = VK_NULL_HANDLE;

    VkSwapchainKHR swapChain = VK_NULL_HANDLE;

    if (vkCreateSwapchainKHR(device, &createInfo, nullptr, &swapChain) != VK_SUCCESS)
    {
        std::cerr << "failed to create swap chain!\n";
    }

    std::vector<VkImage> swapChainImages;

    vkGetSwapchainImagesKHR(device, swapChain, &imageCount, nullptr);
    swapChainImages.resize(imageCount);
    vkGetSwapchainImagesKHR(device, swapChain, &imageCount, swapChainImages.data());

    context.handle = swapChain;
    context.images = swapChainImages;
    context.surfaceFormat = surfaceFormat;
    context.format = surfaceFormat.format;

    return context;
}

SwapChainContext createImageViews(SwapChainContext context, VulkanContext vulkan_context)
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

bool isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR surface) {
    QueueFamilyIndices indices = findQueueFamilies(device, surface);

    bool swapChainAdequate = false;

    bool supported = checkDeviceExtensionSupport(device, deviceExtensions);
    auto extensions_supported = supported;
    if (extensions_supported) {
        SwapChainSupportDetails swapChainSupport = querySwapChainSupport(device, surface);
        swapChainAdequate = !swapChainSupport.formats.empty() && !swapChainSupport.presentModes.empty();
    }

    return indices.isComplete() && extensions_supported && swapChainAdequate;
}

void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, VkDevice device, VkSurfaceKHR surface, VkSwapchainKHR& swapChain, SwapChainContext& context) {
    std::cout << "=== Destroying Vulkan ===\n";
    std::cout << "Destoying all...\n";
    for (auto imageView : context.imageViews)
    {
        vkDestroyImageView(device, imageView, nullptr);
    }
    if (swapChain != VK_NULL_HANDLE) vkDestroySwapchainKHR(device, swapChain, nullptr);
    if (surface != VK_NULL_HANDLE) vkDestroySurfaceKHR(instance, surface, nullptr);
    if (device != VK_NULL_HANDLE) vkDestroyDevice(device, nullptr);
    if (enableValidationLayers) {
        DestroyDebugUtilsMessengerETX(instance, debugMessenger, nullptr);
    }
    vkDestroyInstance(instance, nullptr);
    std::cout << "All destroyed\n";
}

VulkanContext initVulkan(wl_surface *wlSurface, GLFWwindow *window) {
    VulkanContext context{};

    VkApplicationInfo appInfo = createApplicationInfo();
    context.instance = createInstance(appInfo);

    if (context.instance == nullptr) {
        std::cout << "Failed to create instance info!\n";
        return {nullptr, nullptr};
    }

    setupDebugMessenger(context.instance, context.debugMessenger);

    createWaylandSurfaceKHR(wlSurface, context);

    context = pickPhysicalDevice(context);

    context.score = rateDeviceSuitability(context.physicalDevice);

    createLogicalDevice(context);

    SwapChainContext swapContext = createSwapChain(context.physicalDevice, context.device, context.surface, window);

    context.swapchain = swapContext;

    return context;
}
