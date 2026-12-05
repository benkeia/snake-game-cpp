#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>
#include "Board.hpp"
#include "Food.hpp"
#include "Snake.hpp"

int main()
{
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode{};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    terminal_ctrl::clear_screen();
    int screen{0};
    Snake snake{};
    Board board{};
    Position food{};
    bool running{true};

    while (running)
    {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::set_cursor_position(1, 1);

        if (screen == 2)
        {
            std::cout << R"(   _____                         ____
  / ____|                       / __ \
 | |  __  __ _ _ __ ___   ___  | |  | |_   _____ _ __
 | | |_ |/ _` | '_ ` _ \ / _ \ | |  | \ \ / / _ \ '__|
 | |__| | (_| | | | | | |  __/ | |__| |\ V /  __/ |
  \_____|\__,_|_| |_| |_|\___|  \____/  \_/ \___|_|

                                                      )"
                      << "\n \n";
            std::cout << "Score final : " << snake.score << "\n\n";
            std::cout << "Appuyez sur R pour rejouer, ou Echap pour quitter\n";

            while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
            {
                char c{terminal_ctrl::character_from_key(*key)};
                if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
                {
                    running = false;
                }
                else if (c == 'r' || c == 'R')
                {
                    terminal_ctrl::clear_screen();
                    screen = 0;
                }
            }
        }

        if (screen == 1)
        {
            bool turned{false};
            while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
            {
                char c{terminal_ctrl::character_from_key(*key)};

                if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
                {
                    running = false;
                }
                else if (!turned)
                {
                    if (*key == terminal_ctrl::KeyCode::KEY_UP || c == 'z' || c == 'Z' || c == 'w' || c == 'W')
                    {
                        change_direction(snake, Direction::Up);
                        turned = true;
                    }
                    else if (*key == terminal_ctrl::KeyCode::KEY_DOWN || c == 's' || c == 'S')
                    {
                        change_direction(snake, Direction::Down);
                        turned = true;
                    }
                    else if (*key == terminal_ctrl::KeyCode::KEY_LEFT || c == 'q' || c == 'Q' || c == 'a' || c == 'A')
                    {
                        change_direction(snake, Direction::Left);
                        turned = true;
                    }
                    else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT || c == 'd' || c == 'D')
                    {
                        change_direction(snake, Direction::Right);
                        turned = true;
                    }
                }
            }

            bool eaten{next_head_position(snake) == food};
            move_snake(snake, eaten);

            if (is_wall(board, snake.body[0]) || hit_itself(snake))
            {
                terminal_ctrl::clear_screen();
                screen = 2;
            }
            else
            {
                if (eaten)
                {
                    snake.score += 1;
                    food = spawn_food(board, snake);
                }

                for (int y = 0; y < board.height; ++y)
                {
                    for (int x = 0; x < board.width; ++x)
                    {
                        Position pos{x, y};
                        if (is_wall(board, pos))
                        {
                            terminal_ctrl::set_background_color(terminal_ctrl::ColorCode::WHITE);
                            std::cout << "  ";
                            terminal_ctrl::restore_default_attributes();
                        }
                        else if (pos == snake.body[0])
                        {
                            terminal_ctrl::set_background_color(terminal_ctrl::ColorCode::GREEN);
                            terminal_ctrl::set_text_color(terminal_ctrl::ColorCode::BLACK);
                            std::cout << "Oo";
                            terminal_ctrl::restore_default_attributes();
                        }
                        else if (is_snake_at(snake, pos))
                        {
                            terminal_ctrl::set_background_color(terminal_ctrl::ColorCode::GREEN);
                            std::cout << "  ";
                            terminal_ctrl::restore_default_attributes();
                        }
                        else if (pos == food)
                        {
                            terminal_ctrl::set_background_color(terminal_ctrl::ColorCode::RED);
                            std::cout << "  ";
                            terminal_ctrl::restore_default_attributes();
                        }
                        else
                        {
                            std::cout << "  ";
                        }
                    }
                    std::cout << '\n';
                }
                std::cout << "\nScore : " << snake.score << '\n';
            }
        }

        if (screen == 0)
        {

            std::cout << R"(   _____             _
  / ____|           | |
 | (___  _ __   __ _| | _____    __ _  __ _ _ __ ___   ___
  \___ \| '_ \ / _` | |/ / _ \  / _` |/ _` | '_ ` _ \ / _ \
  ____) | | | | (_| |   <  __/ | (_| | (_| | | | | | |  __/
 |_____/|_| |_|\__,_|_|\_\___|  \__, |\__,_|_| |_| |_|\___|
                                 __/ |
                                |___/                      )"
                      << "\n \n";
            std::cout << "Choisissez la taille du plateau :\n";
            std::cout << "1. Petit (15x15)\n";
            std::cout << "2. Moyen (20x20)\n";
            std::cout << "3. Grand (30x20)\n";

            while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
            {
                if (*key == terminal_ctrl::KeyCode::KEY_1)
                {
                    board = create_board(15, 15);
                    snake = create_snake({board.width / 2, board.height / 2}, 3);
                    food = spawn_food(board, snake);
                    terminal_ctrl::clear_screen();
                    screen = 1;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_2)
                {
                    board = create_board(20, 20);
                    snake = create_snake({board.width / 2, board.height / 2}, 3);
                    food = spawn_food(board, snake);
                    terminal_ctrl::clear_screen();
                    screen = 1;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_3)
                {
                    board = create_board(30, 20);
                    snake = create_snake({board.width / 2, board.height / 2}, 3);
                    food = spawn_food(board, snake);
                    terminal_ctrl::clear_screen();
                    screen = 1;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
                {
                    running = false;
                }
            }

            std::cout
                << "Appuyez sur Echap pour quitter\n";
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}
