#ifndef GAMEENGINE_WINDOW_H
#define GAMEENGINE_WINDOW_H

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <string>

namespace ge {

class Window {
public:
  bool create(int width, int height, const std::string &title);
  void pollEvents() const;
  bool shouldClose() const;
  void shutdown();
  GLFWwindow *nativeHandle() const;

private:
  GLFWwindow *handle_ = nullptr;
  bool initialized_ = false;
};

} // namespace ge

#endif // GAMEENGINE_WINDOW_H
