#ifndef BUTTON_PANEL_HPP
#define BUTTON_PANEL_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

#include "Button.hpp"
#include "UiButton.hpp"

// Rangée des 4 boutons de l'écran principal : Nourrir, Nettoyer, Jouer, Démo.
class ButtonPanel {
public:
    ButtonPanel();

    void setFont(const sf::Font& font);
    void setEnabled(Button b, bool enabled);

    Button buttonAt(const sf::Vector2i& pos) const;   // Button::NONE si aucun
    void draw(sf::RenderTarget& w) const;

private:
    std::vector<UiButton> buttons_;
};

#endif // BUTTON_PANEL_HPP
