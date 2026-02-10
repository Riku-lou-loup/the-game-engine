#include "Renderer.h"

namespace ge {

bool Renderer::initialize(const Window &window) {
  return vulkan_.initialize(window.nativeHandle());
}

void Renderer::drawFrame() const {
  // Stub frame; swapchain/pipeline work will be added incrementally.
}

void Renderer::shutdown() {
  vulkan_.shutdown();
}

} // namespace ge
