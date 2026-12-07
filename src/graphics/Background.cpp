#include "Background.hpp"

#include <algorithm>
#include <cmath>

#include "../core/Config.hpp"

namespace {
    // Une phase dure une minute : jour, coucher du soleil, puis nuit.
    constexpr float BACKGROUND_PHASE_SECONDS = 60.f;
    constexpr float BACKGROUND_CYCLE_SECONDS = BACKGROUND_PHASE_SECONDS * 3.f;
}

Background::Background() {
    skyFallback_.setSize(sf::Vector2f(WINDOW_W, WINDOW_H));
    skyFallback_.setFillColor(sf::Color(135, 206, 235));
}

void Background::setTextures(const sf::Texture& day, const sf::Texture* sunset,
                             const sf::Texture* night) {
    dayTexture_ = &day;
    sunsetTexture_ = sunset;
    nightTexture_ = night;
    activeTexture_ = nullptr;
    updateTime(0.f);
}

void Background::useTexture(const sf::Texture& texture) {
    sky_.setTexture(texture, true);
    const sf::Vector2u size = texture.getSize();
    sky_.setScale(WINDOW_W / static_cast<float>(size.x),
                  WINDOW_H / static_cast<float>(size.y));
    hasTexture_ = true;
}

void Background::updateTime(float elapsedSeconds) {
    if (!dayTexture_) return;

    const float cycleTime = std::fmod(std::max(0.f, elapsedSeconds), BACKGROUND_CYCLE_SECONDS);
    const int phase = static_cast<int>(cycleTime / BACKGROUND_PHASE_SECONDS);
    const sf::Texture* nextTexture = dayTexture_;
    if (phase == 1 && sunsetTexture_) nextTexture = sunsetTexture_;
    else if (phase == 2 && nightTexture_) nextTexture = nightTexture_;

    if (nextTexture != activeTexture_) {
        useTexture(*nextTexture);
        activeTexture_ = nextTexture;
    }
}

void Background::draw(sf::RenderTarget& w) const {
    if (hasTexture_) w.draw(sky_);
    else             w.draw(skyFallback_);
}
