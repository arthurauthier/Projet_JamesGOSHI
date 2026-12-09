#ifndef BUTTON_PANEL_HPP
#define BUTTON_PANEL_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

#include "Button.hpp"
#include "UiButton.hpp"

// Boutons de l'écran principal et du menu de choix des mini-jeux.
class ButtonPanel {
public:
    ButtonPanel();

    void layout(float windowW, float windowH);
    void setFont(const sf::Font& font);
    void setButtonTexture(Button type, const sf::Texture& texture);
    void setEnabled(Button b, bool enabled);
    void setGameChoiceMode(bool enabled);
    void setDemoActive(bool active);
    void setDoomAvailable(bool available);
    void setHelpMode(bool enabled);

    Button buttonAt(const sf::Vector2i& pos) const;   // Button::NONE si aucun
    void draw(sf::RenderTarget& w) const;

private:
    std::vector<UiButton> mainButtons_;
    std::vector<UiButton> gameChoiceButtons_;
    std::vector<UiButton> helpButtons_;
    UiButton shortcutsButton_;
    UiButton doomButton_;
    bool gameChoiceMode_ = false;
    bool demoActive_ = false;
    bool doomAvailable_ = false;
    bool helpMode_ = false;
};

#endif // BUTTON_PANEL_HPP
