#include "BabyCreature.hpp"

BabyCreature::BabyCreature(const std::string& name)
    : Creature(name)
{
}

EvolutionStage BabyCreature::getStage() const
{
    return EvolutionStage::BABY;
}

std::string BabyCreature::spriteName() const
{
    return "baby";
}