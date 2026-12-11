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
    if (textures.has("need")) {
        needSprite_.setTexture(textures.get("need"), true);
        hasNeedTexture_ = true;
    }
}

void HUD::layout(float windowW, float windowH) {
    stateIcons_.layout(windowW, windowH);

    if (hasNeedTexture_) {
        const sf::FloatRect local = needSprite_.getLocalBounds();
        if (local.width > 0.f && local.height > 0.f) {
            // Keep the artwork's aspect ratio so the bars line up with the
            // three empty slots painted into need.png.
            const float aspect = local.width / local.height;
            const float blockW = std::min(windowW * 0.31f, windowH * 0.55f * aspect);
            const float blockH = blockW / aspect;
            const float blockX = windowW * 0.02f;
            const float blockY = windowH * 0.02f;
            const float sx = blockW / local.width;
            const float sy = blockH / local.height;
            needSprite_.setScale(sx, sy);
            needSprite_.setPosition(blockX, blockY);

            // Coordinates are normalized to the slot interiors in need.png.
            // The source artwork has three matching frames at these positions.
            constexpr float SLOT_X = 395.f / 780.f;
            constexpr float SLOT_Y[] = {160.f / 560.f, 294.f / 560.f, 423.f / 560.f};
            constexpr float SLOT_W = 330.f / 780.f;
            constexpr float SLOT_H = 60.f / 560.f;
            for (std::size_t i = 0; i < bars_.size() && i < 3; ++i) {
                bars_[i].setLayout(blockX + SLOT_X * blockW,
                                   blockY + SLOT_Y[i] * blockH,
                                   SLOT_W * blockW, SLOT_H * blockH,
                                   0.f, 12);
            }
        } else {
            for (std::size_t i = 0; i < bars_.size(); ++i)
                bars_[i].setLayout(windowW * 0.2f, windowH * (0.08f + 0.07f * static_cast<float>(i)),
                                   windowW * 0.16f, std::max(14.f, windowH * 0.04f), 0.f, 12);
        }
    } else {
        const float barW = windowW * 0.2f;
        const float barH = std::max(14.f, windowH * 0.04f);
        for (std::size_t i = 0; i < bars_.size(); ++i)
            bars_[i].setLayout(windowW * 0.04f, windowH * (0.06f + 0.07f * static_cast<float>(i)),
                               barW, barH, 0.f, 12);
    }
}

void HUD::update(const Creature& c) {
    for (NeedBar& bar : bars_)
        bar.setRatio(c.getNeed(bar.getType()).getRatio());
    stateIcons_.setStates(c.getStates());
}

void HUD::draw(sf::RenderTarget& w) const {
    for (const NeedBar& bar : bars_) bar.draw(w);
    if (hasNeedTexture_) w.draw(needSprite_); // image unique devant les barres
    stateIcons_.draw(w);
}
