#include "raylib.h"
#include <vector>
#include <string>
#include <map>
#include <utility>

int screenWidth = 1000;
int screenHeight = 1000;
const int grindsize = 200;
const int offset = 20;
enum gamestate {PLAYING, WIN, LOSE};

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
gamestate state = PLAYING;

void DrawGrid(int posionX, int posionY, int score);
void GenerateNewBlock();
void InitGame();
void CheckGameState();
bool MoveBlockUP();
bool MoveBlockDOWN();
bool MoveBlockLEFT();
bool MoveBlockRIGHT();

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

    if (IsKeyPressed(KEY_UP))
    {
      if (MoveBlockUP())
      {
        GenerateNewBlock();
      }
    }
    else if (IsKeyPressed(KEY_DOWN))
    {
      if (MoveBlockDOWN())
      {
        GenerateNewBlock();
      }
    }
    else if (IsKeyPressed(KEY_LEFT))
    {
      if (MoveBlockLEFT())
      {
        GenerateNewBlock();
      }
    }
    else if (IsKeyPressed(KEY_RIGHT))
    {
      if (MoveBlockRIGHT())
      {
        GenerateNewBlock();
      }
    }

    CheckGameState();
    
    if (state == WIN)
    {
      DrawText("You Win!", screenWidth / 2 - 100, screenHeight / 2 - 50, 500, WHITE);
      WaitTime(2);
      InitGame();
    }
    else if (state == LOSE)
    {
      DrawText("You Lose!", screenWidth / 2 - 100, screenHeight / 2 - 50, 500, BLACK);
      WaitTime(2);
      InitGame();
    }
    
    
    EndDrawing();
  }

  CloseWindow();

  return 0;
}

void InitGame(){

  state = PLAYING;

  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      playfield[i][j] = 0;
    }
    
  }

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

void CheckGameState(){
  bool isFull = true;
  bool isWin = false;
  
  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      if (playfield[i][j] == 2048)
      {
        isWin = true;
        break;
      }
      
    }
    
  }
  
  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      if (playfield[i][j] == 0)
      {
        isFull = false;
        break;
      }
      
    }
    
  }

  if (isFull == true)
  {
    state = LOSE;
  }
  if (isWin == true)
  {
    state = WIN;
  }
  
}

bool MoveBlockUP(){
  bool moved = false;

  for (int colume = 0; colume < 4; colume++)
  {
    for (int row = 1; row < 4; row++)
    {
      if (playfield[row][colume] != 0)
      {
        int targetRow = row;
        while (targetRow > 0 && playfield[targetRow - 1][colume] == 0)
        {
          targetRow--;
        }
        if (targetRow != row)
        {
          playfield[targetRow][colume] = playfield[row][colume];
          playfield[row][colume] = 0;
          moved = true;
        }
        if (targetRow > 0 && playfield[targetRow - 1][colume] == playfield[targetRow][colume]) {
          playfield[targetRow - 1][colume] *= 2;
          playfield[targetRow][colume] = 0;
          moved = true;
        }
      }
    }
    
  }
  
  return moved;
}

bool MoveBlockDOWN(){
  bool moved = false;

  for (int colume = 0; colume < 4; colume++)
  {
    for (int row = 2; row >= 0; row--)
    {
      if (playfield[row][colume] != 0)
      {
        int targetRow = row;
        while (targetRow < 3 && playfield[targetRow + 1][colume] == 0)
        {
          targetRow++;
        }
        if (targetRow != row)
        {
          playfield[targetRow][colume] = playfield[row][colume];
          playfield[row][colume] = 0;
          moved = true;
        }
        if (targetRow < 3 && playfield[targetRow + 1][colume] == playfield[targetRow][colume]) {
          playfield[targetRow + 1][colume] *= 2;
          playfield[targetRow][colume] = 0;
          moved = true;
        }
      }
    }
    
  }
  
  return moved;
}

bool MoveBlockLEFT(){
  bool moved = false;

  for (int row = 0; row < 4; row++)
  {
    for (int colume = 1; colume < 4; colume++)
    {
      if (playfield[row][colume] != 0)
      {
        int targetColume = colume;
        while (targetColume > 0 && playfield[row][targetColume - 1] == 0)
        {
          targetColume--;
        }
        if (targetColume != colume)
        {
          playfield[row][targetColume] = playfield[row][colume];
          playfield[row][colume] = 0;
          moved = true;
        }
        if (targetColume > 0 && playfield[row][targetColume - 1] == playfield[row][targetColume]) {
          playfield[row][targetColume - 1] *= 2;
          playfield[row][targetColume] = 0;
          moved = true;
        }
      }
    }
    
  }
  
  return moved;
}

bool MoveBlockRIGHT(){
  bool moved = false;

  for (int row = 0; row < 4; row++)
  {
    for (int colume = 2; colume >= 0; colume--)
    {
      if (playfield[row][colume] != 0)
      {
        int targetColume = colume;
        while (targetColume < 3 && playfield[row][targetColume + 1] == 0)
        {
          targetColume++;
        }
        if (targetColume != colume)
        {
          playfield[row][targetColume] = playfield[row][colume];
          playfield[row][colume] = 0;
          moved = true;
        }
        if (targetColume < 3 && playfield[row][targetColume + 1] == playfield[row][targetColume]) {
          playfield[row][targetColume + 1] *= 2;
          playfield[row][targetColume] = 0;
          moved = true;
        }
      }
    }
    
  }
  
  return moved;
}