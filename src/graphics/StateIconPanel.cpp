#include "StateIconPanel.hpp"

#include <algorithm>
#include <string>

#include "../core/Config.hpp"
#include "Utf8.hpp"

namespace {
    const CreatureState ALL_STATES[] = {
        CreatureState::HAPPY, CreatureState::FED, CreatureState::CLEAN, CreatureState::FIT,
        CreatureState::SAD, CreatureState::HUNGRY, CreatureState::DIRTY, CreatureState::SICK,
        CreatureState::DYING
    };

    std::string iconName(CreatureState s) {
        switch (s) {
            case CreatureState::HAPPY:  return "icon_happy";
            case CreatureState::FED:    return "icon_fed";
            case CreatureState::CLEAN:  return "icon_clean";
            case CreatureState::FIT:    return "icon_fit";
            case CreatureState::SAD:    return "icon_sad";
            case CreatureState::HUNGRY: return "icon_hungry";
            case CreatureState::DIRTY:  return "icon_dirty";
            case CreatureState::SICK:   return "icon_sick";
            case CreatureState::DYING:  return "icon_dying";
        }
        return "";
    }

    std::string label(CreatureState s) {
        switch (s) {
            case CreatureState::HAPPY:  return "Content";
            case CreatureState::FED:    return "Rassasié";
            case CreatureState::CLEAN:  return "Propre";
            case CreatureState::FIT:    return "En forme";
            case CreatureState::SAD:    return "Triste";
            case CreatureState::HUNGRY: return "Affamé";
            case CreatureState::DIRTY:  return "Sale";
            case CreatureState::SICK:   return "Malade";
            case CreatureState::DYING:  return "Mourant";
        }
        return "";
    }

    sf::Color color(CreatureState s) {
        switch (s) {
            case CreatureState::HAPPY:
            case CreatureState::FED:
            case CreatureState::CLEAN:
            case CreatureState::FIT:    return sf::Color(60, 150, 80);
            case CreatureState::SAD:
            case CreatureState::HUNGRY:
            case CreatureState::DIRTY:  return sf::Color(210, 130, 40);
            case CreatureState::SICK:   return sf::Color(190, 60, 60);
            case CreatureState::DYING:  return sf::Color(120, 20, 20);
        }
        return sf::Color::Black;
    }
}

void StateIconPanel::setFont(const sf::Font& font) {
    font_ = &font;
}

void StateIconPanel::setTextures(const TextureManager& textures) {
    icons_.clear();
    for (CreatureState s : ALL_STATES) {
        const std::string name = iconName(s);
        if (!textures.has(name)) continue;

        const sf::Texture& tex = textures.get(name);
        sf::Sprite sprite(tex);
        icons_[s] = sprite;
    }
    layout(windowW_, windowH_);
}

void StateIconPanel::layout(float windowW, float windowH) {
    windowW_ = windowW;
    windowH_ = windowH;
    rowW_ = windowW_ * 0.12f;
    rowH_ = std::max(20.f, windowH_ * 0.043f);
    iconSize_ = rowH_ * 1.08f;
    margin_ = windowW_ * 0.0125f;
    gap_ = windowH_ * 0.01f;

    for (auto& entry : icons_) {
        const sf::Texture* tex = entry.second.getTexture();
        if (!tex) continue;
        const sf::Vector2u size = tex->getSize();
        if (size.x == 0 || size.y == 0) continue;
        const float scale = std::min(iconSize_ / static_cast<float>(size.x),
                                     iconSize_ / static_cast<float>(size.y));
        entry.second.setScale(scale, scale);
    }
}

void StateIconPanel::setStates(const std::set<CreatureState>& s) {
    active_.clear();
    for (CreatureState state : s) {
        if (state != CreatureState::SICK)
            active_.push_back(state);
    }
}

void StateIconPanel::draw(sf::RenderTarget& w) const {
    const float x = windowW_ - rowW_ - margin_;

    for (std::size_t i = 0; i < active_.size(); ++i) {
        const CreatureState state = active_[i];
        const float y = margin_ + static_cast<float>(i) * (rowH_ + gap_);

        auto it = icons_.find(state);
        if (it != icons_.end()) {
            sf::Sprite icon = it->second;
            const auto bounds = icon.getGlobalBounds();
            const float iconX = windowW_ - margin_ - bounds.width;
            icon.setPosition(iconX, y + (rowH_ - bounds.height) / 2.f);
            w.draw(icon);

            if (font_) {
                const float labelW = rowW_ - bounds.width - 4.f;
                if (labelW > 0.f) {
                    sf::RectangleShape labelBackground(sf::Vector2f(labelW, rowH_));
                    labelBackground.setPosition(x, y);
                    labelBackground.setFillColor(sf::Color(0, 0, 0, 150));
                    w.draw(labelBackground);

                    const unsigned charSize = static_cast<unsigned>(std::max(10.f, rowH_ * 0.5f));
                    sf::Text description(utf8(label(state)), *font_, charSize);
                    const sf::FloatRect textBounds = description.getLocalBounds();
                    description.setOrigin(textBounds.left + textBounds.width / 2.f,
                                          textBounds.top + textBounds.height / 2.f);
                    description.setPosition(x + labelW / 2.f, y + rowH_ / 2.f);
                    description.setFillColor(sf::Color::White);
                    w.draw(description);
                }
            }
            continue;
        }

        sf::RectangleShape box(sf::Vector2f(rowW_, rowH_));
        box.setPosition(x, y);
        box.setFillColor(color(state));
        w.draw(box);

        if (font_) {
            const unsigned charSize = static_cast<unsigned>(std::max(10.f, rowH_ * 0.54f));
            sf::Text text(utf8(label(state)), *font_, charSize);
            const sf::FloatRect b = text.getLocalBounds();
            text.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
            text.setPosition(x + rowW_ / 2.f, y + rowH_ / 2.f);
            text.setFillColor(sf::Color::White);
            w.draw(text);
        }
    }
}
