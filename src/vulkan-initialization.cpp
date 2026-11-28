#include "vulkan-initialization.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan_core.h>
#include "GLFW/glfw3.h"
#include <iostream>

VkApplicationInfo createInstance()
{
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
    VkInstanceCreateInfo createInfo{};
    createInfo.sType =
        VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo =
        &appInfo;

    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions;

    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    if (glfwExtensions == nullptr)
    {
        std::cerr << "Cannot get instance extensions!\n";
        return nullptr;
    }

    createInfo.enabledExtensionCount = glfwExtensionCount;
    createInfo.ppEnabledExtensionNames = glfwExtensions;

    createInfo.enabledLayerCount = 0;

    VkInstance instance;

    VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);

    if (result != VK_SUCCESS)
    {
        std::cout << "Failed to create instance!\n";
        return nullptr;
    }

    uint32_t extensionCount = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);

    std::vector<VkExtensionProperties> extensions(extensionCount);

    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data());

    std::cout << "Available extensions:\n";

    for (const auto& extension : extensions)
    {
        std::cout << '\t' << extension.extensionName << '\n';
    }

    return instance;
}

void destroyVk(VkInstance instance)
{
    std::cout << "=== Destroying Vulkan ===\n";
    std::cout << "Destoying all...\n";
    vkDestroyInstance(instance, nullptr);
    std::cout << "All destroyed\n";
}

VkInstance initVulkan()
{
    VkApplicationInfo appInfo = createInstance();
    VkInstance instance = instanceCreateInfo(appInfo);

    if (instance == nullptr)
    {
        std::cout << "Failed to create instance info!\n";
        return nullptr;
    }
    
    return instance;
}
