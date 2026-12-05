#include "Food.hpp"
#include "random.hpp"

Position spawn_food(Board const &board, Snake const &snake)
{
    Position food{};

    do
    {
        food.x = random_int(1, board.width - 1);
        food.y = random_int(1, board.height - 1);
    } while (is_wall(board, food) || is_snake_at(snake, food));

    return food;
}
