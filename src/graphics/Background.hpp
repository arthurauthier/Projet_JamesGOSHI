#ifndef BACKGROUND_HPP
#define BACKGROUND_HPP

#pragma once

#include <SFML/Graphics.hpp>

// Décor : image du ciel et du paysage, ou couleur unie de remplacement.
class Background {
public:
    Background();

    void setTextures(const sf::Texture& day, const sf::Texture* sunset,
                     const sf::Texture* night);
    void updateTime(float elapsedSeconds);
    void draw(sf::RenderTarget& w) const;

private:
    void useTexture(const sf::Texture& texture);

    sf::Sprite sky_;
    sf::RectangleShape skyFallback_;   // utilisé tant qu'aucune image n'est chargée
    const sf::Texture* dayTexture_ = nullptr;
    const sf::Texture* sunsetTexture_ = nullptr;
    const sf::Texture* nightTexture_ = nullptr;
    const sf::Texture* activeTexture_ = nullptr;
    bool hasTexture_ = false;
};

#endif // BACKGROUND_HPP
