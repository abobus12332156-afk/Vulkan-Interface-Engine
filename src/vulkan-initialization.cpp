#include "vulkan-initialization.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <ios>
#include <map>
#include <optional>
#include <vector>
#include <vulkan/vk_platform.h>
#include <vulkan/vulkan_core.h>
#include "GLFW/glfw3.h"
#include <iostream>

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

VkApplicationInfo createInstance()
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

VkInstance instanceCreateInfo(VkApplicationInfo& appInfo)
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

    createInfo.enabledLayerCount = 0;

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
    VkPhysicalDeviceProperties deviceProperties{};
    VkPhysicalDeviceFeatures deviceFeatures{};
    vkGetPhysicalDeviceProperties(device, &deviceProperties);
    vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

    int score = 0;

    if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
    {
        score += 1000;
    }

    score += deviceProperties.limits.maxImageDimension2D;

    if (!deviceFeatures.geometryShader)
    {
        return 0;
    }

    return score;
}

void pickPhysicalDevice(VulkanContext& vulkan)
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

    for (const auto& device : devices)
    {
        if (isDeviceSuitable(device))
        {
            vulkan.physicalDevice = device;
            break;
        }
    }

    if (vulkan.physicalDevice == VK_NULL_HANDLE)
    {
        std::cerr << "failed to find a suitable device!\n";
        return;
    }

    std::multimap<int, VkPhysicalDevice> candidates;

    for (const auto& device : devices)
    {
        int score = rateDeviceSuitability(device);
        candidates.insert(std::make_pair(score, device));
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
        return;
    }
}

QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device)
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
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            indices.graphicsFamily = i;
        }

        if (indices.isComplete())
        {
            break;
        }

        i++;
    }

    return indices;
}

bool isDeviceSuitable(VkPhysicalDevice device)
{
    QueueFamilyIndices indices = findQueueFamilies(device);

    return indices.isComplete();
}

void destroyVk(VkInstance instance, VkDebugUtilsMessengerEXT debugMessenger)
{
    std::cout << "=== Destroying Vulkan ===\n";
    std::cout << "Destoying all...\n";
    if (enableValidationLayers)
    {
        DestroyDebugUtilsMessengerETX(instance, debugMessenger, nullptr);
    }
    vkDestroyInstance(instance, nullptr);
    std::cout << "All destroyed\n";
}

VulkanContext initVulkan()
{
    VulkanContext context{};

    VkApplicationInfo appInfo = createInstance();
    context.instance = instanceCreateInfo(appInfo);

    if (context.instance == nullptr)
    {
        std::cout << "Failed to create instance info!\n";
        return {nullptr, nullptr};
    }

    setupDebugMessenger(context.instance, context.debugMessenger);

    pickPhysicalDevice(context);
    
    return context;
}
