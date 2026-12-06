#ifndef GAME_HPP
#define GAME_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>

#include "../audio/AudioManager.hpp"
#include "../creature/Creature.hpp"
#include "../demo/DemoMode.hpp"
#include "../graphics/Renderer.hpp"
#include "../minigames/MiniGame.hpp"
#include "../creature/EvolutionManager.hpp"
#include "GameClock.hpp"
#include "Scene.hpp"

class Game {
public:
    Game();
    void run();
    void handleEvents();
    void update(float dt);
    void draw();

private:
    void restart();

    std::string title_;
    Scene currentScene_;
    sf::RenderWindow window_;
    sf::Clock frameClock_;
    std::unique_ptr<Creature> creature_;
    GameClock clock_;
    EvolutionManager evolution_;
    Renderer renderer_;
    AudioManager audio_;
    DemoMode demo_;
    std::unique_ptr<MiniGame> miniGame_;
    float lastChanceElapsed_ = 0.f;
    bool lastChanceActive_ = false;
    bool instantKillPending_ = false;
};

#endif // GAME_HPP
