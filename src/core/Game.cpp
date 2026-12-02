#include "Game.hpp"
<<<<<<< HEAD
#include "../minigames/Chifoumi.hpp"
=======
#include "src/minigames/Chifoumi.hpp"
>>>>>>> main
#include <iostream>

Game::Game() 
    : title_("Mon jeu SFML"), 
      currentScene_(Scene::MAIN), 
      window_(sf::VideoMode(800, 600), title_),
      creature_("Jamesgoshi") 
{
    window_.setFramerateLimit(60);

    if (!audio_.load("assets/sounds")) {
        std::cerr << "Erreur lors du chargement des sons.\n";
    }
    audio_.startMusic();
}

void Game::run() {
    while (window_.isOpen()) {
        float dt = frameClock_.restart().asSeconds();
        handleEvents();
        update(dt);
        draw();
    }
}

void Game::handleEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }
        
        if (event.type == sf::Event::MouseButtonPressed && 
            event.mouseButton.button == sf::Mouse::Left) {

            sf::Vector2i pos(event.mouseButton.x, event.mouseButton.y);
            
            if (currentScene_ == Scene::MINIGAME && miniGame_) {
                miniGame_->handleClick(pos.x, pos.y);
                audio_.play(Sfx::CLICK);
                continue;
            }

            switch (renderer_.buttonAt(pos)) {
                case Button::FEED:
                    creature_.feed();
                    audio_.play(Sfx::FEED);
                    break;

                case Button::CLEAN:
                    creature_.clean();
                    audio_.play(Sfx::CLEAN);
                    break;  

                case Button::PLAY:
                    currentScene_ = Scene::MINIGAME;
                    miniGame_ = std::make_unique<Chifoumi>(audio_);
                    audio_.play(Sfx::PLAY);
                    break;  
                
                case Button::DEMO:
                    demo_.toggle();
                    audio_.playDemo(demo_.isActive());
                    break;

                case Button::NONE:
                default:
                    break;
            }
        }
    }
}

void Game::update(float dt) {

    if (demo_.isActive()) {
        demo_.accelerateTime(clock_);
    }
    float gameDt = dt * clock_.getSpeed();
    clock_.tick(dt);

    CreaturState Before = creature_.getState();
    creature_.update(gameDt);
    CreaturState After = creature_.getState();

    if (after != before) {
        if (after == CreatureState::HUNGRY || after == CreatureState::DIRTY ||
            after == CreatureSState::SICK || after == CreatureState::DYING) {
            audio_.play(Sfx::ALERT);
        } 
        else if (after == CreatureState::HAPPY) {
            audio_.play(Sfx::HAPPY);
        }
    }

    EvolutionStage oldStage = creature_.getStage();
    evolution_.checkEvolution(creature_, clock_);
    EvolutionStage newStage = creature_.getStage();
    if (newStage != oldStage) {
        audio_.playEvolution(newStage);
    }

    if (currentScene_ == Scene::MINIGAME && miniGame_ && miniGame_->isFinished()) {
        bool won = miniGame_->hasPlayerWon();
        creature_.play(won);
        audio_.playGameResult(won);

        miniGame_.reset();
        currentScene_ = Scene::MAIN;
    }
}

void Game::draw() {
    window_.clear();
    renderer_.drawBackground(window_);

    if (currentScene_ == Scene::MINIGAME && miniGame_) {
        miniGame_->draw(window_);
    } else {
        renderer_.drawCreature(window_, creature_);
        renderer_.drawHUD(window_, creature_);
    }
    
    window_.display();
}
