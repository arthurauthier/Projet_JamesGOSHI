#include "Background.hpp"

#include "../core/Config.hpp"

namespace {
    constexpr float GROUND_Y = 420.f;
}

Background::Background() {
    skyFallback_.setSize(sf::Vector2f(WINDOW_W, GROUND_Y));
    skyFallback_.setFillColor(sf::Color(135, 206, 235));

    ground_.setPosition(0.f, GROUND_Y);
    ground_.setSize(sf::Vector2f(WINDOW_W, WINDOW_H - GROUND_Y));
    ground_.setFillColor(sf::Color(110, 170, 90));
}

void Background::setTexture(const sf::Texture& t) {
    sky_.setTexture(t, true);
    const sf::Vector2u size = t.getSize();
    sky_.setScale(WINDOW_W / static_cast<float>(size.x),
                  WINDOW_H / static_cast<float>(size.y));
    hasTexture_ = true;
}

void Background::draw(sf::RenderTarget& w) const {
    if (hasTexture_) w.draw(sky_);
    else             w.draw(skyFallback_);
    w.draw(ground_);
}
