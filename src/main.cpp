#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

int main()
{
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode{};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    int screen{0};
    int tile_size{0};
    bool running{true};

    while (running)
    {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        if (screen == 1)
        {
            for (int i = 0; i < 16; ++i)
            {
                for (int j = 0; j < 16; ++j)
                {
                    if (i == 0 | i == 15 | j == 0 | j == 15)
                    {
                        std::cout << "■ ";
                    }
                    else
                    {
                        std::cout << "  ";
                    }
                }
                std::cout << std::endl;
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
                    tile_size = 1;
                    terminal_ctrl::clear_screen();
                    screen = 1;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_2)
                {
                    tile_size = 2;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_3)
                {
                    tile_size = 3;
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
