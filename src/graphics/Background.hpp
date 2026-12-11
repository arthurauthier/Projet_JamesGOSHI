#ifndef BACKGROUND_HPP
#define BACKGROUND_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

// Décor : image du ciel et du paysage, ou couleur unie de remplacement.
class Background {
public:
    Background();

    void setTextures(const sf::Texture& day, const sf::Texture* sunset,
                     const sf::Texture* night);
    bool setDayAnimation(const std::string& framesDirectory);
    bool setSunsetAnimation(const std::string& framesDirectory);
    bool setNightAnimation(const std::string& framesDirectory);
    void setTargetSize(float w, float h);
    void updateTime(float elapsedSeconds);
    void draw(sf::RenderTarget& w) const;

private:
    void useTexture(const sf::Texture& texture);
    void applyLayout();

    sf::Sprite sky_;
    sf::RectangleShape skyFallback_;   // utilisé tant qu'aucune image n'est chargée
    sf::Texture animatedDayTexture_;
    sf::Texture animatedSunsetTexture_;
    sf::Texture animatedNightTexture_;
    const sf::Texture* dayTexture_ = nullptr;
    const sf::Texture* sunsetTexture_ = nullptr;
    const sf::Texture* nightTexture_ = nullptr;
    const sf::Texture* activeTexture_ = nullptr;
    std::string dayFramesDirectory_;
    std::vector<float> dayFrameDurations_;
    std::size_t activeDayFrame_ = 0;
    std::string sunsetFramesDirectory_;
    std::vector<float> sunsetFrameDurations_;
    std::size_t activeSunsetFrame_ = 0;
    std::string nightFramesDirectory_;
    std::vector<float> nightFrameDurations_;
    std::size_t activeNightFrame_ = 0;
    float targetW_ = 800.f;
    float targetH_ = 600.f;
    bool hasTexture_ = false;
};

#endif // BACKGROUND_HPP
