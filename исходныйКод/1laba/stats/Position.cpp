#include "Position.h"

int Position::chebyshevDistanceTo(const Position& other) const{
    int dx = x_ - other.getX();
    int dy = y_ - other.getY();

    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;

    return dx > dy? dx : dy;
}