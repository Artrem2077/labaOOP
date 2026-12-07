#include "Attribute.h"

Attribute::Attribute(int value, int max_value):
  value_(value), max_value_(max_value){  
    validationMax();
    validationMin();
}

void Attribute::restore(int added_values){
    value_ += added_values;
    validationMax();
}

void Attribute::damage(int removed_values){
    value_ -= removed_values;
    validationMin();
}

void Attribute::increaseMaxAndValue(int added_max_values) {
    max_value_ += added_max_values;
    value_ += added_max_values;
    validationMax();
}
void Attribute::increaseMax(int added_max_values){
    max_value_+=added_max_values;
}

void Attribute::validationMax(){
    if (value_ > max_value_) {
        value_ = max_value_;
    }
}
void Attribute::validationMin(){
    if (value_ < 0) {
        value_ = 0;
    }
}