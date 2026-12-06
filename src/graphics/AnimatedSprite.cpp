#include "AnimatedSprite.hpp"

void AnimatedSprite::setTexture(const sf::Texture& t) {
    sprite_.setTexture(t, true);
    const sf::Vector2u size = t.getSize();
    setFrames(1, static_cast<int>(size.x), static_cast<int>(size.y));
}

void AnimatedSprite::setFrames(int count, int frameW, int frameH) {
    frames_.clear();
    for (int i = 0; i < count; ++i)
        frames_.push_back(sf::IntRect(i * frameW, 0, frameW, frameH));

    currentFrame_ = 0;
    timer_ = 0.f;
    finished_ = false;

    if (!frames_.empty()) sprite_.setTextureRect(frames_[0]);
    sprite_.setOrigin(static_cast<float>(frameW) / 2.f, static_cast<float>(frameH));
}

void AnimatedSprite::setLooping(bool l) {
    looping_ = l;
}

void AnimatedSprite::setPosition(float x, float y) {
    sprite_.setPosition(x, y);
}

void AnimatedSprite::setScale(float s) {
    sprite_.setScale(s, s);
}

void AnimatedSprite::setColor(const sf::Color& c) {
    sprite_.setColor(c);
}

void AnimatedSprite::update(float dt) {
    if (frames_.size() <= 1 || finished_) return;

    timer_ += dt;
    while (timer_ >= frameDuration_) {
        timer_ -= frameDuration_;
        ++currentFrame_;

        if (currentFrame_ >= static_cast<int>(frames_.size())) {
            if (looping_) {
                currentFrame_ = 0;
            } else {
                currentFrame_ = static_cast<int>(frames_.size()) - 1;
                finished_ = true;
                break;
            }
        }
    }
    sprite_.setTextureRect(frames_[currentFrame_]);
}

bool AnimatedSprite::isFinished() const {
    return finished_;
}

void AnimatedSprite::draw(sf::RenderTarget& w) const {
    w.draw(sprite_);
}
