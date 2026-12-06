#include "ButtonPanel.hpp"

namespace {
    constexpr float BUTTON_W = 170.f;
    constexpr float BUTTON_H = 50.f;
    constexpr float FIRST_X  = 30.f;
    constexpr float SPACING  = 190.f;
    constexpr float BUTTON_Y = 520.f;
}

ButtonPanel::ButtonPanel() {
    buttons_.emplace_back(Button::FEED,  "Nourrir",  FIRST_X + 0 * SPACING, BUTTON_Y, BUTTON_W, BUTTON_H);
    buttons_.emplace_back(Button::CLEAN, "Nettoyer", FIRST_X + 1 * SPACING, BUTTON_Y, BUTTON_W, BUTTON_H);
    buttons_.emplace_back(Button::PLAY,  "Jouer",    FIRST_X + 2 * SPACING, BUTTON_Y, BUTTON_W, BUTTON_H);
    buttons_.emplace_back(Button::DEMO,  "Démo",     FIRST_X + 3 * SPACING, BUTTON_Y, BUTTON_W, BUTTON_H);
}

void ButtonPanel::setFont(const sf::Font& font) {
    for (UiButton& b : buttons_) b.setFont(font);
}

void ButtonPanel::setEnabled(Button type, bool enabled) {
    for (UiButton& b : buttons_)
        if (b.getType() == type) b.setEnabled(enabled);
}

Button ButtonPanel::buttonAt(const sf::Vector2i& pos) const {
    for (const UiButton& b : buttons_)
        if (b.isEnabled() && b.contains(pos)) return b.getType();
    return Button::NONE;
}

void ButtonPanel::draw(sf::RenderTarget& w) const {
    for (const UiButton& b : buttons_) b.draw(w);
}
