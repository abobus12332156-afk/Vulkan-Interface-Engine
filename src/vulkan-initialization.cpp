#include "vulkan-initialization.hpp"
#include "window.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <ios>
#include <map>
#include <optional>
#include <vector>
#define VK_USE_PLATFORM_WAYLAND_KHR
#include <vulkan/vulkan.h>
#include <vulkan/vk_platform.h>
#include <vulkan/vulkan_core.h>
#define GLFW_EXPOSE_NATIVE_WAYLAND
#include "GLFW/glfw3.h"
#include <GLFW/glfw3native.h>
#include <iostream>
#include <vulkan/vulkan_wayland.h>

const std::vector<const char*> validationLayers = {
    "VK_LAYER_KHRONOS_validation"
};

#ifdef NDEBUG
    const bool enableValidationLayers = false;
#else
    const bool enableValidationLayers = true;
#endif

bool checkValidationLayerSupport()
{
    uint32_t layerCount;
    vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

    std::vector<VkLayerProperties> availableLayers(layerCount);
    vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

    for (const char* layerName : validationLayers)
    {
        bool layerFound = false;

        for (const auto& layerProperties : availableLayers)
        {
            if (strcmp(layerName, layerProperties.layerName) == 0)
            {
                layerFound = true;
                std::cout << "validation layers available\n";
                break;
            }
        }

        if (!layerFound)
        {
            return false;
        }
    }
    return true;
}

std::vector<const char*> getRequiredExtensions()
{
    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions;
    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

    if (enableValidationLayers)
    {
        extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    }

    return extensions;
}

static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData
)
{
    std::cerr << "validation layer: " << pCallbackData->pMessage << '\n';

    return VK_FALSE;
}

VkResult createDebugUtilsMessengerEXT(VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDebugUtilsMessengerEXT* pDebugMessenger)
{
    auto func = (PFN_vkCreateDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance, "vkCreateDebugUtilsMessengerEXT");
    if (func != nullptr)
    {
        return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
    }
    else
    {
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
}

void setupDebugMessenger(VkInstance instance, VkDebugUtilsMessengerEXT& debugMessenger)
{
    if (!enableValidationLayers)
    {
        return;
    }

    VkDebugUtilsMessengerCreateInfoEXT createInfo{};
    createInfo.sType =
        VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    createInfo.messageSeverity =
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    createInfo.messageType =
        VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    createInfo.pfnUserCallback =
        debugCallback;
    createInfo.pUserData =
        nullptr;

    if (createDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger) != VK_SUCCESS)
    {
        std::cerr << "failed to set up debug messenger!\n";
        return;
    }
}

void DestroyDebugUtilsMessengerETX(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, const VkAllocationCallbacks* pAllocator)
{
    auto func = (PFN_vkDestroyDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance, "vkDestroyDebugUtilsMessengerEXT");
    if (func != nullptr)
    {
        func(instance, debugMessenger, pAllocator);
    }
}

VkApplicationInfo createApplicationInfo()
{
    if (enableValidationLayers && !checkValidationLayerSupport())
    {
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

VkInstance createInstance(VkApplicationInfo& appInfo)
{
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

    for (const auto& extension : extensions)
    {
        std::cout << '\t' << extension.extensionName << '\n';
    }

    if (enableValidationLayers)
    {
        createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
        createInfo.ppEnabledLayerNames = validationLayers.data();
    }
    else
    {
        createInfo.enabledLayerCount = 0;
    }

    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions;

    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    if (glfwExtensions == nullptr)
    {
        std::cerr << "Cannot get instance extensions!\n";
        return nullptr;
    }

    VkInstance instance;

    VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);

    if (result != VK_SUCCESS)
    {
        std::cout << "Failed to create instance!\n";
        return nullptr;
    }

    return instance;
}

int rateDeviceSuitability(VkPhysicalDevice device)
{
    VulkanContext vulkan{};

    vkGetPhysicalDeviceProperties(device, &vulkan.deviceProperties);
    vkGetPhysicalDeviceFeatures(device, &vulkan.deviceFeatures);

    vulkan.score = 0;

    if (vulkan.deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
    {
        vulkan.score += 1000;
    }

    vulkan.score += vulkan.deviceProperties.limits.maxImageDimension2D;

    if (!vulkan.deviceFeatures.geometryShader)
    {
        return vulkan.score;
    }

    return vulkan.score;
}

VulkanContext pickPhysicalDevice(VulkanContext& vulkan)
{
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(vulkan.instance, &deviceCount, nullptr);

    if (deviceCount == 0)
    {
        std::cerr << "failed to find GPUs with Vulkan support!\n";
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    VkResult result = vkEnumeratePhysicalDevices(vulkan.instance, &deviceCount, devices.data());

    std::cout << result << '\n';

    std::multimap<int, VkPhysicalDevice> candidates;

    for (const auto& device : devices)
    {
        vulkan.score = rateDeviceSuitability(device);
        candidates.insert(std::make_pair(vulkan.score, device));
    }

    for (const auto& device : devices)
    {
        if (isDeviceSuitable(device, vulkan.surface))
        {
            vulkan.physicalDevice = device;
            break;
        }
    }

    if (vulkan.physicalDevice == VK_NULL_HANDLE)
    {
        std::cerr << "failed to find a suitable device!\n";
        return vulkan;
    }

    for (const auto& device : devices)
    {
        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(device, &properties);

        std::cout << properties.deviceName << '\n';
    }

    if (candidates.rbegin()->first > 0)
    {
        vulkan.physicalDevice = candidates.rbegin()->second;
    }
    else
    {
        std::cerr << "failed to find a suitable GPU!\n";
        return vulkan;
    }

    return vulkan;
}

QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    QueueFamilyIndices indices;

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());
    
    std::cout << "Queue Families: " << queueFamilyCount << '\n';

    for (size_t i = 0; i < queueFamilies.size(); i++)
    {
        const auto& queue = queueFamilies[i];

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

    for (const auto& queueFamily : queueFamilies)
    {
        VkBool32 presentSupport = false;

        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            indices.graphicsFamily = i;
        }

        if (indices.isComplete())
        {
            break;
        }

        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
        if (presentSupport)
        {
            indices.presentFamily = i;
        }

        i++;
    }

    return indices;
}

std::vector<VkDeviceQueueCreateInfo> createPresentationQueue(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface)
{
    VkQueue presentQueue;

    QueueFamilyIndices indices = findQueueFamilies(physicalDevice, surface);

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
    std::vector<uint32_t> uniqueQueueFamilies = {indices.graphicsFamily.value(), indices.presentFamily.value()};

    float queuePriority = 1.0f;
    for (uint32_t queueFamily : uniqueQueueFamilies)
    {
        VkDeviceQueueCreateInfo queueCreateInfo{};
        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = queueFamily;
        queueCreateInfo.queueCount = 1;
        queueCreateInfo.pQueuePriorities = &queuePriority;
        queueCreateInfos.push_back(queueCreateInfo);
    }

    return queueCreateInfos;
}

void createLogicalDevice(VulkanContext& vulkan)
{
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

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos = createPresentationQueue(vulkan.physicalDevice, vulkan.surface);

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

    createInfo.enabledExtensionCount = 0;

    createInfo.enabledExtensionCount = 0;
    createInfo.ppEnabledExtensionNames = nullptr;

    createInfo.enabledLayerCount = 0;
    createInfo.ppEnabledLayerNames = nullptr;

    if (vkCreateDevice(vulkan.physicalDevice, &createInfo, nullptr, &vulkan.device) != VK_SUCCESS)
    {
        std::cerr << "failed to create logical device!\n";
        return;
    }
}

VkSurfaceKHR createWaylandSurfaceKHR(wl_surface* wlSurface, VulkanContext& vulkan)
{
    VkWaylandSurfaceCreateInfoKHR createInfo{};
    createInfo.sType =
        VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR;
    createInfo.surface =
        wlSurface;
    createInfo.display =
        glfwGetWaylandDisplay();

    if (vkCreateWaylandSurfaceKHR(vulkan.instance, &createInfo, nullptr, &vulkan.surface) != VK_SUCCESS)
    {
        std::cerr << "failed to create window surface!\n";
    }
    
    return vulkan.surface;
}

bool isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR surface)
{
    QueueFamilyIndices indices = findQueueFamilies(device, surface);

    return indices.isComplete();
}

void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger, VkDevice device, VkSurfaceKHR surface)
{
    std::cout << "=== Destroying Vulkan ===\n";
    std::cout << "Destoying all...\n";
    vkDestroySurfaceKHR(instance, surface, nullptr);
    vkDestroyDevice(device, nullptr);
    if (enableValidationLayers)
    {
        DestroyDebugUtilsMessengerETX(instance, debugMessenger, nullptr);
    }
    vkDestroyInstance(instance, nullptr);
    std::cout << "All destroyed\n";
}

VulkanContext initVulkan(wl_surface* wlSurface)
{
    VulkanContext context{};

    VkApplicationInfo appInfo = createApplicationInfo();
    context.instance = createInstance(appInfo);

    if (context.instance == nullptr)
    {
        std::cout << "Failed to create instance info!\n";
        return {nullptr, nullptr};
    }

    setupDebugMessenger(context.instance, context.debugMessenger);

    createWaylandSurfaceKHR(wlSurface, context);

    context = pickPhysicalDevice(context);

    context.score = rateDeviceSuitability(context.physicalDevice);

    createLogicalDevice(context);
    
    return context;
}
