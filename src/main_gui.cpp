#include "raylib.h"
#include "Board.hpp"
#include "Snake.hpp"
#include "Food.hpp"

int main(void)
{
    InitWindow(800, 450, "Snake");
    SetTargetFPS(60);
    int cell{30};
    Snake snake{create_snake({7, 7}, 3)};

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (Position const &pos : snake.body)
        {
            DrawRectangle(pos.x * cell, pos.y * cell, cell, cell, GREEN);
        }
        DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
