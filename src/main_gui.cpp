#include <vector>
#include "raylib.h"
#include "Board.hpp"
#include "Snake.hpp"
#include "Food.hpp"
#include "Leaderboard.hpp"

void start_game(Board &board, Snake &snake, Position &food, int width, int height, float &timer, bool &turned, int &screen)
{
    board = create_board(width, height);
    snake = create_snake({board.width / 2, board.height / 2}, 3);
    food = spawn_food(board, snake);
    timer = 0.0f;
    turned = false;
    screen = 1;
}

int main()
{
    constexpr Color PURPLE_LIGHT{224, 208, 245, 255};
    constexpr Color PURPLE_MID{138, 92, 196, 255};
    constexpr Color PURPLE_DARK{48, 25, 82, 255};

    InitWindow(980, 560, "Snake");
    SetTargetFPS(60);

    int screen{0};
    int cell{24};
    Board board{};
    Snake snake{};
    Position food{};
    std::vector<ScoreEntry> scores{load_scores()};

    bool entering_initials{false};
    char initials[4]{"AAA"};
    int letter_id{0};

    float timer{0.0f};
    bool turned{false};

    while (!WindowShouldClose())
    {
        if (screen == 0)
        {
            int ch{GetCharPressed()};
            if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1) || ch == '1')
            {
                cell = 32;
                start_game(board, snake, food, 15, 15, timer, turned, screen);
            }
            else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2) || ch == '2')
            {
                cell = 25;
                start_game(board, snake, food, 20, 20, timer, turned, screen);
            }
            else if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3) || ch == '3')
            {
                cell = 22;
                start_game(board, snake, food, 30, 20, timer, turned, screen);
            }
        }
        else if (screen == 1)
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
                    screen = 2;
                }
                else
                {
                    bool eaten{next_head == food};
                    move_snake(snake, eaten);

                    if (hit_itself(snake))
                    {
                        screen = 2;
                    }
                    else if (eaten)
                    {
                        snake.score += 1;
                        food = spawn_food(board, snake);
                    }
                }

                if (screen == 2)
                {
                    entering_initials = is_top_10(scores, snake.score);
                    initials[0] = 'A';
                    initials[1] = 'A';
                    initials[2] = 'A';
                    letter_id = 0;
                }
            }
        }
        else if (screen == 2)
        {
            if (entering_initials)
            {
                if (IsKeyPressed(KEY_UP))
                {
                    if (initials[letter_id] == 'Z')
                        initials[letter_id] = 'A';
                    else
                        initials[letter_id] += 1;
                }
                else if (IsKeyPressed(KEY_DOWN))
                {
                    if (initials[letter_id] == 'A')
                        initials[letter_id] = 'Z';
                    else
                        initials[letter_id] -= 1;
                }
                else if (IsKeyPressed(KEY_LEFT) && letter_id > 0)
                {
                    letter_id -= 1;
                }
                else if (IsKeyPressed(KEY_RIGHT) && letter_id < 2)
                {
                    letter_id += 1;
                }
                else if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
                {
                    add_score(initials, snake.score);
                    scores = load_scores();
                    entering_initials = false;
                }
            }
            else
            {
                int ch{GetCharPressed()};
                if (IsKeyPressed(KEY_R) || ch == 'r' || ch == 'R')
                {
                    start_game(board, snake, food, board.width, board.height, timer, turned, screen);
                }
                else if (ch == 'm' || ch == 'M')
                {
                    timer = 0.0f;
                    turned = false;
                    screen = 0;
                }
            }
        }

        BeginDrawing();
        ClearBackground(PURPLE_LIGHT);

        if (screen == 0)
        {
            DrawText("SNAKE", 385, 100, 64, PURPLE_DARK);
            DrawText("1. Petit (15x15)", 375, 225, 24, PURPLE_MID);
            DrawText("2. Moyen (20x20)", 375, 265, 24, PURPLE_MID);
            DrawText("3. Grand (30x20)", 375, 305, 24, PURPLE_MID);
            DrawText("Echap pour quitter", 390, 420, 18, PURPLE_DARK);
        }
        else
        {
            int offset_x{(700 - board.width * cell) / 2};
            int offset_y{(560 - board.height * cell) / 2};

            for (int y = 0; y < board.height; ++y)
            {
                for (int x = 0; x < board.width; ++x)
                {
                    if (is_wall(board, {x, y}))
                    {
                        DrawRectangle(offset_x + x * cell, offset_y + y * cell, cell, cell, PURPLE_DARK);
                    }
                }
            }

            DrawRectangle(offset_x + food.x * cell + 2, offset_y + food.y * cell + 2, cell - 4, cell - 4, PURPLE_MID);
            for (Position const &pos : snake.body)
            {
                DrawRectangle(offset_x + pos.x * cell + 2, offset_y + pos.y * cell + 2, cell - 4, cell - 4, PURPLE_DARK);
            }

            DrawText(TextFormat("Score : %d", snake.score), 725, 30, 28, PURPLE_DARK);

            if (screen == 2 && entering_initials)
            {
                for (int i = 0; i < 3; ++i)
                {
                    int lx{740 + i * 50};
                    DrawText(TextFormat("%c", initials[i]), lx, 110, 42, PURPLE_DARK);
                    if (i == letter_id)
                    {
                        DrawRectangle(lx - 2, 157, 32, 4, PURPLE_MID);
                    }
                }
                DrawText("Fleches : choisir", 725, 185, 18, PURPLE_MID);
                DrawText("Entree : Valider", 725, 210, 18, PURPLE_DARK);
            }
            else
            {
                DrawText("RANG", 725, 110, 18, PURPLE_MID);
                DrawText("SCORE", 810, 110, 18, PURPLE_MID);
                DrawText("NOM", 895, 110, 18, PURPLE_MID);

                int rank{1};
                int row_y{140};
                for (ScoreEntry const &entry : scores)
                {
                    DrawText(TextFormat("%d.", rank), 725, row_y, 18, PURPLE_DARK);
                    DrawText(TextFormat("%d", entry.score), 810, row_y, 18, PURPLE_DARK);
                    DrawText(entry.name.c_str(), 895, row_y, 18, PURPLE_DARK);
                    rank += 1;
                    row_y += 26;
                }

                if (screen == 2)
                {
                    DrawText("GAME OVER", 725, 415, 32, PURPLE_DARK);
                    DrawText("R : Recommencer", 725, 465, 20, PURPLE_MID);
                    DrawText("M : Menu", 725, 495, 20, PURPLE_MID);
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
