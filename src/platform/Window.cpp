#include "Window.h"

#include <iostream>

namespace ge {

bool Window::create(int width, int height, const std::string &title) {
  if (!initialized_) {
    if (glfwInit() == GLFW_FALSE) {
      return false;
    }
    initialized_ = true;
  }

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
  handle_ = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
  if (handle_ == nullptr) {
    std::cerr << "glfwCreateWindow failed." << std::endl;
    return false;
  }

  return true;
}

void Window::pollEvents() const {
  glfwPollEvents();
}

bool Window::shouldClose() const {
  return handle_ == nullptr || glfwWindowShouldClose(handle_) != 0;
}

void Window::shutdown() {
  if (handle_ != nullptr) {
    glfwDestroyWindow(handle_);
    handle_ = nullptr;
  }
  if (initialized_) {
    glfwTerminate();
    initialized_ = false;
  }
}

GLFWwindow *Window::nativeHandle() const {
  return handle_;
}

} // namespace ge
