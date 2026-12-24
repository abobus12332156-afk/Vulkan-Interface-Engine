cmake_minimum_required(VERSION 3.20)
project(VulkanInterfaceEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra")

set(GLFW_USE_WAYLAND ON)

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES}
        src/vulkan/vulkan_instance.cpp
        src/vulkan/vulkan_debug_messenger.cpp
        src/vulkan/vulkan_device.cpp
        src/vulkan/vulkan_validation_layers.cpp
        src/vulkan/vulkan_surface.cpp
        src/vulkan/vulkan_swapchain.cpp
        src/vulkan/vulkan_image_views.cpp
        src/vulkan/destroy_vulkan.cpp
        include/vulkan/vulkan_instance.hpp
        include/vulkan/vulkan_debug_messenger.hpp
        include/vulkan/vulkan_device.hpp
        include/vulkan/vulkan_validation_layers.hpp
        include/vulkan/vulkan_surface.hpp
        include/vulkan/vulkan_swapchain.hpp
        include/vulkan/vulkan_swapchain.hpp
        include/vulkan/destroy_vulkan.hpp
        include/vulkan/vulkan_image_views.hpp
        include/vulkan/vulkan_context.hpp
        src/vulkan/vulkan_graphic_pipeline.cpp
        include/vulkan/vulkan_graphic_pipeline.hpp
        src/vulkan/vulkan_render_pass.cpp
        include/vulkan/vulkan_render_pass.hpp
        src/vulkan/vulkan_framebuffers.cpp
        include/vulkan/vulkan_framebuffers.hpp
        src/vulkan/vulkan_command_pool.cpp
        include/vulkan/vulkan_command_pool.hpp
        src/vulkan/vulkan_command_buffer.cpp
        include/vulkan/vulkan_command_buffer.hpp
        src/vulkan/vulkan_synchronization.cpp
        include/vulkan/vulkan_synchronization.hpp
        src/vulkan/vulkan_presentation.cpp
        include/vulkan/vulkan_presentation.hpp
)

target_include_directories(${PROJECT_NAME} PRIVATE include)

target_compile_definitions(${PROJECT_NAME} PRIVATE GLFW_EXPOSE_NATIVE_WAYLAND)

find_program(SLANGC slangc REQUIRED)

add_custom_command(
        OUTPUT ${CMAKE_BINARY_DIR}/shaders/triangle.spv
        COMMAND ${SLANGC} ${CMAKE_SOURCE_DIR}/shaders/triangle.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -o ${CMAKE_BINARY_DIR}/shaders/triangle.spv
        DEPENDS ${CMAKE_SOURCE_DIR}/shaders/triangle.slang
        COMMENT "Compiling Slang shader to SPIR-V..."
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Vulkan::Vulkan
    glfw
    glm::glm
)
