#ifndef EVOLUTION_QUALITY_HPP
#define EVOLUTION_QUALITY_HPP

#pragma once

// Qualité de l'évolution, selon la façon dont la créature a été traitée.
enum class EvolutionQuality {
    NONE,          // pas encore évoluée (bébé)
    FAVORABLE,     // forme "good"
    NEUTRAL,       // forme neutre
    UNFAVORABLE    // forme "bad"
};

#endif // EVOLUTION_QUALITY_HPP