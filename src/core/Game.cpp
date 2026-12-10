#include "Game.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

#include "../creature/forms/BabyCreature.hpp"
#include "../minigames/Chifoumi.hpp"
#include "../minigames/DoomMiniGame.hpp"
#include "../minigames/Morpion.hpp"

namespace {
    constexpr float LAST_CHANCE_DURATION = 3.f;
}

Game::Game()
    : title_("JAMESgoshi"),
      currentScene_(Scene::MAIN),
      window_(sf::VideoMode(800, 600), title_),
      creature_(std::make_unique<BabyCreature>("James"))
{
    window_.setFramerateLimit(60);

    if (!renderer_.loadResources("assets")) {
        std::cerr << "Des images ou la police manquent : formes de remplacement utilisées.\n";
    }
    if (!audio_.load("assets/sounds")) {
        std::cerr << "Erreur lors du chargement des sons.\n";
    }
    audio_.startMusic();
    renderer_.onWindowResized(window_.getSize().x, window_.getSize().y);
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
    lastChanceElapsed_ = 0.f;
    lastChanceActive_ = false;
    instantKillPending_ = false;
    currentScene_ = Scene::MAIN;
    renderer_.showMessage("Nouvelle partie !");
}

void Game::handleEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }

        if (event.type == sf::Event::Resized) {
            window_.setView(sf::View(sf::FloatRect(0.f, 0.f,
                                                   static_cast<float>(event.size.width),
                                                   static_cast<float>(event.size.height))));
            renderer_.onWindowResized(event.size.width, event.size.height);
            if (miniGame_) miniGame_->layout(event.size.width, event.size.height);
            continue;
        }

        if (event.type == sf::Event::KeyReleased &&
            currentScene_ == Scene::MINIGAME && miniGame_ && miniGame_->handlesKeyboard()) {
            miniGame_->handleKeyReleased(event.key.code);
            continue;
        }

        // ----- Clavier : recommencer + touches de démo -----
        if (event.type == sf::Event::KeyPressed) {
            if (currentScene_ == Scene::MINIGAME && miniGame_ && miniGame_->handlesKeyboard()) {
                miniGame_->handleKeyPressed(event.key.code);
                continue;
            }

            if (event.key.code == sf::Keyboard::Escape) {
                if (currentScene_ == Scene::DEMO_HELP) {
                    currentScene_ = Scene::MAIN;
                    renderer_.setDemoHelpMode(false);
                } else {
                    window_.close();
                }
                continue;
            }

            if (currentScene_ == Scene::GAME_OVER && event.key.code == sf::Keyboard::R) {
                restart();
                continue;
            }

            if (demo_.isActive() && event.key.code == sf::Keyboard::K) {
                instantKillPending_ = true;
            }

            const bool demoWasActive = demo_.isActive();
            const bool replaced = demo_.handleKey(event.key.code, clock_, creature_, evolution_);

            if (demo_.isActive() != demoWasActive) {
                audio_.playDemo(demo_.isActive());          // F1
                renderer_.setDemoActive(demo_.isActive());
                if (!demo_.isActive() && currentScene_ == Scene::DEMO_HELP) {
                    currentScene_ = Scene::MAIN;
                    renderer_.setDemoHelpMode(false);
                }
            }
            if (replaced) {                                  // touches 1 à 5
                if (creature_->getQuality() != EvolutionQuality::NONE) {
                    audio_.playEvolution(creature_->getQuality());
                }
                if (currentScene_ == Scene::GAME_OVER) {
                    currentScene_ = Scene::MAIN;             // retour bébé = nouvelle partie
                    lastChanceElapsed_ = 0.f;
                    lastChanceActive_ = false;
                    instantKillPending_ = false;
                }
            }
            continue;
        }

        // ----- Souris -----
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {

            if (currentScene_ == Scene::GAME_OVER) continue;

            const sf::Vector2i pixelPos(event.mouseButton.x, event.mouseButton.y);
            const sf::Vector2i pos = static_cast<sf::Vector2i>(window_.mapPixelToCoords(pixelPos));

            if (currentScene_ == Scene::MINIGAME && miniGame_) {
                miniGame_->handleClick(pos.x, pos.y);       // le mini-jeu joue ses propres sons
                continue;
            }

            switch (renderer_.buttonAt(pos)) {
                case Button::FEED:
                    creature_->feed();
                    audio_.play(Sfx::FEED);
                    renderer_.playAnimation(AnimationType::EATING);
                    break;

                case Button::CLEAN:
                    creature_->clean();
                    audio_.play(Sfx::CLEAN);
                    renderer_.playAnimation(AnimationType::WASHING);
                    break;

                case Button::PLAY:
                    renderer_.setDoomAvailable(
                        creature_->getStage() == EvolutionStage::ADULT &&
                        creature_->getQuality() == EvolutionQuality::UNFAVORABLE);
                    renderer_.setGameChoiceMode(true);
                    currentScene_ = Scene::GAME_SELECT;
                    break;

                case Button::CHIFOUMI: {
                    auto chifoumi = std::make_unique<Chifoumi>();
                    chifoumi->setFont(renderer_.getFont());
                    chifoumi->layout(window_.getSize().x, window_.getSize().y);
                    if (renderer_.hasTexture("btn_stone"))   chifoumi->setChoiceTexture(Choice::ROCK, renderer_.getTexture("btn_stone"));
                    if (renderer_.hasTexture("btn_papier"))  chifoumi->setChoiceTexture(Choice::PAPER, renderer_.getTexture("btn_papier"));
                    if (renderer_.hasTexture("btn_ciseaux")) chifoumi->setChoiceTexture(Choice::SCISSORS, renderer_.getTexture("btn_ciseaux"));
                    miniGame_ = std::move(chifoumi);
                    miniGame_->setSoundCallback([this](Sfx s) { audio_.play(s); });
                    currentScene_ = Scene::MINIGAME;
                    renderer_.setGameChoiceMode(false);
                    renderer_.setDoomAvailable(false);
                    audio_.play(Sfx::PLAY);
                    break;
                }

                case Button::MORPION:
                    miniGame_ = std::make_unique<Morpion>();
                    miniGame_->setFont(renderer_.getFont());
                    miniGame_->layout(window_.getSize().x, window_.getSize().y);
                    miniGame_->setSoundCallback([this](Sfx s) { audio_.play(s); });
                    currentScene_ = Scene::MINIGAME;
                    renderer_.setGameChoiceMode(false);
                    renderer_.setDoomAvailable(false);
                    audio_.play(Sfx::PLAY);
                    break;

                case Button::BACK:
                    if (currentScene_ == Scene::DEMO_HELP) {
                        currentScene_ = Scene::MAIN;
                        renderer_.setDemoHelpMode(false);
                    } else {
                        currentScene_ = Scene::MAIN;
                        renderer_.setGameChoiceMode(false);
                        renderer_.setDoomAvailable(false);
                    }
                    break;

                case Button::DEMO:
                    demo_.toggle();
                    audio_.playDemo(demo_.isActive());
                    renderer_.setDemoActive(demo_.isActive());
                    break;

                case Button::SHORTCUTS:
                    if (demo_.isActive()) {
                        currentScene_ = Scene::DEMO_HELP;
                        renderer_.setDemoHelpMode(true);
                    }
                    break;

                case Button::DOOM: {
                    auto doom = std::make_unique<DoomMiniGame>();
                    doom->setFont(renderer_.getFont());
                    if (doom->isReady()) {
                        miniGame_ = std::move(doom);
                        miniGame_->layout(window_.getSize().x, window_.getSize().y);
                        currentScene_ = Scene::MINIGAME;
                        renderer_.setGameChoiceMode(false);
                        renderer_.setDoomAvailable(false);
                    } else {
                        currentScene_ = Scene::MAIN;
                        renderer_.setGameChoiceMode(false);
                        renderer_.setDoomAvailable(false);
                        renderer_.showMessage("Doom indisponible : données Freedoom introuvables.");
                    }
                    break;
                }

                case Button::NONE:
                default:
                    break;
            }
        }
    }
}

void Game::update(float realDt) {
    if (currentScene_ == Scene::GAME_OVER) {
        return;                                  // plus rien ne vit
    }

    // 1. Temps de jeu (accéléré par la démo, nul en pause)
    const float gameDt = clock_.tick(realDt);

    // 2. En mode démo ou pendant un mini-jeu, les besoins ne décroissent pas.
    const auto before = creature_->getStates();
    const bool pauseNeeds = demo_.isActive() || currentScene_ == Scene::MINIGAME;
    creature_->update(pauseNeeds ? 0.f : gameDt);
    const auto after = creature_->getStates();

    // Sons d'alerte : seulement quand un état vient d'apparaître
    auto appeared = [&](CreatureState s) { return after.count(s) && !before.count(s); };

    if (appeared(CreatureState::HUNGRY) || appeared(CreatureState::DIRTY) ||
        appeared(CreatureState::SICK)   || appeared(CreatureState::DYING)) {
        audio_.play(Sfx::ALERT);
    } else if (appeared(CreatureState::HAPPY)) {
        audio_.play(Sfx::HAPPY);
    }

    // 3. Évolution
    if (auto next = evolution_.checkEvolution(*creature_, clock_)) {
        audio_.playEvolution(next->getQuality());   // avant le move : après, next est vide
        creature_ = std::move(next);                // l'ancienne créature est détruite ici
    }

    // 4. Dernière chance : trois secondes réelles pour remonter un besoin.
    if (creature_->hasState(CreatureState::DYING)) {
        if (instantKillPending_) {
            lastChanceElapsed_ = LAST_CHANCE_DURATION;
        } else if (!lastChanceActive_) {
            lastChanceActive_ = true;
            lastChanceElapsed_ = 0.f;
            renderer_.showMessage("Derniere chance ! Remonte au moins un besoin !");
        } else {
            lastChanceElapsed_ += realDt;
        }

        if (lastChanceElapsed_ >= LAST_CHANCE_DURATION) {
            currentScene_ = Scene::GAME_OVER;
            miniGame_.reset();
            audio_.playGameResult(false);
            renderer_.showMessage("Perdu ! Appuie sur R pour recommencer");
            instantKillPending_ = false;
            return;
        }
    } else if (lastChanceActive_) {
        lastChanceActive_ = false;
        lastChanceElapsed_ = 0.f;
        renderer_.showMessage("Tu as sauve ta creature !");
    }
    instantKillPending_ = false;

    // 5. Mini-jeu (temps réel : il ne s'accélère pas avec la démo)
    if (currentScene_ == Scene::MINIGAME && miniGame_) {
        miniGame_->update(realDt);

        if (miniGame_->isFinished()) {
            if (miniGame_->affectsCreatureOnFinish()) {
                const bool won = miniGame_->hasPlayerWon();
                creature_->play(won);
                audio_.playGameResult(won);
                renderer_.playAnimation(won ? AnimationType::PLAYING : AnimationType::SAD);
                renderer_.showMessage(won ? "Bravo, on a gagné !" : "Dommage...");
            } else {
                renderer_.showMessage("Retour du mini-jeu.");
            }

            miniGame_.reset();
            currentScene_ = Scene::MAIN;
            renderer_.setGameChoiceMode(false);
            renderer_.setDoomAvailable(false);
        }
    }

    // 6. Animations et affichage
    renderer_.update(realDt, *creature_);
}

void Game::draw() {
    window_.clear();
    const bool minigameOwnsBackground = currentScene_ == Scene::MINIGAME &&
                                       miniGame_ && miniGame_->drawsOwnBackground();
    if (!minigameOwnsBackground) renderer_.drawBackground(window_);

    if (currentScene_ == Scene::DEMO_HELP) {
        renderer_.drawDemoHelp(window_);
    } else if (currentScene_ == Scene::MINIGAME && miniGame_) {
        miniGame_->draw(window_);
    } else if (currentScene_ == Scene::GAME_SELECT) {
        renderer_.drawGameSelection(window_);
    } else {
        renderer_.drawCreature(window_, *creature_);
        renderer_.drawHUD(window_, *creature_);
        if (currentScene_ == Scene::MAIN) {
            renderer_.drawButtons(window_);
        }
    }

    window_.display();
}
