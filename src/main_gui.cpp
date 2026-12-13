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
    Position food{spawn_food(board, snake)};
    constexpr Color PURPLE_LIGHT{224, 208, 245, 255};
    constexpr Color PURPLE_MID{138, 92, 196, 255};
    constexpr Color PURPLE_DARK{48, 25, 82, 255};

    float timer{0.0f};
    bool turned{false};
    bool game_over{false};

    while (!WindowShouldClose())
    {
        if (!game_over)
        {
            if (!turned)
            {
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_W))
                {
                    change_direction(snake, Direction::Up);
                    turned = true;
                }
                else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                {
                    change_direction(snake, Direction::Down);
                    turned = true;
                }
                else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_A))
                {
                    change_direction(snake, Direction::Left);
                    turned = true;
                }
                else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
                {
                    change_direction(snake, Direction::Right);
                    turned = true;
                }
            }

            timer += GetFrameTime();
            if (timer >= 0.12f)
            {
                timer = 0.0f;
                turned = false;

                Position next_head{next_head_position(snake)};
                if (is_wall(board, next_head))
                {
                    game_over = true;
                }
                else
                {
                    bool eaten{next_head == food};
                    move_snake(snake, eaten);

                    if (hit_itself(snake))
                    {
                        game_over = true;
                    }
                    else if (eaten)
                    {
                        snake.score += 1;
                        food = spawn_food(board, snake);
                    }
                }
            }
        }
        else if (IsKeyPressed(KEY_R))
        {
            snake = create_snake({7, 7}, 3);
            food = spawn_food(board, snake);
            timer = 0.0f;
            turned = false;
            game_over = false;
        }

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
        DrawRectangle(food.x * cell + 2, food.y * cell + 2, cell - 4, cell - 4, PURPLE_MID);
        for (Position const &pos : snake.body)
        {
            DrawRectangle(pos.x * cell + 2, pos.y * cell + 2, cell - 4, cell - 4, PURPLE_DARK);
        }

        DrawText(TextFormat("Score : %d", snake.score), 480, 40, 28, PURPLE_DARK);
        if (game_over)
        {
            DrawText("GAME OVER", 480, 120, 36, PURPLE_DARK);
            DrawText("R pour rejouer", 480, 175, 22, PURPLE_MID);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
