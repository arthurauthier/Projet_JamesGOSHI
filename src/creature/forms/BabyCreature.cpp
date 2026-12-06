#include "BabyCreature.hpp"

namespace {
    // Temps de jeu (en secondes) auquel le bébé devient adulte
    constexpr float EVOLUTION_TIME = 120.0f;
}

BabyCreature::BabyCreature(const std::string& name)
    : Creature(name)
{
}

EvolutionStage BabyCreature::getStage() const {
    return EvolutionStage::BABY;
}

EvolutionQuality BabyCreature::getQuality() const {
    return EvolutionQuality::NONE;   // pas encore de qualité d'évolution
}

std::string BabyCreature::spriteName() const {
    return "baby";
}

float BabyCreature::nextEvolutionTime() const {
    return EVOLUTION_TIME;
}

bool BabyCreature::canEvolve() const {
    return true;
}