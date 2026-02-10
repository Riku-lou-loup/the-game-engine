#ifndef GAMEENGINE_VULKANCONTEXT_H
#define GAMEENGINE_VULKANCONTEXT_H

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <vector>

namespace ge {

class VulkanContext {
public:
  bool initialize(GLFWwindow *window);
  void shutdown();

private:
    bool checkValidationLayerSupport() const;
    bool createSurface(GLFWwindow *window);
    [[nodiscard]] std::vector<const char *> getRequiredExtensions() const;
    VkInstance instance_ = VK_NULL_HANDLE;
    VkSurfaceKHR surface_ = VK_NULL_HANDLE;
    bool initialized_ = false;
};

} // namespace ge

#endif // GAMEENGINE_VULKANCONTEXT_H
