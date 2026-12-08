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
    Board board{create_board(15, 15)};
    constexpr Color PURPLE_LIGHT{224, 208, 245, 255};
    constexpr Color PURPLE_MID{138, 92, 196, 255};
    constexpr Color PURPLE_DARK{48, 25, 82, 255};

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(PURPLE_LIGHT);

        for (int y = 0; y < board.height; ++y)
        {
            for (int x = 0; x < board.width; ++x)
            {
                if (is_wall(board, {x, y}))
                {
                    DrawRectangle(x * cell, y * cell, cell, cell, PURPLE_DARK);
                }
            }
        }
        for (Position const &pos : snake.body)
        {
            DrawRectangle(pos.x * cell, pos.y * cell, cell, cell, PURPLE_MID);
        }
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
