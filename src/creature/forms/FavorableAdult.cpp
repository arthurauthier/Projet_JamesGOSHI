#include "FavorableAdult.hpp"

namespace {
    constexpr float DECAY_MULTIPLIER = 0.1f;
}

FavorableAdult::FavorableAdult(const Creature& previous)
    : AdultCreature(previous)
{
}

EvolutionQuality FavorableAdult::getQuality() const {
    return EvolutionQuality::FAVORABLE;
}

std::string FavorableAdult::spriteName() const {
    return "adult_good";
}

float FavorableAdult::decayMultiplier() const {
    return DECAY_MULTIPLIER;
}
