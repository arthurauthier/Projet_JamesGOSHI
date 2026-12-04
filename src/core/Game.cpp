#include "Game.hpp"
#include "minigames/Chifoumi.hpp"
#include "creature/forms/BabyCreature.hpp"
#include <algorithm>
#include <iostream>

Game::Game()
    : title_("Mon jeu SFML"),
      currentScene_(Scene::MAIN),
      window_(sf::VideoMode(800, 600), title_),
      creature_(std::make_unique<BabyCreature>("Jamesgoshi"))
{
    window_.setFramerateLimit(60);

    if (!audio_.load("assets/sounds")) {
        std::cerr << "Erreur lors du chargement des sons.\n";
    }
    audio_.startMusic();
}

void Game::run() {
    while (window_.isOpen()) {
        float realDt = frameClock_.restart().asSeconds();
        realDt = std::min(realDt, 0.1f);   // évite un énorme saut si la fenêtre est figée

        handleEvents();
        update(realDt);
        draw();
    }
}

void Game::restart() {
    creature_ = std::make_unique<BabyCreature>(creature_->getName());
    clock_.reset();
    miniGame_.reset();
    currentScene_ = Scene::MAIN;
}

void Game::handleEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }

        // ----- Clavier : recommencer + touches de démo -----
        if (event.type == sf::Event::KeyPressed) {
            if (currentScene_ == Scene::GAME_OVER && event.key.code == sf::Keyboard::R) {
                restart();
                continue;
            }

            const bool demoWasActive = demo_.isActive();
            const bool replaced = demo_.handleKey(event.key.code, clock_, creature_, evolution_);

            if (demo_.isActive() != demoWasActive) {
                audio_.playDemo(demo_.isActive());          // F1
            }
            if (replaced) {                                  // touches 1 à 4
                if (creature_->getQuality() != EvolutionQuality::NONE) {
                    audio_.playEvolution(creature_->getQuality());
                }
                if (currentScene_ == Scene::GAME_OVER) {
                    currentScene_ = Scene::MAIN;             // retour bébé = nouvelle partie
                }
            }
            continue;
        }

        // ----- Souris -----
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {

            if (currentScene_ == Scene::GAME_OVER) continue;

            sf::Vector2i pos(event.mouseButton.x, event.mouseButton.y);

            if (currentScene_ == Scene::MINIGAME && miniGame_) {
                miniGame_->handleClick(pos.x, pos.y);
                audio_.play(Sfx::CLICK);
                continue;
            }

            switch (renderer_.buttonAt(pos)) {
                case Button::FEED:
                    creature_->feed();
                    audio_.play(Sfx::FEED);
                    break;

                case Button::CLEAN:
                    creature_->clean();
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

void Game::update(float realDt) {
    // La vitesse de l'horloge suit la démo à chaque frame :
    // vitesse de démo si elle est active, vitesse normale (1) sinon.
    demo_.accelerateTime(clock_);

    if (currentScene_ == Scene::GAME_OVER) {
        return;                                  // plus rien ne vit
    }

    // 1. Temps de jeu (accéléré par la démo, nul en pause)
    const float gameDt = clock_.tick(realDt);

    // 2. La créature vit
    const auto before = creature_->getStates();
    creature_->update(gameDt);
    const auto after = creature_->getStates();

    // Sons d'alerte : seulement quand un état vient d'apparaître
    auto appeared = [&](CreatureState s) { return after.count(s) && !before.count(s); };

    if (appeared(CreatureState::HUNGRY) || appeared(CreatureState::DIRTY) ||
        appeared(CreatureState::SICK)   || appeared(CreatureState::DYING)) {
        audio_.play(Sfx::ALERT);
    } else if (appeared(CreatureState::HAPPY)) {
        audio_.play(Sfx::HAPPY);
    }

    // 3. Évolution éventuelle
    if (auto next = evolution_.checkEvolution(*creature_, clock_)) {
        creature_ = std::move(next);             // l'ancienne créature est détruite ici
        audio_.playEvolution(creature_->getQuality());
    }

    // 4. Défaite
    if (creature_->isDead()) {
        currentScene_ = Scene::GAME_OVER;
        miniGame_.reset();
        audio_.playGameResult(false);
        renderer_.showMessage("Perdu ! Appuie sur R pour recommencer");
        return;
    }

    // 5. Mini-jeu (temps réel : il ne s'accélère pas avec la démo)
    if (currentScene_ == Scene::MINIGAME && miniGame_) {
        miniGame_->update(realDt);

        if (miniGame_->isFinished()) {
            const bool won = miniGame_->hasPlayerWon();
            creature_->play(won);
            audio_.playGameResult(won);

            miniGame_.reset();
            currentScene_ = Scene::MAIN;
        }
    }

    // 6. Animations et affichage
    renderer_.update(realDt, *creature_);
}

void Game::draw() {
    window_.clear();
    renderer_.drawBackground(window_);

    if (currentScene_ == Scene::MINIGAME && miniGame_) {
        miniGame_->draw(window_);
    } else {
        renderer_.drawCreature(window_, *creature_);
        renderer_.drawHUD(window_, *creature_);
    }

    window_.display();
}