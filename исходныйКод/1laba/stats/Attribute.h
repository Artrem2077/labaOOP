#ifndef ATTTRIBUTE_H
#define ATTTRIBUTE_H

class Attribute{
protected:
    int value_;
    int max_value_;
public:
    Attribute(int value, int max_value);
    virtual ~Attribute() = default;

    virtual void restore(int added_values);
    virtual void damage(int removed_values);
    virtual void increaseMax(int added_max_values);

    void validationMax();
    void validationMin();
    virtual void increaseMaxAndValue(int added_max_values);

    int getValue() const {return value_;}
    int getMaxValue() const {return max_value_;}
};

#endif