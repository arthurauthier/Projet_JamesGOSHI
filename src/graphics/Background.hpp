#ifndef BACKGROUND_HPP
#define BACKGROUND_HPP

#pragma once

#include <SFML/Graphics.hpp>

// Décor : ciel (image ou couleur unie) et sol.
class Background {
public:
    Background();

    void setTexture(const sf::Texture& t);
    void draw(sf::RenderTarget& w) const;

private:
    sf::Sprite sky_;
    sf::RectangleShape skyFallback_;   // utilisé tant qu'aucune image n'est chargée
    sf::RectangleShape ground_;
    bool hasTexture_ = false;
};

#endif // BACKGROUND_HPP
