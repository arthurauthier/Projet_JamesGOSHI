#include "DemoMode.hpp"

#include <algorithm>
#include <utility>

#include "../creature/EvolutionManager.hpp"
#include "../core/GameClock.hpp"
#include "../creature/Creature.hpp"
#include "../creature/forms/BabyCreature.hpp"

DemoMode::DemoMode()
    : active_(false), timeSpeed_(DEFAULT_SPEED)
{
}

void DemoMode::toggle() {
    active_ = !active_;
}

bool DemoMode::isActive() const {
    return active_;
}

void DemoMode::accelerateTime(GameClock& clock) const {
    clock.setSpeed(active_ ? timeSpeed_ : NORMAL_SPEED);
}

void DemoMode::setTimeSpeed(GameClock& clock, float factor) {
    timeSpeed_ = std::clamp(factor, NORMAL_SPEED, MAX_SPEED);
    if (active_) clock.setSpeed(timeSpeed_);
}

void DemoMode::setTime(GameClock& clock, float seconds) {
    clock.setElapsed(seconds);
}

void DemoMode::addToTime(GameClock& clock, float seconds) {
    clock.setElapsed(clock.getElapsed() + seconds);
}

void DemoMode::setNeed(Creature& c, NeedType type, float value) {
    c.getNeed(type).setValue(value);
}

void DemoMode::adjustNeed(Creature& c, NeedType type, float delta) {
    Need& n = c.getNeed(type);
    n.setValue(n.getValue() + delta);
}

void DemoMode::setAllNeeds(Creature& c, float value) {
    setNeed(c, NeedType::HUNGER,      value);
    setNeed(c, NeedType::CLEANLINESS, value);
    setNeed(c, NeedType::HAPPINESS,   value);
}

void DemoMode::kill(Creature& c) {
    setAllNeeds(c, 0.f);   // les trois besoins vides = état DYING
}

bool DemoMode::forceForm(std::unique_ptr<Creature>& creature, EvolutionQuality target,
                         GameClock& clock, const EvolutionManager& evolution)
{
    if (!creature) return false;

    if (target == EvolutionQuality::NONE) {
        // Retour au stade bébé : nouvelle créature (vivante, besoins pleins), même nom.
        creature = std::make_unique<BabyCreature>(creature->getName());
        clock.reset();          // sinon l'évolution serait immédiatement due
        return true;
    }

    if (creature->hasState(CreatureState::DYING)) return false;   // seul le retour bébé permet de recommencer

    // Bébé -> adulte, ou changement de caractère d'un adulte (besoins et nom conservés).
    std::unique_ptr<Creature> next = evolution.createNextForm(*creature, target);
    if (!next) return false;

    creature = std::move(next);
    return true;
}

bool DemoMode::handleKey(sf::Keyboard::Key k, GameClock& clock,
                         std::unique_ptr<Creature>& creature,
                         const EvolutionManager& evolution)
{
    using Key = sf::Keyboard::Key;

    if (k == Key::F1) {
        toggle();
        accelerateTime(clock);
        return false;
    }
    if (!active_ || !creature) return false;

    Creature& c = *creature;

    switch (k) {
        // Temps
        case Key::Up:    setTimeSpeed(clock, timeSpeed_ * 2.f); break;
        case Key::Down:  setTimeSpeed(clock, timeSpeed_ / 2.f); break;
        case Key::Right: addToTime(clock,  TIME_STEP); break;
        case Key::Left:  addToTime(clock, -TIME_STEP); break;

        // Besoins
        case Key::Q: adjustNeed(c, NeedType::HUNGER,       NEED_STEP); break;
        case Key::A: adjustNeed(c, NeedType::HUNGER,      -NEED_STEP); break;
        case Key::Z: adjustNeed(c, NeedType::CLEANLINESS,  NEED_STEP); break;
        case Key::S: adjustNeed(c, NeedType::CLEANLINESS, -NEED_STEP); break;
        case Key::E: adjustNeed(c, NeedType::HAPPINESS,    NEED_STEP); break;
        case Key::D: adjustNeed(c, NeedType::HAPPINESS,   -NEED_STEP); break;
        case Key::F: setAllNeeds(c, FULL_NEED); break;
        case Key::G: setAllNeeds(c, 2.f);       break;   // mort naturelle après le délai

        // Mort immédiate
        case Key::K: kill(c); break;

        // Évolution forcée
        case Key::Num1: return forceForm(creature, EvolutionQuality::NONE,        clock, evolution);
        case Key::Num2: return forceForm(creature, EvolutionQuality::FAVORABLE,   clock, evolution);
        case Key::Num3: return forceForm(creature, EvolutionQuality::NEUTRAL,     clock, evolution);
        case Key::Num4: return forceForm(creature, EvolutionQuality::UNFAVORABLE, clock, evolution);

        default: break;
    }
    return false;
}