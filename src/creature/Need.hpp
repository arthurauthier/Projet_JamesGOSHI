#ifndef NEED_HPP
#define NEED_HPP

#pragma once
#include <string>

class Need {
public:
    Need(const std::string& name, float decayRate, float startValue = 100.0f);
    
    void decay(float dt);
    void increase(float amount);
    void setValue(float value);

    float getValue() const;
    float getRatio() const;
    const std::string& getName() const;

    bool isAlmostFull() const;
    bool isAlmostEmpty() const;
    bool isEmpty() const;

private:
    static constexpr float MAX_VALUE = 100.0f;
    static constexpr float LOW_THRESHOLD = 25.0f;
    static constexpr float HIGH_THRESHOLD = 90.0f;

    std::string name_;
    float value_;
    float decayRate_;
};

#endif // NEED_HPP