#include "StateIconPanel.hpp"

#include <string>

#include "../core/Config.hpp"
#include "Utf8.hpp"

namespace {
    constexpr float ROW_WIDTH  = 96.f;
    constexpr float ROW_HEIGHT = 26.f;
    constexpr float ROW_GAP    = 6.f;
    constexpr float ICON_SIZE  = 28.f;
    constexpr float MARGIN     = 10.f;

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
        const sf::Vector2u size = tex.getSize();
        sprite.setScale(ICON_SIZE / static_cast<float>(size.x),
                        ICON_SIZE / static_cast<float>(size.y));
        icons_[s] = sprite;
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
    const float x = WINDOW_W - ROW_WIDTH - MARGIN;

    for (std::size_t i = 0; i < active_.size(); ++i) {
        const CreatureState state = active_[i];
        const float y = MARGIN + static_cast<float>(i) * (ROW_HEIGHT + ROW_GAP);

        auto it = icons_.find(state);
        if (it != icons_.end()) {
            sf::Sprite icon = it->second;
            const float iconX = WINDOW_W - ICON_SIZE - MARGIN;
            icon.setPosition(iconX, y);
            w.draw(icon);

            if (font_) {
                sf::RectangleShape labelBackground(
                    sf::Vector2f(ROW_WIDTH - ICON_SIZE - 4.f, ROW_HEIGHT));
                labelBackground.setPosition(x, y);
                labelBackground.setFillColor(sf::Color(0, 0, 0, 150));
                w.draw(labelBackground);

                sf::Text description(utf8(label(state)), *font_, 13);
                const sf::FloatRect bounds = description.getLocalBounds();
                description.setOrigin(bounds.left + bounds.width,
                                      bounds.top + bounds.height / 2.f);
                description.setPosition(iconX - 6.f, y + ROW_HEIGHT / 2.f);
                description.setFillColor(sf::Color::White);
                w.draw(description);
            }
            continue;
        }

        sf::RectangleShape box(sf::Vector2f(ROW_WIDTH, ROW_HEIGHT));
        box.setPosition(x, y);
        box.setFillColor(color(state));
        w.draw(box);

        if (font_) {
            sf::Text text(utf8(label(state)), *font_, 14);
            const sf::FloatRect b = text.getLocalBounds();
            text.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
            text.setPosition(x + ROW_WIDTH / 2.f, y + ROW_HEIGHT / 2.f);
            text.setFillColor(sf::Color::White);
            w.draw(text);
        }
    }
}
