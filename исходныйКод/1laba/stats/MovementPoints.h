#ifndef MOVMENTPOINTS_H
#define MOVMENTPOINTS_H

class MovementPoints{
    int value_;
public:
    explicit MovementPoints(int value = 0): value_(value){}

    bool spend(int amount);

    void reset(int base_speed){ value_ = base_speed;}

    bool hasEnough(int amount) const {return value_ >= amount;}
    int getValue() const {return value_;}

};

#endif