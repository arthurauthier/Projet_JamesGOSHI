#include "UnfavorableAdult.hpp"

namespace {
    constexpr float DECAY_MULTIPLIER = 1.5f;
}

UnfavorableAdult::UnfavorableAdult(const Creature& previous)
    : AdultCreature(previous)
{
}

EvolutionQuality UnfavorableAdult::getQuality() const {
    return EvolutionQuality::UNFAVORABLE;
}

std::string UnfavorableAdult::spriteName() const {
    return "adult_bad";
}

float UnfavorableAdult::decayMultiplier() const {
    return DECAY_MULTIPLIER;
}