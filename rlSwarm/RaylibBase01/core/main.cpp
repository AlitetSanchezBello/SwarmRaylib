#include "../raylib/raylib.h"
#include "../game/Trilmgr.h"

int main(void)
{
  const int screenWidth = 800;
  const int screenHeight = 600;

  InitWindow(screenWidth, screenHeight, "rlSwarm");
  SetTargetFPS(60);

  Trilmgr trilmgr(10, { 800.f, 600.f });

  // Game loop
  while (!WindowShouldClose())
  {
    // Update --------------------------------------------------------------------------
    float dtime = GetFrameTime();

    trilmgr.update(dtime);

    // Draw ----------------------------------------------------------------------------
    BeginDrawing();

    ClearBackground(RAYWHITE);

    trilmgr.render();

    EndDrawing();
    
  }

  // End -------------------------------------------------------------------------------
  CloseWindow();
  
  return 0;
}