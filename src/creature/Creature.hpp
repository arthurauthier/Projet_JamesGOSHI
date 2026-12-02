#ifndef CREATURE_HPP
#define CREATURE_HPP

#include <string>

#include "Need.hpp"
#include "CreatureState.hpp"
#include "EvolutionStage.hpp"

class Creature
{
protected:
    std::string name;
    Need hunger;
    Need cleanliness;
    Need happiness;

    explicit Creature(const std::string& name);
    Creature(const Creature&) = default;   // utilisé par les formes évoluées

public:
    virtual ~Creature() = default;

    void update(float dt);
    void feed();
    void clean();
    void play(bool won);

    CreatureState getState() const;
    float         averageNeeds() const;

    // Propres à chaque forme
    virtual EvolutionStage getStage() const = 0;
    virtual std::string    spriteName() const = 0;
    virtual float          decayMultiplier() const;   // 1.0f par défaut

    // Accesseurs
    const std::string& getName() const;
    const Need&        getHunger() const;
    const Need&        getCleanliness() const;
    const Need&        getHappiness() const;
};

#endif // CREATURE_HPP