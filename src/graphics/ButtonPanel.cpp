#include "ButtonPanel.hpp"

#include "../core/Config.hpp"

namespace {
    constexpr float CHOICE_BUTTON_W = 160.f;
    constexpr float BUTTON_H = 90.f;
}

ButtonPanel::ButtonPanel()
    : shortcutsButton_(Button::SHORTCUTS, "Raccourcis", 600.f, 420.f, 170.f, 90.f),
      doomButton_(Button::DOOM, "Doom", 320.f, 395.f, CHOICE_BUTTON_W, BUTTON_H)
{
    mainButtons_.emplace_back(Button::FEED,  "Nourrir", 0.f, 0.f, CHOICE_BUTTON_W, BUTTON_H);
    mainButtons_.emplace_back(Button::CLEAN, "Nettoyer", 0.f, 0.f, CHOICE_BUTTON_W, BUTTON_H);
    mainButtons_.emplace_back(Button::PLAY,  "Jouer",    0.f, 0.f, CHOICE_BUTTON_W, BUTTON_H);
    mainButtons_.emplace_back(Button::DEMO,  "Démo",     0.f, 0.f, CHOICE_BUTTON_W, BUTTON_H);

    gameChoiceButtons_.emplace_back(Button::CHIFOUMI, "Chifoumi", 220.f, 330.f, CHOICE_BUTTON_W, BUTTON_H);
    gameChoiceButtons_.emplace_back(Button::MORPION,  "Morpion",  420.f, 330.f, CHOICE_BUTTON_W, BUTTON_H);
    gameChoiceButtons_.emplace_back(Button::BACK,     "Retour",   320.f, 475.f, CHOICE_BUTTON_W, BUTTON_H);
    helpButtons_.emplace_back(Button::BACK, "Retour", 320.f, 520.f, CHOICE_BUTTON_W, BUTTON_H);

    layout(WINDOW_W, WINDOW_H);
}

void ButtonPanel::layout(float windowW, float windowH) {
    const float marginX = windowW * 0.06f;
    const float gap = windowW * 0.01f;

    // Main (4 boutons, rangée du bas)
    const float mainBtnW = (windowW - 2.f * marginX - 3.f * gap) / 4.f;
    const float mainBtnH = windowH * 0.16f;
    const float mainY = windowH - mainBtnH - windowH * 0.06f;
    for (std::size_t i = 0; i < mainButtons_.size(); ++i) {
        const float x = marginX + static_cast<float>(i) * (mainBtnW + gap);
        mainButtons_[i].setBounds(x, mainY, mainBtnW, mainBtnH);
    }

    // Raccourcis (visible en mode démo)
    const float shortcutsW = (windowW - 2.f * marginX - 3.f * gap) / 4.f;
    const float shortcutsH = windowH * 0.16f;
    const float shortcutsX = windowW - marginX - shortcutsW;
    const float shortcutsY = windowH * 0.62f;
    shortcutsButton_.setBounds(shortcutsX, shortcutsY, shortcutsW, shortcutsH);

    // Menu choix de mini-jeu
    const float choiceW = windowW * 0.24f;
    const float choiceH = windowH * 0.14f;
    const float centerX = windowW / 2.f;
    const float topY = windowH * 0.40f;
    const float rowGapY = windowH * 0.03f;

    auto setChoice = [&](Button type, float x, float y) {
        for (UiButton& b : gameChoiceButtons_)
            if (b.getType() == type) b.setBounds(x, y, choiceW, choiceH);
    };

    setChoice(Button::CHIFOUMI, centerX - choiceW - gap / 2.f, topY);
    setChoice(Button::MORPION,  centerX + gap / 2.f, topY);
    doomButton_.setBounds(centerX - choiceW / 2.f, topY + choiceH + rowGapY, choiceW, choiceH);
    setChoice(Button::BACK, centerX - choiceW / 2.f, topY + 2.f * (choiceH + rowGapY));

    // Aide (retour)
    for (UiButton& b : helpButtons_) {
        if (b.getType() == Button::BACK)
            b.setBounds(centerX - choiceW / 2.f, windowH - choiceH - windowH * 0.06f, choiceW, choiceH);
    }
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
    if (doomButton_.getType() == type) doomButton_.setTexture(texture);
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

    if (gameChoiceMode_) {
        for (const UiButton& b : gameChoiceButtons_) b.draw(w);
        if (doomAvailable_) doomButton_.draw(w);
        return;
    }

    for (const UiButton& b : mainButtons_) b.draw(w);
    if (demoActive_) shortcutsButton_.draw(w);
}
