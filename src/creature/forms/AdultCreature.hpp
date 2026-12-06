#ifndef ADULT_CREATURE_HPP
#define ADULT_CREATURE_HPP

#pragma once

#include "../Creature.hpp"

// Base commune aux trois formes adultes.
// Reste abstraite : getQuality() et spriteName() sont définis par chaque forme.
class AdultCreature : public Creature {
public:
    EvolutionStage getStage() const override;
    float          nextEvolutionTime() const override;   // jamais : l'adulte n'évolue plus

protected:
    // Reprend le nom et les besoins de la forme précédente (le bébé).
    explicit AdultCreature(const Creature& previous);
};

#endif // ADULT_CREATURE_HPP