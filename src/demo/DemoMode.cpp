#include "DemoMode.hpp"
#include "../core/GameClock.hpp"
#include "../creature/Creature.hpp"
#include <algorithm>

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
    if (active_) {
        accelerateTime(clock);
    }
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
    Need& need = c.getNeed(type);
    need.setValue(need.getValue() + delta);
}

void DemoMode::handleKey(sf::Keyboard::Key k, GameClock& clock, Creature& c) {
    using Key = sf::Keyboard::Key;

    if (k == Key::F1) {
        toggle();
        accelerateTime(clock);        // remet la vitesse normale si on désactive
        return;
    }
    if (!active_) return;

    switch (k) {
        // Vitesse du temps
        case Key::Up:    setTimeSpeed(clock, timeSpeed_ * 2.f); break;
        case Key::Down:  setTimeSpeed(clock, timeSpeed_ / 2.f); break;

        // Sauts dans le temps
        case Key::Right: addToTime(clock,  TIME_STEP); break;
        case Key::Left:  addToTime(clock, -TIME_STEP); break;

        // Besoins : Q/A faim, W/S propreté, E/D bonheur (haut = +, bas = -)
        case Key::A: adjustNeed(c, NeedType::HUNGER,       NEED_STEP); break;
        case Key::Q: adjustNeed(c, NeedType::HUNGER,      -NEED_STEP); break;
        case Key::Z: adjustNeed(c, NeedType::CLEANLINESS,  NEED_STEP); break;
        case Key::S: adjustNeed(c, NeedType::CLEANLINESS, -NEED_STEP); break;
        case Key::E: adjustNeed(c, NeedType::HAPPINESS,    NEED_STEP); break;
        case Key::D: adjustNeed(c, NeedType::HAPPINESS,   -NEED_STEP); break;

        default: break;
    }
}