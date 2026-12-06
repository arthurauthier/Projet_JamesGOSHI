#include "GameClock.hpp"
#include <algorithm>

GameClock::GameClock(float speed)
    : elapsed_(0.f), speed_(std::max(0.f, speed)), paused_(false)
{
}

float GameClock::tick(float realDt) {
    if (paused_) return 0.f;

    float gameDt = std::max(0.f, realDt) * speed_;   // temps réel -> temps de jeu (jamais négatif)
    elapsed_ += gameDt;
    return gameDt;
}

void GameClock::setSpeed(float speed) {
    speed_ = std::max(0.f, speed);    // pas de vitesse négative
}

float GameClock::getSpeed() const {
    return speed_;
}

void GameClock::setElapsed(float seconds) {
    elapsed_ = std::max(0.f, seconds);
}

float GameClock::getElapsed() const {
    return elapsed_;
}

void GameClock::pause()  { paused_ = true; }
void GameClock::resume() { paused_ = false; }

bool GameClock::isPaused() const {
    return paused_;
}

void GameClock::reset() {
    elapsed_ = 0.f;
    paused_ = false;
}
