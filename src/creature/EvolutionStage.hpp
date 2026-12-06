#ifndef EVOLUTION_STAGE_HPP
#define EVOLUTION_STAGE_HPP

#pragma once

#include <string>

// Stade de vie de la créature : une seule évolution, de bébé à adulte.
enum class EvolutionStage {
    BABY,
    ADULT
};

// Nom du stade en français, pour l'affichage ("Bébé", "Adulte").
std::string toString(EvolutionStage stage);

#endif // EVOLUTION_STAGE_HPP