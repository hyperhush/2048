#include "raylib.h"
#include <vector>
#include <string>

int screenWidth = 1000;
int screenHeight = 1000;
int grindsize = 200;
int offset = 20;

std::vector<std::vector<int>> playfield(4, std::vector<int>(4, 0));

void DrawGrid(int posionX, int posionY, int score);

int main() {
  
  InitWindow(screenWidth, screenHeight, "A 2048 game");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    for (int i = 0; i < 4; i++)
    {
      for (int j = 0; j < 4; j++)
      {
        DrawGrid(70 + j * (grindsize + offset), 70 + i * (grindsize + offset), playfield[i][j]);
      }
      
    }
    
    EndDrawing();
  }

  CloseWindow();

  return 0;
}

void DrawGrid(int posionX, int posionY, int score) {
  std::string point = std::to_string(score);
  char const* pointChar = point.c_str();
  int charwidth = MeasureText(pointChar, 60);
  DrawRectangle(posionX, posionY, grindsize, grindsize, SKYBLUE);
  DrawText(pointChar, posionX + grindsize / 2 - charwidth / 2, posionY + grindsize / 2 - 30, 60, WHITE);
}