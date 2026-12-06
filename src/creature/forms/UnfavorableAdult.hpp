#ifndef UNFAVORABLE_ADULT_HPP
#define UNFAVORABLE_ADULT_HPP

#pragma once

#include <string>

#include "AdultCreature.hpp"

// Forme "bad" : créature négligée, ses besoins baissent plus vite.
class UnfavorableAdult : public AdultCreature {
public:
    explicit UnfavorableAdult(const Creature& previous);

    EvolutionQuality getQuality() const override;
    std::string      spriteName() const override;
    float            decayMultiplier() const override;
};

#endif // UNFAVORABLE_ADULT_HPP