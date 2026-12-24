#include "vulkan/vulkan_device.hpp"

#include <iostream>
#include <set>

#include "vulkan/init_vulkan.hpp"

namespace VkDeviceHPP
{
    int rateDeviceSuitability(VkPhysicalDevice device)
    {
        VulkanContext::VulkanContext vulkan{};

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
            return 0;
        }

        return vulkan.score;
    }

    VulkanContext::VulkanContext pickPhysicalDevice(VulkanContext::VulkanContext &vulkan)
    {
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

    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface)
    {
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

        for (const auto &queueFamily: queueFamilies)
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

    std::vector<VkDeviceQueueCreateInfo> createPresentationQueue(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, float *queuePriority)
    {
        VkQueue presentQueue;

        QueueFamilyIndices indices = findQueueFamilies(physicalDevice, surface);

        std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;

        std::vector<uint32_t> uniqueQueueFamilies = {
            indices.graphicsFamily.value()
        };

        if (indices.graphicsFamily.value() != indices.presentFamily.value())
        {
            uniqueQueueFamilies.push_back(indices.presentFamily.value());
        }

        for (uint32_t queueFamily: uniqueQueueFamilies)
        {
            VkDeviceQueueCreateInfo queueCreateInfo{};
            queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfo.queueFamilyIndex = queueFamily;
            queueCreateInfo.queueCount = 1;
            queueCreateInfo.pQueuePriorities = queuePriority;
            queueCreateInfos.push_back(queueCreateInfo);
        }

        return queueCreateInfos;
    }

    void createLogicalDevice(VulkanContext::VulkanContext &vulkan)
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
            static_cast<uint32_t>(kDeviceExtensions.size());

        createInfo.ppEnabledExtensionNames =
            kDeviceExtensions.data();

        createInfo.enabledLayerCount = 0;
        createInfo.ppEnabledLayerNames = nullptr;

        if (vkCreateDevice(vulkan.physicalDevice, &createInfo, nullptr, &vulkan.device) != VK_SUCCESS)
        {
            std::cerr << "failed to create logical device!\n";
            return;
        }
    }

    bool checkDeviceExtensionSupport(VkPhysicalDevice device, std::vector<const char *> &deviceExtensions)
    {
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

    bool isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR surface)
    {
        QueueFamilyIndices indices = findQueueFamilies(device, surface);

        bool swapChainAdequate = false;

        bool supported = checkDeviceExtensionSupport(device, kDeviceExtensions);
        auto extensions_supported = supported;
        if (extensions_supported) {
            VkSwapChainHPP::SwapChainSupportDetails swapChainSupport = VkSwapChainHPP::querySwapChainSupport(device, surface);
            swapChainAdequate = !swapChainSupport.formats.empty() && !swapChainSupport.presentModes.empty();
        }

        return indices.isComplete() && extensions_supported && swapChainAdequate;
    }
}