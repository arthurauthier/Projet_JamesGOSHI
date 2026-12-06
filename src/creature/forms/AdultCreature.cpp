#include "AdultCreature.hpp"

#include <limits>

AdultCreature::AdultCreature(const Creature& previous)
    : Creature(previous)
{
}

EvolutionStage AdultCreature::getStage() const {
    return EvolutionStage::ADULT;
}

float AdultCreature::nextEvolutionTime() const {
    return std::numeric_limits<float>::infinity();
}