#ifndef EVOLUTION_MANAGER_HPP
#define EVOLUTION_MANAGER_HPP

#pragma once

#include <memory>

#include "../creature/Creature.hpp"
#include "../creature/EvolutionQuality.hpp"
#include "../core/GameClock.hpp"

// Décide quand et vers quelle forme la créature évolue.
// Ne modifie jamais la créature : il en construit une nouvelle à sa place.
class EvolutionManager {
public:
    // Renvoie la forme suivante si l'évolution est due, nullptr sinon.
    std::unique_ptr<Creature> checkEvolution(const Creature& c, const GameClock& clock) const;
    std::unique_ptr<Creature> createNextForm(const Creature& c, EvolutionQuality q) const;
    EvolutionQuality evaluateQuality(const Creature& c) const;

private:
    bool isEvolutionDue(const Creature& c, const GameClock& clock) const;
};

#endif // EVOLUTION_MANAGER_HPP
