#ifndef GAME_CLOCK_HPP
#define GAME_CLOCK_HPP

#include <SFML/System.hpp>
#include <algorithm>

#pragma once

// Horloge du jeu : mesure le temps "de jeu", qui peut s'écouler
// plus vite (mode démo) ou être mis en pause, contrairement au temps réel.
class GameClock {
public:
    explicit GameClock(float speed = 1.f);

    // Appelée à chaque image avec le temps réel écoulé (en secondes).
    // Avance le temps de jeu et renvoie le temps de jeu écoulé pendant cette image.
    float tick(float realDt);

    void setSpeed(float speed);       // 1 = normal, 10 = dix fois plus vite
    float getSpeed() const;

    void setElapsed(float seconds);   // pour que le mode démo puisse "avancer" le temps
    float getElapsed() const;         // temps de jeu total depuis le début

    void pause();
    void resume();
    bool isPaused() const;

    void reset();

private:
    float elapsed_;   // temps de jeu cumulé, en secondes
    float speed_;     // multiplicateur de vitesse
    bool paused_;
};

#endif // GAME_CLOCK_HPP