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

// Mode démo : permet d'accélérer le temps et de modifier les besoins
// à la volée pour montrer toutes les évolutions pendant la soutenance.
class DemoMode {
public:
    DemoMode();

    void toggle();                    // active / désactive le mode démo
    bool isActive() const;

    // Applique la vitesse de démo à l'horloge (ou la vitesse normale si inactif).
    void accelerateTime(GameClock& clock) const;
    void setTimeSpeed(GameClock& clock, float factor);

    void setTime(GameClock& clock, float seconds);
    void addToTime(GameClock& clock, float seconds);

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
    static constexpr float NORMAL_SPEED   = 1.f;
    static constexpr float DEFAULT_SPEED  = 60.f;     // 1 s réelle = 1 min de jeu
    static constexpr float MAX_SPEED      = 3600.f;
    static constexpr float TIME_STEP      = 60.f;     // saut de temps (secondes de jeu)
    static constexpr float NEED_STEP      = 20.f;     // variation d'un besoin
    static constexpr float FULL_NEED      = 100.f;    // besoins au maximum

    bool  active_;
    float timeSpeed_;
};

#endif // DEMO_MODE_HPP