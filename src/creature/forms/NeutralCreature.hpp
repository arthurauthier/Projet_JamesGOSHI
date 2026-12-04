#ifndef NEUTRALCREATURE_HPP
#define NEUTRALCREATURE_HPP

#include <string>

#include "../creature/Creature.hpp"

class NeutralCreature : public Creature
{
public:
    explicit NeutralCreature(const Creature& previous);
    ~NeutralCreature() override = default;

    EvolutionStage getStage() const override;
    std::string    spriteName() const override;
};

#endif // NEUTRALCREATURE_HPP