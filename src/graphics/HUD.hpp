#ifndef HUD_HPP
#define HUD_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

#include "../creature/Creature.hpp"
#include "NeedBar.hpp"
#include "StateIconPanel.hpp"
#include "TextureManager.hpp"

// Affichage tête haute : trois barres de besoins et la liste des états.
class HUD {
public:
    HUD();

    void setFont(const sf::Font& font);
    void setTextures(const TextureManager& textures);
    void layout(float windowW, float windowH);

    void update(const Creature& c);
    void draw(sf::RenderTarget& w) const;

private:
    std::vector<NeedBar> bars_;
    StateIconPanel stateIcons_;
    sf::Sprite needSprite_;
    bool hasNeedTexture_ = false;
};

#endif // HUD_HPP
