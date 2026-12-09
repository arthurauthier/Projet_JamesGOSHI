#include "UiButton.hpp"

#include <algorithm>

#include "Utf8.hpp"

UiButton::UiButton(Button type, const std::string& label, float x, float y, float w, float h)
    : type_(type)
{
    shape_.setOutlineColor(sf::Color::Black);
    shape_.setOutlineThickness(2.f);

    label_.setString(utf8(label));
    label_.setCharacterSize(20);
    label_.setFillColor(sf::Color::White);

    updateColor();
    setBounds(x, y, w, h);
}

void UiButton::setBounds(float x, float y, float w, float h) {
    shape_.setPosition(x, y);
    shape_.setSize(sf::Vector2f(w, h));

    if (texture_) {
        const sf::Vector2u ts = texture_->getSize();
        if (ts.x > 0 && ts.y > 0) {
            const float s = std::min(w / static_cast<float>(ts.x),
                                     h / static_cast<float>(ts.y));
            sprite_.setScale(s, s);
            const float sw = static_cast<float>(ts.x) * s;
            const float sh = static_cast<float>(ts.y) * s;
            sprite_.setPosition(x + (w - sw) / 2.f, y + (h - sh) / 2.f);
        }
        sprite_.setColor(enabled_ ? sf::Color::White : sf::Color(140, 140, 140));
    }

    label_.setCharacterSize(static_cast<unsigned>(std::max(12.f, h * 0.32f)));
    centerLabel();
}

void UiButton::setFont(const sf::Font& font) {
    label_.setFont(font);
    centerLabel();   // les dimensions du texte dépendent de la police
}

void UiButton::setTexture(const sf::Texture& texture) {
    texture_ = &texture;
    sprite_.setTexture(*texture_);

    const sf::Vector2u ts = texture.getSize();
    if (ts.x > 0 && ts.y > 0) {
        const sf::Vector2f size = shape_.getSize();
        const float s = std::min(size.x / static_cast<float>(ts.x),
                                 size.y / static_cast<float>(ts.y));
        sprite_.setScale(s, s);
        const float sw = static_cast<float>(ts.x) * s;
        const float sh = static_cast<float>(ts.y) * s;
        sprite_.setPosition(shape_.getPosition().x + (size.x - sw) / 2.f,
                            shape_.getPosition().y + (size.y - sh) / 2.f);
    }

    sprite_.setColor(enabled_ ? sf::Color::White : sf::Color(140, 140, 140));
}

void UiButton::setEnabled(bool enabled) {
    enabled_ = enabled;
    updateColor();
}

bool UiButton::isEnabled() const {
    return enabled_;
}

bool UiButton::contains(const sf::Vector2i& pos) const {
    return shape_.getGlobalBounds().contains(static_cast<float>(pos.x),
                                             static_cast<float>(pos.y));
}

Button UiButton::getType() const {
    return type_;
}

void UiButton::draw(sf::RenderTarget& w) const {
    if (texture_) {
        w.draw(sprite_);
    } else {
        w.draw(shape_);
        w.draw(label_);
    }
}

void UiButton::updateColor() {
    shape_.setFillColor(enabled_ ? sf::Color(70, 110, 190) : sf::Color(120, 120, 120));
    if (texture_) {
        sprite_.setColor(enabled_ ? sf::Color::White : sf::Color(140, 140, 140));
    }
}

void UiButton::centerLabel() {
    const sf::FloatRect b = label_.getLocalBounds();
    label_.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);

    const sf::FloatRect s = shape_.getGlobalBounds();
    label_.setPosition(s.left + s.width / 2.f, s.top + s.height / 2.f);
}
