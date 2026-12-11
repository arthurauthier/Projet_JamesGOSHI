#ifndef CREATURE_HPP
#define CREATURE_HPP

#pragma once

#include <set>
#include <string>

#include "Need.hpp"
#include "NeedType.hpp"
#include "CreatureState.hpp"
#include "EvolutionStage.hpp"
#include "EvolutionQuality.hpp"

class Creature {
public:
    virtual ~Creature() = default;

    void update(float dt);
    void feed();
    void clean();
    void play(bool won);

    Need&       getNeed(NeedType type);
    const Need& getNeed(NeedType type) const;

    std::set<CreatureState> getStates() const;
    bool  hasState(CreatureState s) const;
    float averageNeeds() const;

    const std::string& getName() const;
    void setName(const std::string& name);

    // Propres à chaque forme
    virtual EvolutionStage   getStage() const = 0;
    virtual EvolutionQuality getQuality() const = 0;
    virtual std::string      spriteName() const = 0;
    virtual float            nextEvolutionTime() const = 0;
    virtual bool             canEvolve() const;        // false par défaut
    virtual float            decayMultiplier() const;  // 1.0f par défaut

protected:
    explicit Creature(const std::string& name);
    Creature(const Creature&) = default;   // utilisé lors de l'évolution

    std::string name_;
    Need hunger_;
    Need cleanliness_;
    Need happiness_;
};

#endif // CREATURE_HPP
