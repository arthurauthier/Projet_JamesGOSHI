#ifndef CREATURE_HPP
#define CREATURE_HPP

#include <string>

#include "./Need.hpp"
#include "./CreatureState.hpp"
#include "./EvolutionStage.hpp"

class Creature
{
private:
    std::string name;
    Need hunger;
    Need cleanliness;
    Need happiness;
    EvolutionStage stage;

public:
    explicit Creature(const std::string& name = "James");
    ~Creature() = default;
    void update(float dt);
    void feed();
    void clean();
    void play(bool won);

    CreatureState getState() const;

    void evolveTo(EvolutionStage s);
    const std::string& getName() const;
    EvolutionStage     getStage() const;
    const Need&        getHunger() const;
    const Need&        getCleanliness() const;
    const Need&        getHappiness() const;
};

#endif