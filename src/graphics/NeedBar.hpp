#ifndef NEED_BAR_HPP
#define NEED_BAR_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "../creature/NeedType.hpp"

// Barre de progression d'un besoin (le libellé est écrit à gauche de la barre).
class NeedBar {
public:
    NeedBar(const std::string& label, NeedType type);

    void setFont(const sf::Font& font);
    void setRatio(float r);                    // 0 à 1
    void setPosition(float x, float y);        // position de la barre

    NeedType getType() const;
    void draw(sf::RenderTarget& w) const;

private:
    std::string label_;
    NeedType type_;
    sf::RectangleShape back_;
    sf::RectangleShape fill_;
    sf::Text text_;
};

#endif // NEED_BAR_HPP
