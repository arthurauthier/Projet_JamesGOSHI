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
   
    const float slotY = windowH * 0.04f;       
    const float slotSpace = windowH * 0.053f; 
    const float slotW = windowW * 0.25f;      
    const float slotH = std::max(14.f, windowH * 0.033f); 
    const float labelGap = windowW * 0.11f;    
    const float pad = slotH * 0.3f;           
    const float slotX = labelGap + pad + windowW * 0.01f; 
    const unsigned charSize = static_cast<unsigned>(std::max(12.f, windowH * 0.027f));

    const float barW = slotW * 0.62f;         
    const float barH = slotH * 0.65f;         
    const float barSpace = windowH * 0.04f;  
    const float barOffsetX = (slotW - barW) / 1.31f; 
    const float barOffsetY = (slotH - barH) / 0.6f + windowH * 0.008f; 

    for (std::size_t i = 0; i < bars_.size(); ++i)
        bars_[i].setLayout(slotX + barOffsetX, slotY + barOffsetY + static_cast<float>(i) * barSpace,
                           barW, barH, labelGap, charSize);
    stateIcons_.layout(windowW, windowH);

    if (hasNeedTexture_) {
        const sf::FloatRect local = needSprite_.getLocalBounds();
        if (local.width > 0.f && local.height > 0.f) {
            const float blockX = slotX - labelGap - pad;
            const float blockY = slotY - pad;
            const float blockW = labelGap + slotW + pad * 2.f;
            const float blockH = (bars_.empty() ? slotH : (slotH + static_cast<float>(bars_.size() - 1) * slotSpace)) + pad * 2.f;
            const float sx = blockW / local.width;   
            const float sy = blockH / local.height;  
            needSprite_.setScale(sx, sy);
            const float sw = local.width * sx ;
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
    for (const NeedBar& bar : bars_) bar.draw(w);
    if (hasNeedTexture_) w.draw(needSprite_); // image unique devant les barres
    stateIcons_.draw(w);
}
