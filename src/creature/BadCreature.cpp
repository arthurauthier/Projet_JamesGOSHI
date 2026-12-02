#include "BadCreature.hpp"

BadCreature::BadCreature(const Creature& previous)
    : Creature(previous)
{
}

EvolutionStage BadCreature::getStage() const
{
    return EvolutionStage::BAD_FORM;
}

std::string BadCreature::spriteName() const
{
    return "bad";
}

float BadCreature::decayMultiplier() const
{
    return 1.5f;   // les besoins baissent plus vite
}