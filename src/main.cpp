#include "raylib.h"
#include <vector>

const int screenWidth = 1920;
const int screenHeight = 1080;

std::vector<std::vector<int>> playfield(4, std::vector<int>(4, 0));

int main() {
  
  InitWindow(screenWidth, screenHeight, "A 2048 game");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    EndDrawing();
  }

  CloseWindow();

  return 0;
}