#include "../../include/window/window.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <csignal>
#include <vulkan/vulkan_wayland.h>
#include <GLFW/glfw3native.h>
#include <oneapi/tbb/detail/_task.h>
#include "vulkan/vulkan_context.hpp"
#include "vulkan/vulkan_command_buffer.hpp"
#include "vulkan/vulkan_device.hpp"

namespace Window
{
    volatile std::sig_atomic_t running = 1;

    void signalHandler(int signal)
    {
        running = 0;
    }

    void glfwDestroy(GLFWwindow* window)
    {
        std::cout << "=== Destroying GLFW ===\n";
        std::cout << "Destroying all...\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        std::cout << "All destroyed\n";
    }

    GLFW_WINDOW initWindow()
    {
        GLFW_WINDOW glfwWindow;

        const uint32_t WIDTH = 800;
        const uint32_t HEIGHT = 600;


        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);

        // for prototipe
        glfwWindowHint(GLFW_RESIZABLE,  GLFW_FALSE);

        glfwWindow.window = glfwCreateWindow(WIDTH, HEIGHT, "VulkanInterfaceEngine", nullptr, nullptr);

        if (glfwWindow.window == nullptr)
        {
            std::cerr << "Failed to create GLFW window!\n";
        }

        return {glfwWindow.WIDTH, glfwWindow.HEIGHT, glfwWindow.window};
    }

    wl_surface* glfwGetWindowWayland(GLFWwindow* window)
    {
        return glfwGetWaylandWindow(window);
    }

    void drawFrame(GLFWwindow* window, VulkanContext::VulkanContext context)
    {
        vkWaitForFences(context.device, 1, &context.inFlightFence, VK_TRUE, UINT64_MAX);
        vkResetFences(context.device, 1, &context.inFlightFence);

        uint32_t imageIndex;
        vkAcquireNextImageKHR(context.device, context.swapchain.handle, UINT64_MAX, context.imageAvailableSemaphore, VK_NULL_HANDLE, &imageIndex);

        vkResetCommandBuffer(context.commandBuffer, 0);

        VkCommandBufferHPP::recordCommandBuffer(context, imageIndex);

        VkCommandBufferHPP::endCommandBuffer(context);

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

        VkSemaphore waitSemaphores[] = {context.imageAvailableSemaphore};
        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &context.commandBuffer;

        VkSemaphore signalSemaphores[] = {context.renderFinishedSemaphore};
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        VkDeviceHPP::QueueFamilyIndices indices = VkDeviceHPP::findQueueFamilies(context.physicalDevice, context.surface);

        VkQueue graphicsFamily;
        VkQueue presentFamily;

        vkGetDeviceQueue(context.device, *indices.graphicsFamily, 0, &graphicsFamily);
        vkGetDeviceQueue(context.device, *indices.presentFamily, 0, &presentFamily);

        if (vkQueueSubmit(graphicsFamily, 1, &submitInfo, context.inFlightFence) != VK_SUCCESS)
        {
            std::cerr <<"failed to submit draw command buffer!\n";
        }

        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = signalSemaphores;

        VkSwapchainKHR swapChains[] = {context.swapchain.handle};
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapChains;
        presentInfo.pImageIndices = &imageIndex;

        vkQueuePresentKHR(presentFamily, &presentInfo);
    }

    void mainLoop(GLFWwindow* window, VulkanContext::VulkanContext context)
    {
        std::signal(SIGINT, signalHandler);
        std::cout << "Starting event loop\n";
        while (!glfwWindowShouldClose(window) && running)
        {
            glfwPollEvents();
            drawFrame(window, context);
        }
    }
}
