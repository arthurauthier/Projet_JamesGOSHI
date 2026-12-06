#ifndef DEMO_MODE_HPP
#define DEMO_MODE_HPP

#pragma once

#include <SFML/Window/Keyboard.hpp>
#include <memory>

#include "../creature/EvolutionQuality.hpp"
#include "../creature/NeedType.hpp"

class GameClock;
class Creature;
class EvolutionManager;

// Mode démo : permet de modifier manuellement les besoins pour montrer
// les différents états et évolutions pendant la soutenance.
class DemoMode {
public:
    DemoMode();

    void toggle();                    // active / désactive le mode démo
    bool isActive() const;

    void setNeed(Creature& c, NeedType type, float value);
    void adjustNeed(Creature& c, NeedType type, float delta);
    void setAllNeeds(Creature& c, float value);
    void kill(Creature& c);           // met tous les besoins à 0

    // Remplace la créature par la forme demandée.
    // EvolutionQuality::NONE = retour au stade bébé. Renvoie true si la créature a été remplacée.
    bool forceForm(std::unique_ptr<Creature>& creature, EvolutionQuality target,
                   GameClock& clock, const EvolutionManager& evolution);

    // Raccourcis clavier (ignorés si le mode démo est inactif, sauf F1).
    // Renvoie true si la créature a été remplacée par une autre.
    bool handleKey(sf::Keyboard::Key k, GameClock& clock,
                   std::unique_ptr<Creature>& creature,
                   const EvolutionManager& evolution);

private:
    static constexpr float NEED_STEP      = 20.f;     // variation d'un besoin
    static constexpr float FULL_NEED      = 100.f;    // besoins au maximum

    bool active_;
};

#endif // DEMO_MODE_HPP
