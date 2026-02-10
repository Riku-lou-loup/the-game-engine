#ifndef GAMEENGINE_ENGINE_H
#define GAMEENGINE_ENGINE_H

#include <string>

#include "platform/Window.h"
#include "render/Renderer.h"

namespace ge {

class Engine {
public:
  Engine(std::string title, int width, int height);
  int run();

private:
  bool initialize();
  void loop();
  void shutdown();

  std::string title_;
  int width_;
  int height_;
  Window window_;
  Renderer renderer_;
};

} // namespace ge

#endif // GAMEENGINE_ENGINE_H
