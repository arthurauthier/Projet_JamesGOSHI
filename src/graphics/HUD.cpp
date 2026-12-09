#include "HUD.hpp"

#include <algorithm>

#include "../core/Config.hpp"

HUD::HUD() {
    bars_.emplace_back("Faim",     NeedType::HUNGER);
    bars_.emplace_back("Propreté", NeedType::CLEANLINESS);
    bars_.emplace_back("Humeur",   NeedType::HAPPINESS);
    layout(WINDOW_W, WINDOW_H);
}

void HUD::setFont(const sf::Font& font) {
    for (NeedBar& bar : bars_) bar.setFont(font);
    stateIcons_.setFont(font);
}

void HUD::setTextures(const TextureManager& textures) {
    stateIcons_.setTextures(textures);
}

void HUD::layout(float windowW, float windowH) {
    const float barsX = windowW * 0.14f;
    const float barsY = windowH * 0.04f;
    const float barsSpace = windowH * 0.053f;
    const float barW = windowW * 0.25f;
    const float barH = std::max(14.f, windowH * 0.033f);
    const float labelGap = windowW * 0.11f;
    const unsigned charSize = static_cast<unsigned>(std::max(12.f, windowH * 0.027f));

    for (std::size_t i = 0; i < bars_.size(); ++i)
        bars_[i].setLayout(barsX, barsY + static_cast<float>(i) * barsSpace,
                           barW, barH, labelGap, charSize);
    stateIcons_.layout(windowW, windowH);
}

void HUD::update(const Creature& c) {
    for (NeedBar& bar : bars_)
        bar.setRatio(c.getNeed(bar.getType()).getRatio());
    stateIcons_.setStates(c.getStates());
}

void HUD::draw(sf::RenderTarget& w) const {
    for (const NeedBar& bar : bars_) bar.draw(w);
    stateIcons_.draw(w);
}
