#include "Creature.hpp"

Creature::Creature(const std::string& name)
    : name(name),
      hunger("hunger", Need::MAX_VALUE, 2.0f),
      cleanliness("cleanliness", Need::MAX_VALUE, 1.0f),
      happiness("happiness", Need::MAX_VALUE, 1.5f)
{
}

void Creature::update(float dt)
{
    const float scaled = dt * decayMultiplier();
    hunger.decay(scaled);
    cleanliness.decay(scaled);
    happiness.decay(scaled);
}

float Creature::averageNeeds() const
{
    return (hunger.getValue() + cleanliness.getValue() + happiness.getValue()) / 3.0f;
}

float Creature::decayMultiplier() const
{
    return 1.0f;
}