#pragma once
#include <vector>
#include "Position.hpp"

enum class Direction
{
    Up,
    Down,
    Left,
    Right
};

struct Snake
{
    std::vector<Position> body{};
    Direction direction{Direction::Right};
    int score{0};
};

Snake create_snake(Position start_pos, int initial_length);
Position next_head_position(Snake const &snake);
void move_snake(Snake &snake, bool eaten);
void change_direction(Snake &snake, Direction new_dir);
bool hit_itself(Snake const &snake);
bool is_snake_at(Snake const &snake, Position pos);
