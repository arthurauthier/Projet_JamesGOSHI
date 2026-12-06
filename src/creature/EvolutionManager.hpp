#ifndef EVOLUTION_MANAGER_HPP
#define EVOLUTION_MANAGER_HPP

#pragma once

#include <memory>
#include "../creature/EvolutionQuality.hpp"

class Creature;
class GameClock;

// Décide quand la créature évolue et vers quelle forme.
// Ne modifie jamais la créature : il en construit une nouvelle à partir de l'ancienne.
class EvolutionManager {
public:
    // Renvoie la forme suivante si l'évolution est due, nullptr sinon.
    // Game remplace alors sa créature par le résultat.
    std::unique_ptr<Creature> checkEvolution(const Creature& c, const GameClock& clock) const;

    // Public : le mode démo s'en sert pour forcer une forme.
    // Reprend le nom et les besoins de c. NONE n'est pas une forme adulte : traité comme NEUTRAL.
    std::unique_ptr<Creature> createNextForm(const Creature& c, EvolutionQuality q) const;

private:
    bool isEvolutionDue(const Creature& c, const GameClock& clock) const;
    EvolutionQuality evaluateQuality(const Creature& c) const;

    // Seuils appliqués à la moyenne des besoins sur toute la vie (0 à 100).
    static constexpr float FAVORABLE_THRESHOLD   = 70.f;   // >= : bien traitée
    static constexpr float UNFAVORABLE_THRESHOLD = 35.f;   // <= : mal traitée
};

#endif // EVOLUTION_MANAGER_HPP