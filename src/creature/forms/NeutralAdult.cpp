#include "NeutralAdult.hpp"

NeutralAdult::NeutralAdult(const Creature& previous)
    : AdultCreature(previous)
{
}

EvolutionQuality NeutralAdult::getQuality() const {
    return EvolutionQuality::NEUTRAL;
}

std::string NeutralAdult::spriteName() const {
    return "adult_neutral";
}