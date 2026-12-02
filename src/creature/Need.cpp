#include "../creature/Need.hpp"
#include <algorithm>

Need::Need(const std::string& name, float decayRate, float startValue)
    : name_(name), value_(startValue), decayRate_(decayRate) 
{
    value_ = std::clamp(value_, 0.0f, MAX_VALUE);
}

void Need::decay(float dt) {
    value_ -= decayRate_ * dt;
    value_ = std::clamp(value_, 0.0f, MAX_VALUE);
}

void Need::increase(float amount) {
    value_ += amount;
    value_ = std::clamp(value_, 0.0f, MAX_VALUE);
}

void Need::setValue(float value) {
    value_ = std::clamp(value, 0.0f, MAX_VALUE);
}

float Need::getValue() const {
    return value_;
}   

float Need::getRatio() const {
    return value_ / MAX_VALUE;
}

const std::string& Need::getName() const {
    return name_;
}

bool Need::isAlmostFull() const {
    return value_ >= HIGH_THRESHOLD;
}

bool Need::isAlmostEmpty() const {
    return value_ <= LOW_THRESHOLD;
}

bool Need::isEmpty() const {
    return value_ <= 0.0f;
<<<<<<< HEAD
}

=======
}
>>>>>>> main
