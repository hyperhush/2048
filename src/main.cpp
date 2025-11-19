#include "raylib.h"
#include <vector>
#include <string>
#include <map>
#include <utility>

int screenWidth = 1000;
int screenHeight = 1000;
const int grindsize = 200;
const int offset = 20;

std::vector<std::vector<int>> playfield(4, std::vector<int>(4, 0));
std::map<int, Color> score_block_color = {
  {0, {238,228,218,225}},
  {2, {246,216,160,225}},
  {4, {227,176,77,225}},
  {8, {244,180,0,225}},
  {16, {140,76,42,225}},
  {32, {195,181,157,225}},
  {64, {122,134,141,225}},
  {128, {40,167,69,225}},
  {256, {213,0,0,225}},
  {512, {95,75,140,225}},
  {1024, {168,77,158,225}},
  {2048, {0,0,0,225}}
};

void DrawGrid(int posionX, int posionY, int score);
void GenerateNewBlock();
void InitGame();

int main() {
  
  InitWindow(screenWidth, screenHeight, "A 2048 game");
  SetTargetFPS(60);

  InitGame();

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground({255,244,225,255});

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

void InitGame(){
  GenerateNewBlock();
  GenerateNewBlock();
}

void DrawGrid(int posionX, int posionY, int score) {
  std::string point = std::to_string(score);
  char const* pointChar = point.c_str();
  int charwidth = MeasureText(pointChar, 60);
  DrawRectangle(posionX, posionY, grindsize, grindsize, score_block_color[score]);
  
  if (score != 0)
  {
    DrawText(pointChar, posionX + grindsize / 2 - charwidth / 2, posionY + grindsize / 2 - 30, 60, WHITE);
  }
  
}

void GenerateNewBlock(){
  std::vector<std::pair<int,int>> empty_block;

  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      if (playfield[i][j] == 0)
      {
        empty_block.push_back({i, j});
      }
      
    }
    
  }

  int randomIndex = GetRandomValue(0, empty_block.size() - 1);
  int row = empty_block[randomIndex].first;
  int col = empty_block[randomIndex].second;
  playfield[row][col] = 2;
  
}