#ifndef STATE_ICON_PANEL_HPP
#define STATE_ICON_PANEL_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <map>
#include <set>
#include <vector>

#include "../creature/CreatureState.hpp"
#include "TextureManager.hpp"

// Liste verticale des états actifs, à droite de l'écran.
// Une icône "icon_<etat>" est utilisée si elle existe, sinon une pastille avec le nom de l'état.
class StateIconPanel {
public:
    void setFont(const sf::Font& font);
    void setTextures(const TextureManager& textures);
    void setStates(const std::set<CreatureState>& s);
    void draw(sf::RenderTarget& w) const;

private:
    std::map<CreatureState, sf::Sprite> icons_;
    std::vector<CreatureState> active_;
    const sf::Font* font_ = nullptr;
};

#endif // STATE_ICON_PANEL_HPP
