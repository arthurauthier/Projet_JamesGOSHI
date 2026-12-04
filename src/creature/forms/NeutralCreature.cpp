#include "NeutralCreature.hpp"

NeutralCreature::NeutralCreature(const Creature& previous)
    : Creature(previous)
{
}

EvolutionStage NeutralCreature::getStage() const
{
    return EvolutionStage::NEUTRAL_FORM;
}

std::string NeutralCreature::spriteName() const
{
    return "neutral";
}