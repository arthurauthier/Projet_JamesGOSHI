#ifndef BABY_CREATURE_HPP
#define BABY_CREATURE_HPP

#pragma once

#include <string>

#include "../Creature.hpp"

// Forme de départ : le bébé. C'est la seule qui peut évoluer.
class BabyCreature : public Creature {
public:
    explicit BabyCreature(const std::string& name);

    EvolutionStage   getStage() const override;
    EvolutionQuality getQuality() const override;
    std::string      spriteName() const override;
    float            nextEvolutionTime() const override;
    bool             canEvolve() const override;
};

#endif // BABY_CREATURE_HPP