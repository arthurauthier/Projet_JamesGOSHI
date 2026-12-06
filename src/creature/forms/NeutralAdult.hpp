#ifndef NEUTRAL_ADULT_HPP
#define NEUTRAL_ADULT_HPP

#pragma once

#include <string>

#include "AdultCreature.hpp"

// Forme "neutre" : décroissance normale (decayMultiplier() de Creature, soit 1.0).
class NeutralAdult : public AdultCreature {
public:
    explicit NeutralAdult(const Creature& previous);

    EvolutionQuality getQuality() const override;
    std::string      spriteName() const override;
};

#endif // NEUTRAL_ADULT_HPP