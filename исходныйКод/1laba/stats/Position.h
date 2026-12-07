#ifndef POSITION_H
#define POSITION_H

class Position{
    int x_;
    int y_;
public:
    Position(): Position(0,0){}
    Position(int x, int y): x_(x), y_(y){}

    int getX() const {return x_;}
    int getY() const {return y_;}

    int chebyshevDistanceTo(const Position& other) const;

    Position operator+(const Position& other) const {
        return Position(x_ + other.getX(), y_ + other.getY());
    }

    bool operator==(const Position& other) const {
        return x_ == other.getX() && y_ == other.getY();
    }

};

#endif