#pragma once
#include <vector>
#include "Position.hpp"

struct Board
{
    int width{0};
    int height{0};
    std::vector<std::vector<bool>> walls{};
};

Board create_board(int width, int height);
bool is_wall(Board const &board, Position pos);
