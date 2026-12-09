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
    void layout(float windowW, float windowH);
    void setStates(const std::set<CreatureState>& s);
    void draw(sf::RenderTarget& w) const;

private:
    std::map<CreatureState, sf::Sprite> icons_;
    std::vector<CreatureState> active_;
    const sf::Font* font_ = nullptr;
    float windowW_ = 800.f;
    float windowH_ = 600.f;
    float rowW_ = 96.f;
    float rowH_ = 26.f;
    float iconSize_ = 28.f;
    float margin_ = 10.f;
    float gap_ = 6.f;
};

#endif // STATE_ICON_PANEL_HPP
