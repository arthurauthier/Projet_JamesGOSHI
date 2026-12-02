#include "GoodCreature.hpp"

GoodCreature::GoodCreature(const Creature& previous)
    : Creature(previous)
{
}

EvolutionStage GoodCreature::getStage() const
{
    return EvolutionStage::GOOD_FORM;
}

std::string GoodCreature::spriteName() const
{
    return "good";
}

float GoodCreature::decayMultiplier() const
{
    return 0.7f;   // les besoins baissent plus lentement
}