#include "Chifoumi.hpp"

#include <algorithm>

namespace {
    constexpr float RESULT_DELAY = 1.5f;   // durée d'affichage du résultat final

    std::string choiceName(Choice c) {
        switch (c) {
            case Choice::ROCK:     return "Pierre";
            case Choice::PAPER:    return "Feuille";
            case Choice::SCISSORS: return "Ciseaux";
        }
        return "";
    }
}

Chifoumi::Chifoumi()
    : rng_(std::random_device{}())
{
    choiceButtons_.emplace_back(Button::NONE, choiceName(Choice::ROCK),     150.f, 300.f, 140.f, 60.f);
    choiceButtons_.emplace_back(Button::NONE, choiceName(Choice::PAPER),    330.f, 300.f, 140.f, 60.f);
    choiceButtons_.emplace_back(Button::NONE, choiceName(Choice::SCISSORS), 510.f, 300.f, 140.f, 60.f);
    layout(windowW_, windowH_);
}

void Chifoumi::setFont(const sf::Font& font) {
    MiniGame::setFont(font);
    for (UiButton& b : choiceButtons_) b.setFont(font);
}

void Chifoumi::setChoiceTexture(Choice choice, const sf::Texture& texture) {
    const std::size_t index = static_cast<std::size_t>(choice);
    if (index < choiceButtons_.size()) choiceButtons_[index].setTexture(texture);
}

void Chifoumi::layout(float windowW, float windowH) {
    MiniGame::layout(windowW, windowH);
    const float btnW = windowW_ * 0.22f;
    const float btnH = windowH_ * 0.13f;
    const float gap = windowW_ * 0.04f;
    const float totalW = 3.f * btnW + 2.f * gap;
    const float startX = (windowW_ - totalW) / 2.f;
    const float y = windowH_ * 0.50f;
    for (std::size_t i = 0; i < choiceButtons_.size(); ++i)
        choiceButtons_[i].setBounds(startX + static_cast<float>(i) * (btnW + gap), y, btnW, btnH);
}

void Chifoumi::handleClick(int x, int y) {
    if (finished_) return;

    for (std::size_t i = 0; i < choiceButtons_.size(); ++i) {
        if (choiceButtons_[i].contains(sf::Vector2i(x, y))) {
            playRound(static_cast<Choice>(i));
            return;
        }
    }
}

void Chifoumi::update(float dt) {
    if (finished_) endTimer_ += dt;
}

bool Chifoumi::isFinished() const {
    return finished_ && endTimer_ >= RESULT_DELAY;
}

bool Chifoumi::hasPlayerWon() const {
    return playerWon_;
}

void Chifoumi::playRound(Choice c) {
    playSound(Sfx::CLICK);

    playerChoice_ = c;
    computerChoice_ = static_cast<Choice>(std::uniform_int_distribution<int>(0, 2)(rng_));
    roundPlayed_ = true;

    const int result = decide(playerChoice_, computerChoice_);
    if (result == 0) {
        resultText_ = "Égalité ! Rejoue.";
        playSound(Sfx::DRAW);
    } else {
        finished_ = true;
        playerWon_ = (result > 0);
        resultText_ = playerWon_ ? "Gagné !" : "Perdu...";
    }
}

int Chifoumi::decide(Choice a, Choice b) const {
    const int ia = static_cast<int>(a);
    const int ib = static_cast<int>(b);
    if (ia == ib) return 0;
    // Pierre(0) bat Ciseaux(2), Feuille(1) bat Pierre(0), Ciseaux(2) bat Feuille(1)
    return ((ia - ib + 3) % 3 == 1) ? 1 : -1;
}

void Chifoumi::draw(sf::RenderTarget& w) const {
    drawCenteredText(w, "Chifoumi", windowW_ * 0.5f, windowH_ * 0.13f,
                     static_cast<unsigned>(std::max(20.f, windowH_ * 0.067f)), sf::Color::White);

    if (!roundPlayed_) {
        drawCenteredText(w, "Choisis : pierre, feuille ou ciseaux", windowW_ * 0.5f, windowH_ * 0.28f,
                         static_cast<unsigned>(std::max(12.f, windowH_ * 0.037f)), sf::Color::White);
    } else {
        drawCenteredText(w, "Toi : " + choiceName(playerChoice_) + "   -   Ordi : " + choiceName(computerChoice_),
                         windowW_ * 0.5f, windowH_ * 0.36f,
                         static_cast<unsigned>(std::max(14.f, windowH_ * 0.043f)), sf::Color::White);
        const sf::Color color = finished_ ? (playerWon_ ? sf::Color(120, 255, 120) : sf::Color(255, 120, 120))
                                          : sf::Color::White;
        drawCenteredText(w, resultText_, windowW_ * 0.5f, windowH_ * 0.72f,
                         static_cast<unsigned>(std::max(18.f, windowH_ * 0.057f)), color);
    }

    for (const UiButton& b : choiceButtons_) b.draw(w);
}
