#include "creature/EvolutionManager.hpp"
#include "core/GameClock.hpp"
#include "creature/Creature.hpp"
#include "creature/forms/FavorableAdult.hpp"
#include "creature/forms/NeutralAdult.hpp"
#include "creature/forms/UnfavorableAdult.hpp"

std::unique_ptr<Creature> EvolutionManager::checkEvolution(const Creature& c,
                                                           const GameClock& clock) const
{
    if (!isEvolutionDue(c, clock)) {
        return nullptr;
    }
    return createNextForm(c, evaluateQuality(c));
}

bool EvolutionManager::isEvolutionDue(const Creature& c, const GameClock& clock) const {
    // On teste canEvolve() en premier : un adulte (ou une créature morte) n'évolue plus.
    return c.canEvolve()
        && !c.isDead()
        && clock.getElapsed() >= c.nextEvolutionTime();
}

EvolutionQuality EvolutionManager::evaluateQuality(const Creature& c) const {
    const float care = c.careAverage();

    if (care >= FAVORABLE_THRESHOLD)   return EvolutionQuality::FAVORABLE;
    if (care <= UNFAVORABLE_THRESHOLD) return EvolutionQuality::UNFAVORABLE;
    return EvolutionQuality::NEUTRAL;
}

std::unique_ptr<Creature> EvolutionManager::createNextForm(const Creature& c,
                                                           EvolutionQuality q) const
{
    switch (q) {
        case EvolutionQuality::FAVORABLE:
            return std::make_unique<FavorableAdult>(c);
        case EvolutionQuality::UNFAVORABLE:
            return std::make_unique<UnfavorableAdult>(c);
        case EvolutionQuality::NEUTRAL:
        case EvolutionQuality::NONE:
        default:
            return std::make_unique<NeutralAdult>(c);
    }
}