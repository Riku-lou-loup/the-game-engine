#include "engine/Engine.h"

int main() {
  ge::Engine engine("Game Runtime", 1920, 1080);
  return engine.run();
}
