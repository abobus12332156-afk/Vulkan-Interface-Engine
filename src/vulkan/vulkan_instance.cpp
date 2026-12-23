#include <iostream>
#include <vector>
#include <GLFW/glfw3.h>
#include <vulkan/vulkan_core.h>
#include "vulkan/vulkan_validation_layers.hpp"

namespace VulkanInstance
{
    VkApplicationInfo createApplicationInfo() {
        if (VkValidLayers::enableValidationLayers && !VkValidLayers::checkValidationLayerSupport()) {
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

    std::vector<const char *> getRequiredExtensions() {
        uint32_t glfwExtensionCount = 0;
        const char **glfwExtensions;
        glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

        std::vector<const char *> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

        if (VkValidLayers::enableValidationLayers) {
            extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }

        return extensions;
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

        if (VkValidLayers::enableValidationLayers) {
            createInfo.enabledLayerCount = static_cast<uint32_t>(VkValidLayers::validationLayers.size());
            createInfo.ppEnabledLayerNames = VkValidLayers::validationLayers.data();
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
}
