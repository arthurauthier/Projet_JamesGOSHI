#ifndef FAVORABLE_ADULT_HPP
#define FAVORABLE_ADULT_HPP

#pragma once

#include <string>

#include "AdultCreature.hpp"

// Forme "good" : créature bien traitée, ses besoins baissent plus lentement.
class FavorableAdult : public AdultCreature {
public:
    explicit FavorableAdult(const Creature& previous);

    EvolutionQuality getQuality() const override;
    std::string      spriteName() const override;
    float            decayMultiplier() const override;
};

#endif // FAVORABLE_ADULT_HPP