#ifndef DEMO_MODE_HPP
#define DEMO_MODE_HPP

#pragma once

#include <SFML/Window/Keyboard.hpp>

class GameClock;
class Creature;
enum class NeedType;   // à retirer si NeedType n'est pas un "enum class"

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

    // Raccourcis clavier (ignorés si le mode démo est inactif, sauf F1).
    void handleKey(sf::Keyboard::Key k, GameClock& clock, Creature& c);

private:
    static constexpr float NORMAL_SPEED   = 1.f;
    static constexpr float DEFAULT_SPEED  = 60.f;     // 1 s réelle = 1 min de jeu
    static constexpr float MAX_SPEED      = 3600.f;
    static constexpr float TIME_STEP      = 60.f;     // saut de temps (secondes de jeu)
    static constexpr float NEED_STEP      = 20.f;     // variation d'un besoin

    bool  active_;
    float timeSpeed_;
};

#endif // DEMO_MODE_HPP