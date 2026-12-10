#ifndef CHIFOUMI_HPP
#define CHIFOUMI_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <random>
#include <string>
#include <vector>

#include "../graphics/UiButton.hpp"
#include "Choice.hpp"
#include "MiniGame.hpp"

// Pierre-feuille-ciseaux contre l'ordinateur. Une égalité fait rejouer.
class Chifoumi : public MiniGame {
public:
    Chifoumi();

    void handleClick(int x, int y) override;
    void update(float dt) override;
    bool isFinished() const override;
    bool hasPlayerWon() const override;
    void draw(sf::RenderTarget& w) const override;
    void layout(float windowW, float windowH) override;
    void setFont(const sf::Font& font) override;
    void setChoiceTexture(Choice choice, const sf::Texture& texture);

private:
    void playRound(Choice c);
    int decide(Choice a, Choice b) const;   // 1 : a gagne, -1 : b gagne, 0 : égalité

    Choice playerChoice_ = Choice::ROCK;
    Choice computerChoice_ = Choice::ROCK;
    bool roundPlayed_ = false;
    std::vector<UiButton> choiceButtons_;   // dans l'ordre de l'énumération Choice
    std::string resultText_;
    bool finished_ = false;
    bool playerWon_ = false;
    float endTimer_ = 0.f;                  // laisse le résultat affiché un instant
    std::mt19937 rng_;
};

#endif // CHIFOUMI_HPP
