#ifndef GAME_HPP
#define GAME_HPP

#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

<<<<<<< HEAD
#include "../core/GameClock.hpp"
#include "../creature/Creature.hpp"
#include "../creature/EvolutionManager.hpp"
#include "../minigames/MiniGame.hpp"
#include "../graphics/Renderer.hpp"
#include "../audio/AudioManager.hpp"
#include "../demo/DemoMode.hpp"
=======
#include "src/core/GameClock.hpp"
#include "src/creature/Creature.hpp"
#include "src/creature/EvolutionManager.hpp"
#include "src/minigames/MiniGame.hpp"
#include "src/graphics/Renderer.hpp"
#include "src/audio/AudioManager.hpp"
#include "src/demo/DemoMode.hpp"
>>>>>>> main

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
<<<<<<< HEAD

#endif // GAME_HPP
=======
#endif 
>>>>>>> main
