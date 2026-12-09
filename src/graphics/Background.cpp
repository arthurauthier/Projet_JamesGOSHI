#include "Background.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <utility>

#include "../core/Config.hpp"

namespace {
    // Une phase dure une minute : jour, coucher du soleil, puis nuit.
    constexpr float BACKGROUND_PHASE_SECONDS = 60.f;
    constexpr float BACKGROUND_CYCLE_SECONDS = BACKGROUND_PHASE_SECONDS * 3.f;
}

Background::Background() {
    targetW_ = WINDOW_W;
    targetH_ = WINDOW_H;
    skyFallback_.setSize(sf::Vector2f(targetW_, targetH_));
    skyFallback_.setFillColor(sf::Color(135, 206, 235));
}

void Background::setTargetSize(float w, float h) {
    targetW_ = w;
    targetH_ = h;
    skyFallback_.setSize(sf::Vector2f(targetW_, targetH_));
    applyLayout();
}

void Background::applyLayout() {
    if (!activeTexture_) return;
    const sf::Vector2u size = activeTexture_->getSize();
    if (size.x == 0 || size.y == 0) return;
    const float scale = std::max(targetW_ / static_cast<float>(size.x),
                                 targetH_ / static_cast<float>(size.y));
    sky_.setScale(scale, scale);
    sky_.setPosition((targetW_ - static_cast<float>(size.x) * scale) / 2.f,
                     (targetH_ - static_cast<float>(size.y) * scale) / 2.f);
}

void Background::setTextures(const sf::Texture& day, const sf::Texture* sunset,
                             const sf::Texture* night) {
    dayTexture_ = &day;
    sunsetTexture_ = sunset;
    nightTexture_ = night;
    activeTexture_ = nullptr;
    updateTime(0.f);
}

bool Background::setDayAnimation(const std::string& framesDirectory) {
    std::ifstream timingFile(framesDirectory + "/frame_delays.txt");
    std::vector<float> durations;
    float duration = 0.f;
    while (timingFile >> duration) {
        if (duration > 0.f) durations.push_back(duration);
    }
    if (durations.empty()) return false;

    sf::Image firstFrame;
    const std::string firstFramePath = framesDirectory + "/frame_000.png";
    if (!firstFrame.loadFromFile(firstFramePath) ||
        !animatedDayTexture_.loadFromImage(firstFrame)) {
        return false;
    }

    dayFramesDirectory_ = framesDirectory;
    dayFrameDurations_ = std::move(durations);
    activeDayFrame_ = 0;
    dayTexture_ = &animatedDayTexture_;
    activeTexture_ = nullptr;
    updateTime(0.f);
    return true;
}

void Background::useTexture(const sf::Texture& texture) {
    sky_.setTexture(texture, true);
    hasTexture_ = true;
    applyLayout();
}

void Background::updateTime(float elapsedSeconds) {
    if (!dayTexture_) return;

    const float cycleTime = std::fmod(std::max(0.f, elapsedSeconds), BACKGROUND_CYCLE_SECONDS);
    const int phase = static_cast<int>(cycleTime / BACKGROUND_PHASE_SECONDS);

    if (phase == 0 && !dayFrameDurations_.empty()) {
        float animationDuration = 0.f;
        for (float frameDuration : dayFrameDurations_)
            animationDuration += frameDuration;

        if (animationDuration > 0.f) {
            float animationTime = std::fmod(cycleTime, animationDuration);
            std::size_t frameIndex = 0;
            while (frameIndex + 1 < dayFrameDurations_.size() &&
                   animationTime >= dayFrameDurations_[frameIndex]) {
                animationTime -= dayFrameDurations_[frameIndex];
                ++frameIndex;
            }

            if (frameIndex != activeDayFrame_) {
                std::string frameNumber = std::to_string(frameIndex);
                frameNumber.insert(0, 3 - frameNumber.size(), '0');
                sf::Image frame;
                const std::string framePath = dayFramesDirectory_ + "/frame_" +
                                              frameNumber + ".png";
                if (frame.loadFromFile(framePath)) {
                    animatedDayTexture_.update(frame);
                    activeDayFrame_ = frameIndex;
                }
            }
        }
    }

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
