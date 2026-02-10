#include "Engine.h"

#include <iostream>

namespace ge {

Engine::Engine(std::string title, int width, int height)
    : title_(std::move(title)), width_(width), height_(height) {}

int Engine::run() {
  if (!initialize()) {
    return 1;
  }

  loop();
  shutdown();
  return 0;
}

bool Engine::initialize() {
  if (!window_.create(width_, height_, title_)) {
    std::cerr << "Failed to initialize window." << std::endl;
    return false;
  }

  if (!renderer_.initialize(window_)) {
    std::cerr << "Failed to initialize renderer." << std::endl;
    return false;
  }

  return true;
}

void Engine::loop() {
  while (!window_.shouldClose()) {
    window_.pollEvents();
    renderer_.drawFrame();
  }
}

void Engine::shutdown() {
  renderer_.shutdown();
  window_.shutdown();
}

} // namespace ge
