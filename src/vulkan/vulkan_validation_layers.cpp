#include "vulkan/vulkan_validation_layers.hpp"

#include <cstring>
#include <iostream>

#include "vulkan/init_vulkan.hpp"

namespace VkValidLayers
{
    bool checkValidationLayerSupport()
    {
        uint32_t layerCount;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

        std::vector<VkLayerProperties> availableLayers(layerCount);
        vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

        for (const char *layerName: validationLayers)
        {
            bool layerFound = false;

            for (const auto &layerProperties: availableLayers)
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
}