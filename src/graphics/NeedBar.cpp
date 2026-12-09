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
    setPosition(110.f, 25.f);
}

void NeedBar::setFont(const sf::Font& font) {
    text_.setFont(font);
}

void NeedBar::setRatio(float r) {
    ratio_ = std::clamp(r, 0.f, 1.f);
    fill_.setSize(sf::Vector2f(width_ * ratio_, height_));

    if (ratio_ > 0.5f)       fill_.setFillColor(sf::Color(80, 200, 100));
    else if (ratio_ > 0.25f) fill_.setFillColor(sf::Color(240, 170, 50));
    else                     fill_.setFillColor(sf::Color(220, 70, 70));
}

void NeedBar::setPosition(float x, float y) {
    setLayout(x, y, width_, height_, labelGap_, text_.getCharacterSize());
}

void NeedBar::setLayout(float x, float y, float width, float height, float labelGap, unsigned charSize) {
    width_ = width;
    height_ = height;
    labelGap_ = labelGap;

    back_.setSize(sf::Vector2f(width_, height_));
    back_.setPosition(x, y);
    fill_.setPosition(x, y);
    setRatio(ratio_);

    text_.setCharacterSize(charSize);
    text_.setPosition(x - labelGap_, y - height_ * 0.05f);
}

NeedType NeedBar::getType() const {
    return type_;
}

void NeedBar::draw(sf::RenderTarget& w) const {
    // Les libellés (Faim/Propreté/Humeur) sont portés par l'image need.png.
    w.draw(back_);
    w.draw(fill_);
}
