#ifndef GOODCREATURE_HPP
#define GOODCREATURE_HPP

#include <string>

#include "../creature/Creature.hpp"

class GoodCreature : public Creature
{
public:
    // Crée la forme à partir de la créature précédente
    // (conserve le nom et l'état des besoins)
    explicit GoodCreature(const Creature& previous);
    ~GoodCreature() override = default;

    EvolutionStage getStage() const override;
    std::string    spriteName() const override;
    float          decayMultiplier() const override;
};

#endif // GOODCREATURE_HPP