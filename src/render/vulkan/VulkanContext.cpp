#include "VulkanContext.h"

#include <cstring>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace ge {
    namespace {
#ifndef NDEBUG
        constexpr bool kEnableValidationLayers = true;
#else
        constexpr bool kEnableValidationLayers = false;
#endif

        const std::vector<const char *> kValidationLayers = {"VK_LAYER_KHRONOS_validation"};
    } // namespace

    bool VulkanContext::initialize(GLFWwindow *window) {
        if (initialized_) {
            return true;
        }
        if (window == nullptr) {
            return false;
        }

        if (kEnableValidationLayers && !checkValidationLayerSupport()) {
            std::cerr << "Validation layers requested but unavailable." << std::endl;
            return false;
        }

        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "GameEngine";
        appInfo.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
        appInfo.pEngineName = "GameEngine";
        appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
        appInfo.apiVersion = VK_API_VERSION_1_2;

        const std::vector<const char *> extensions = getRequiredExtensions();

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;
        createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
        createInfo.ppEnabledExtensionNames = extensions.data();

        if (kEnableValidationLayers) {
            createInfo.enabledLayerCount = static_cast<uint32_t>(kValidationLayers.size());
            createInfo.ppEnabledLayerNames = kValidationLayers.data();
        }

        if (vkCreateInstance(&createInfo, nullptr, &instance_) != VK_SUCCESS) {
            std::cerr << "vkCreateInstance failed." << std::endl;
            return false;
        }

        if (!createSurface(window)) {
            vkDestroyInstance(instance_, nullptr);
            instance_ = VK_NULL_HANDLE;
            return false;
        }
        initialized_ = true;
        return true;
    }

    void VulkanContext::shutdown() {
        if (surface_ != VK_NULL_HANDLE) {
            vkDestroySurfaceKHR(instance_, surface_, nullptr);
            surface_ = VK_NULL_HANDLE;
        }
        if (instance_ != VK_NULL_HANDLE) {
            vkDestroyInstance(instance_, nullptr);
            instance_ = VK_NULL_HANDLE;
        }
        initialized_ = false;
    }

    bool VulkanContext::checkValidationLayerSupport() const {
        uint32_t layerCount = 0;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);
        std::vector<VkLayerProperties> availableLayers(layerCount);
        vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

        for (const char *layerName: kValidationLayers) {
            bool found = false;
            for (const auto &layerProperties: availableLayers) {
                if (std::strcmp(layerName, layerProperties.layerName) == 0) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }
        return true;
    }

    std::vector<const char *> VulkanContext::getRequiredExtensions() const {
        uint32_t glfwExtensionCount = 0;
        const char **glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
        std::vector<const char *> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);
        return extensions;
    }

    bool VulkanContext::createSurface(GLFWwindow *window) {
        if (window == nullptr || instance_ == VK_NULL_HANDLE) {
            return false;
        }

        VkResult result = glfwCreateWindowSurface(instance_, window, nullptr, &surface_);
        if (result != VK_SUCCESS) {
            std::cerr << "glfwCreateWindowSurface failed." << std::endl;
            return false;
        }
        return true;
    }
} // namespace ge
