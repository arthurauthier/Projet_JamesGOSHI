#include "ButtonPanel.hpp"

namespace {
    constexpr float MAIN_BUTTON_W = 170.f;
    constexpr float BUTTON_H = 90.f;
    constexpr float MAIN_FIRST_X = 30.f;
    constexpr float MAIN_SPACING = 190.f;
    constexpr float BUTTON_Y = 520.f;
    constexpr float CHOICE_BUTTON_W = 160.f;
}

ButtonPanel::ButtonPanel()
    : shortcutsButton_(Button::SHORTCUTS, "Raccourcis", 600.f, 420.f, 170.f, 90.f),
      doomButton_(Button::DOOM, "Doom", 320.f, 395.f, CHOICE_BUTTON_W, BUTTON_H)
{
    mainButtons_.emplace_back(Button::FEED,  "Nourrir", MAIN_FIRST_X + 0 * MAIN_SPACING, BUTTON_Y, MAIN_BUTTON_W, BUTTON_H);
    mainButtons_.emplace_back(Button::CLEAN, "Nettoyer", MAIN_FIRST_X + 1 * MAIN_SPACING, BUTTON_Y, MAIN_BUTTON_W, BUTTON_H);
    mainButtons_.emplace_back(Button::PLAY,  "Jouer",    MAIN_FIRST_X + 2 * MAIN_SPACING, BUTTON_Y, MAIN_BUTTON_W, BUTTON_H);
    mainButtons_.emplace_back(Button::DEMO,  "Démo",     MAIN_FIRST_X + 3 * MAIN_SPACING, BUTTON_Y, MAIN_BUTTON_W, BUTTON_H);

    gameChoiceButtons_.emplace_back(Button::CHIFOUMI, "Chifoumi", 220.f, 330.f, CHOICE_BUTTON_W, BUTTON_H);
    gameChoiceButtons_.emplace_back(Button::MORPION,  "Morpion",  420.f, 330.f, CHOICE_BUTTON_W, BUTTON_H);
    gameChoiceButtons_.emplace_back(Button::BACK,     "Retour",   320.f, 475.f, CHOICE_BUTTON_W, BUTTON_H);
    helpButtons_.emplace_back(Button::BACK, "Retour", 320.f, 520.f, CHOICE_BUTTON_W, BUTTON_H);
}

void ButtonPanel::setFont(const sf::Font& font) {
    for (UiButton& b : mainButtons_) b.setFont(font);
    for (UiButton& b : gameChoiceButtons_) b.setFont(font);
    for (UiButton& b : helpButtons_) b.setFont(font);
    shortcutsButton_.setFont(font);
    doomButton_.setFont(font);
}

void ButtonPanel::setButtonTexture(Button type, const sf::Texture& texture) {
    for (UiButton& b : mainButtons_)
        if (b.getType() == type) b.setTexture(texture);
    for (UiButton& b : gameChoiceButtons_)
        if (b.getType() == type) b.setTexture(texture);
    for (UiButton& b : helpButtons_)
        if (b.getType() == type) b.setTexture(texture);
    if (shortcutsButton_.getType() == type) shortcutsButton_.setTexture(texture);
}

void ButtonPanel::setEnabled(Button type, bool enabled) {
    for (UiButton& b : mainButtons_)
        if (b.getType() == type) b.setEnabled(enabled);
    for (UiButton& b : gameChoiceButtons_)
        if (b.getType() == type) b.setEnabled(enabled);
}

void ButtonPanel::setGameChoiceMode(bool enabled) {
    gameChoiceMode_ = enabled;
}

void ButtonPanel::setDemoActive(bool active) {
    demoActive_ = active;
}

void ButtonPanel::setDoomAvailable(bool available) {
    doomAvailable_ = available;
}

void ButtonPanel::setHelpMode(bool enabled) {
    helpMode_ = enabled;
}

Button ButtonPanel::buttonAt(const sf::Vector2i& pos) const {
    if (helpMode_) {
        for (const UiButton& b : helpButtons_)
            if (b.isEnabled() && b.contains(pos)) return b.getType();
        return Button::NONE;
    }

    const std::vector<UiButton>& buttons = gameChoiceMode_ ? gameChoiceButtons_ : mainButtons_;
    for (const UiButton& b : buttons)
        if (b.isEnabled() && b.contains(pos)) return b.getType();

    if (gameChoiceMode_ && doomAvailable_ && doomButton_.contains(pos))
        return Button::DOOM;

    if (!gameChoiceMode_ && demoActive_ && shortcutsButton_.contains(pos))
        return shortcutsButton_.getType();
    return Button::NONE;
}

void ButtonPanel::draw(sf::RenderTarget& w) const {
    if (helpMode_) {
        for (const UiButton& b : helpButtons_) b.draw(w);
        return;
    }

    const std::vector<UiButton>& buttons = gameChoiceMode_ ? gameChoiceButtons_ : mainButtons_;
    for (const UiButton& b : buttons) b.draw(w);
    if (gameChoiceMode_ && doomAvailable_) doomButton_.draw(w);
    if (!gameChoiceMode_ && demoActive_) shortcutsButton_.draw(w);
}
