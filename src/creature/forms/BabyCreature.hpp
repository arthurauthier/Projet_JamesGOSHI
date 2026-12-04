#ifndef BABYCREATURE_HPP
#define BABYCREATURE_HPP

#include <string>

#include "../creature/Creature.hpp"

class BabyCreature : public Creature
{
public:
    explicit BabyCreature(const std::string& name = "Cesichi");
    ~BabyCreature() override = default;

    EvolutionStage getStage() const override;
    std::string    spriteName() const override;
};

#endif // BABYCREATURE_HPP