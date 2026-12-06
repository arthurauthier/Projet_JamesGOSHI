#ifndef ANIMATED_SPRITE_HPP
#define ANIMATED_SPRITE_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

// Sprite animé à partir d'une planche d'images alignées horizontalement.
// L'origine est placée en bas au centre d'une image : la position donne les "pieds".
class AnimatedSprite {
public:
    void setTexture(const sf::Texture& t);                  // 1 seule image (toute la texture)
    void setFrames(int count, int frameW, int frameH);      // découpe en `count` images
    void setLooping(bool l);
    void setPosition(float x, float y);
    void setScale(float s);
    void setColor(const sf::Color& c);

    void update(float dt);
    bool isFinished() const;
    void draw(sf::RenderTarget& w) const;

private:
    sf::Sprite sprite_;
    std::vector<sf::IntRect> frames_;
    int currentFrame_ = 0;
    float frameDuration_ = 0.15f;
    float timer_ = 0.f;
    bool looping_ = true;
    bool finished_ = false;
};

#endif // ANIMATED_SPRITE_HPP
