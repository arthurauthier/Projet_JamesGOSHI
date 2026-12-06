#include "Chifoumi.hpp"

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
}

void Chifoumi::setFont(const sf::Font& font) {
    MiniGame::setFont(font);
    for (UiButton& b : choiceButtons_) b.setFont(font);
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
    drawCenteredText(w, "Chifoumi", 400.f, 80.f, 40, sf::Color::White);

    if (!roundPlayed_) {
        drawCenteredText(w, "Choisis : pierre, feuille ou ciseaux", 400.f, 170.f, 22, sf::Color::White);
    } else {
        drawCenteredText(w, "Toi : " + choiceName(playerChoice_) + "   -   Ordi : " + choiceName(computerChoice_),
                         400.f, 220.f, 26, sf::Color::White);
        const sf::Color color = finished_ ? (playerWon_ ? sf::Color(120, 255, 120) : sf::Color(255, 120, 120))
                                          : sf::Color::White;
        drawCenteredText(w, resultText_, 400.f, 430.f, 34, color);
    }

    for (const UiButton& b : choiceButtons_) b.draw(w);
}
