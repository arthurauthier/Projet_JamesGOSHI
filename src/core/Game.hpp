#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

#include "GameClock.hpp"
#include "Creature.hpp"
#include "EvolutionManager.hpp"
#include "MiniGame.hpp"
#include "Renderer.hpp"
#include "AudioManager.hpp"
#include "DemoMode.hpp"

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