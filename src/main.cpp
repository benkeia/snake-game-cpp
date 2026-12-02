#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>
#include "Board.hpp"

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
    Board board{};
    bool running{true};

    while (running)
    {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::set_cursor_position(1, 1);

        if (screen == 1)
        {
            for (int y = 0; y < board.height; ++y)
            {
                for (int x = 0; x < board.width; ++x)
                {
                    if (is_wall(board, {x, y}))
                    {
                        terminal_ctrl::set_background_color(terminal_ctrl::ColorCode::WHITE);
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
                    terminal_ctrl::clear_screen();
                    screen = 1;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_2)
                {
                    board = create_board(20, 20);
                    terminal_ctrl::clear_screen();
                    screen = 1;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_3)
                {
                    board = create_board(30, 20);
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

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
        {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
            {
                running = false;
            }
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}
