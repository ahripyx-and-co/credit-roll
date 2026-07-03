#include "raylib.h"

int main(void){

    const int screenWidth = 800;
    const int screenHeight = 600;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Credit Roll");
    SetTargetFPS(60);
    Color greenScreen = { 0,177,64,255 };

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(greenScreen);
        DrawText("Hello, World!", 100, 100, 20, BLACK);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}