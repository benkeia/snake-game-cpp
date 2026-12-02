#pragma once

struct Position
{
    int x{0};
    int y{0};

    // Permet de comparer des valeurs du struct
    bool operator==(Position const &b) const
    {
        return x == b.x && y == b.y;
    }
};
