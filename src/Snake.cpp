#include "Snake.hpp"

Snake create_snake(Position start_pos, int initial_length)
{
    Snake snake{};
    snake.direction = Direction::Right;
    snake.score = 0;

    for (int i = 0; i < initial_length; ++i)
    {
        // Je place la tête (i=0) et le reste du corps de 1 vers la gauche (x-i)
        snake.body.push_back({start_pos.x - i, start_pos.y});
    }

    return snake;
}

Position next_head_position(Snake const &snake)
{
    Position next{snake.body[0]};

    if (snake.direction == Direction::Up)
    {
        next.y -= 1;
    }
    else if (snake.direction == Direction::Down)
    {
        next.y += 1;
    }
    else if (snake.direction == Direction::Left)
    {
        next.x -= 1;
    }
    else if (snake.direction == Direction::Right)
    {
        next.x += 1;
    }

    return next;
}

void move_snake(Snake &snake, bool eaten)
{
    Position new_head{next_head_position(snake)};
    snake.body.insert(snake.body.begin(), new_head);

    if (!eaten)
    {
        snake.body.pop_back();
    }
}

void change_direction(Snake &snake, Direction new_dir)
{
    if (snake.direction == Direction::Up && new_dir == Direction::Down)
        return;
    if (snake.direction == Direction::Down && new_dir == Direction::Up)
        return;
    if (snake.direction == Direction::Left && new_dir == Direction::Right)
        return;
    if (snake.direction == Direction::Right && new_dir == Direction::Left)
        return;

    snake.direction = new_dir;
}

bool hit_itself(Snake const &snake)
{
    Position head{snake.body[0]};
    for (std::size_t i{1}; i < snake.body.size(); ++i)
    {
        if (snake.body[i] == head)
        {
            return true;
        }
    }
    return false;
}

bool is_snake_at(Snake const &snake, Position pos)
{
    for (Position const &segment : snake.body)
    {
        if (segment == pos)
        {
            return true;
        }
    }
    return false;
}
