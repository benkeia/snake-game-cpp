#include "Board.hpp"

Board create_board(int width, int height)
{
    Board board{};
    board.width = width;
    board.height = height;

    for (int y = 0; y < height; ++y)
    {
        std::vector<bool> row{};
        for (int x = 0; x < width; ++x)
        {
            if (x == 0 || x == width - 1 || y == 0 || y == height - 1)
            {
                row.push_back(true);
            }
            else
            {
                row.push_back(false);
            }
        }
        board.walls.push_back(row);
    }

    return board;
}

bool is_wall(Board const &board, Position pos)
{
    if (pos.x < 0 || pos.x >= board.width || pos.y < 0 || pos.y >= board.height)
    {
        return true;
    }

    return board.walls[pos.y][pos.x];
}
