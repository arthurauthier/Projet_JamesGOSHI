#ifndef GAME_HPP
#define GAME_HPP

#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

#include "../core/GameClock.hpp"
#include "../creature/Creature.hpp"
#include "../creature/EvolutionManager.hpp"
#include "../minigames/MiniGame.hpp"
#include "../graphics/Renderer.hpp"
#include "../audio/AudioManager.hpp"
#include "../demo/DemoMode.hpp"

enum class Scene { MAIN, MINIGAME };

class Game {
public:

    Game();
    void run();
    void handleEvents();
    void update(float dt);
    void draw();

private:

    std::string title_;
    Scene currentScene_;
    sf::RenderWindow window_;
    sf::Clock frameClock_;

    EvolutionManager evolution_;
    AudioManager audio_;
    Renderer renderer_;
    GameClock Clock_;
    DemoMode demo_;
    std::unique_ptr<MiniGame> miniGame_;
};

#endif // GAME_HPP