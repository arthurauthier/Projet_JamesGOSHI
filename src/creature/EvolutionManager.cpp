#include "EvolutionManager.hpp"

#include "../creature/forms/FavorableAdult.hpp"
#include "../creature/forms/NeutralAdult.hpp"
#include "../creature/forms/UnfavorableAdult.hpp"

namespace {
    // Moyenne des besoins au moment de l'évolution
    constexpr float FAVORABLE_THRESHOLD = 70.0f;   // >= 70 : forme "good"
    constexpr float NEUTRAL_THRESHOLD   = 40.0f;   // >= 40 : forme "neutre", sinon "bad"
}

std::unique_ptr<Creature> EvolutionManager::checkEvolution(const Creature& c,
                                                           const GameClock& clock) const {
    if (!isEvolutionDue(c, clock))
        return nullptr;

    return createNextForm(c, evaluateQuality(c));
}

bool EvolutionManager::isEvolutionDue(const Creature& c, const GameClock& clock) const {
    return c.canEvolve() && clock.getElapsed() >= c.nextEvolutionTime();
}

EvolutionQuality EvolutionManager::evaluateQuality(const Creature& c) const {
    const float average = c.averageNeeds();

    if (average >= FAVORABLE_THRESHOLD) return EvolutionQuality::FAVORABLE;
    if (average >= NEUTRAL_THRESHOLD)   return EvolutionQuality::NEUTRAL;
    return EvolutionQuality::UNFAVORABLE;
}

std::unique_ptr<Creature> EvolutionManager::createNextForm(const Creature& c,
                                                           EvolutionQuality q) const {
    std::unique_ptr<Creature> evolved;
    const char* evolvedName = nullptr;

    switch (q) {
        case EvolutionQuality::FAVORABLE:
            evolved = std::make_unique<FavorableAdult>(c);
            evolvedName = "Pierre-Henri";
            break;
        case EvolutionQuality::NEUTRAL:
            evolved = std::make_unique<NeutralAdult>(c);
            evolvedName = "Jean-Eude";
            break;
        case EvolutionQuality::UNFAVORABLE:
            evolved = std::make_unique<UnfavorableAdult>(c);
            evolvedName = "Kévin";
            break;
        case EvolutionQuality::NONE:
            return nullptr;
    }

    if (evolved && evolvedName) evolved->setName(evolvedName);
    return evolved;
}
