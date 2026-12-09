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
    // === Réglages des barres (à ajuster pour matcher les emplacements de need.png) ===
    const float barsY = windowH * 0.04f;       // haut de la 1re barre
    const float barsSpace = windowH * 0.053f;  // écart vertical entre barres
    const float barW = windowW * 0.25f;        // largeur du remplissage
    const float barH = std::max(14.f, windowH * 0.033f); // hauteur du remplissage
    const float labelGap = windowW * 0.11f;    // zone label à gauche de la barre (dans l'image)
    const float pad = barH * 0.3f;             // marge autour du bloc image
    const float barsX = labelGap + pad + windowW * 0.01f; // bord gauche du remplissage (image proche du bord gauche)
    const unsigned charSize = static_cast<unsigned>(std::max(12.f, windowH * 0.027f));

    for (std::size_t i = 0; i < bars_.size(); ++i)
        bars_[i].setLayout(barsX, barsY + static_cast<float>(i) * barsSpace,
                           barW, barH, labelGap, charSize);
    stateIcons_.layout(windowW, windowH);

    // Une seule image need.png derrière le bloc des 3 besoins (zone label + barres).
    if (hasNeedTexture_) {
        const sf::FloatRect local = needSprite_.getLocalBounds();
        if (local.width > 0.f && local.height > 0.f) {
            const float blockX = barsX - labelGap - pad ;
            const float blockY = barsY - pad;
            const float blockW = labelGap + barW + pad * 2.f;
            const float blockH = (bars_.empty() ? barH : (barH + static_cast<float>(bars_.size() - 1) * barsSpace)) + pad * 2.f;
            const float sx = blockW / local.width;   // largeur
            const float sy = blockH / local.height;  // hauteur
            needSprite_.setScale(sx, sy);
            const float sw = local.width * sx *1.0f;
            const float sh = local.height * sy;
            needSprite_.setPosition(blockX + (blockW - sw) / 2.f, blockY + (blockH - sh) / 2.f);
        }
    }
}

void HUD::update(const Creature& c) {
    for (NeedBar& bar : bars_)
        bar.setRatio(c.getNeed(bar.getType()).getRatio());
    stateIcons_.setStates(c.getStates());
}

void HUD::draw(sf::RenderTarget& w) const {
    if (hasNeedTexture_) w.draw(needSprite_); // image unique derrière les barres
    for (const NeedBar& bar : bars_) bar.draw(w);
    stateIcons_.draw(w);
}
