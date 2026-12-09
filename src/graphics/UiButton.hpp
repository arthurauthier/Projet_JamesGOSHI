#ifndef UI_BUTTON_HPP
#define UI_BUTTON_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "Button.hpp"

// Bouton rectangulaire cliquable avec un libellé centré.
class UiButton {
public:
    UiButton(Button type, const std::string& label, float x, float y, float w, float h);

    void setBounds(float x, float y, float w, float h);
    void setFont(const sf::Font& font);
    void setTexture(const sf::Texture& texture);
    void setEnabled(bool enabled);
    bool isEnabled() const;

    bool contains(const sf::Vector2i& pos) const;
    Button getType() const;
    void draw(sf::RenderTarget& w) const;

private:
    void updateColor();
    void centerLabel();

    Button type_;
    sf::RectangleShape shape_;
    sf::Text label_;
    const sf::Texture* texture_ = nullptr;
    sf::Sprite sprite_;
    bool enabled_ = true;
};

#endif // UI_BUTTON_HPP
