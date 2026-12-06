#include "HUD.hpp"

namespace {
    constexpr float BARS_X     = 110.f;
    constexpr float BARS_Y     = 25.f;
    constexpr float BARS_SPACE = 32.f;
}

HUD::HUD() {
    bars_.emplace_back("Faim",     NeedType::HUNGER);
    bars_.emplace_back("Propreté", NeedType::CLEANLINESS);
    bars_.emplace_back("Humeur",   NeedType::HAPPINESS);

    for (std::size_t i = 0; i < bars_.size(); ++i)
        bars_[i].setPosition(BARS_X, BARS_Y + static_cast<float>(i) * BARS_SPACE);
}

void HUD::setFont(const sf::Font& font) {
    for (NeedBar& bar : bars_) bar.setFont(font);
    stateIcons_.setFont(font);
}

void HUD::setTextures(const TextureManager& textures) {
    stateIcons_.setTextures(textures);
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
