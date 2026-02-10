#ifndef GAMEENGINE_RENDERER_H
#define GAMEENGINE_RENDERER_H

#include "platform/Window.h"
#include "render/vulkan/VulkanContext.h"

namespace ge {

class Renderer {
public:
  bool initialize(const Window &window);
  void drawFrame() const;
  void shutdown();

private:
  VulkanContext vulkan_;
};

} // namespace ge

#endif // GAMEENGINE_RENDERER_H
