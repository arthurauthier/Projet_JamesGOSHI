#include "NeedBar.hpp"

#include <algorithm>

#include "Utf8.hpp"

namespace {
    constexpr float BAR_WIDTH  = 200.f;
    constexpr float BAR_HEIGHT = 20.f;
    constexpr float LABEL_GAP  = 90.f;   // espace réservé au libellé, à gauche
}

NeedBar::NeedBar(const std::string& label, NeedType type)
    : label_(label), type_(type)
{
    back_.setSize(sf::Vector2f(BAR_WIDTH, BAR_HEIGHT));
    back_.setFillColor(sf::Color(60, 60, 60));
    back_.setOutlineColor(sf::Color::Black);
    back_.setOutlineThickness(2.f);

    text_.setString(utf8(label_));
    text_.setCharacterSize(16);
    text_.setFillColor(sf::Color::White);
    text_.setOutlineColor(sf::Color::Black);
    text_.setOutlineThickness(1.f);

    setRatio(1.f);
}

void NeedBar::setFont(const sf::Font& font) {
    text_.setFont(font);
}

void NeedBar::setRatio(float r) {
    r = std::clamp(r, 0.f, 1.f);
    fill_.setSize(sf::Vector2f(BAR_WIDTH * r, BAR_HEIGHT));

    if (r > 0.5f)       fill_.setFillColor(sf::Color(80, 200, 100));
    else if (r > 0.25f) fill_.setFillColor(sf::Color(240, 170, 50));
    else                fill_.setFillColor(sf::Color(220, 70, 70));
}

void NeedBar::setPosition(float x, float y) {
    back_.setPosition(x, y);
    fill_.setPosition(x, y);
    text_.setPosition(x - LABEL_GAP, y - 1.f);
}

NeedType NeedBar::getType() const {
    return type_;
}

void NeedBar::draw(sf::RenderTarget& w) const {
    w.draw(back_);
    w.draw(fill_);
    w.draw(text_);
}
