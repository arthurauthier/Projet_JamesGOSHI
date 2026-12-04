#ifndef BADCREATURE_HPP
#define BADCREATURE_HPP

#include <string>

#include "../creature/Creature.hpp"

class BadCreature : public Creature
{
public:
    explicit BadCreature(const Creature& previous);
    ~BadCreature() override = default;

    EvolutionStage getStage() const override;
    std::string    spriteName() const override;
    float          decayMultiplier() const override;
};

#endif // BADCREATURE_HPP