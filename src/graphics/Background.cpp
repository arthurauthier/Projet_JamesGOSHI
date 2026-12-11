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
    const float scaleX = targetW_ / static_cast<float>(size.x);
    const float scaleY = targetH_ / static_cast<float>(size.y);
    sky_.setScale(scaleX, scaleY);
    sky_.setPosition(0.f, 0.f);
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

bool Background::setSunsetAnimation(const std::string& framesDirectory) {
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
        !animatedSunsetTexture_.loadFromImage(firstFrame)) {
        return false;
    }

    sunsetFramesDirectory_ = framesDirectory;
    sunsetFrameDurations_ = std::move(durations);
    activeSunsetFrame_ = 0;
    sunsetTexture_ = &animatedSunsetTexture_;
    activeTexture_ = nullptr;
    updateTime(0.f);
    return true;
}

bool Background::setNightAnimation(const std::string& framesDirectory) {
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
        !animatedNightTexture_.loadFromImage(firstFrame)) {
        return false;
    }

    nightFramesDirectory_ = framesDirectory;
    nightFrameDurations_ = std::move(durations);
    activeNightFrame_ = 0;
    nightTexture_ = &animatedNightTexture_;
    activeTexture_ = nullptr;
    updateTime(0.f);
    return true;
}

void Background::useTexture(const sf::Texture& texture) {
    sky_.setTexture(texture, true);
    hasTexture_ = true;
    const sf::Vector2u size = texture.getSize();
    if (size.x == 0 || size.y == 0) return;
    sky_.setScale(targetW_ / static_cast<float>(size.x),
                  targetH_ / static_cast<float>(size.y));
    sky_.setPosition(0.f, 0.f);
}

void Background::updateTime(float elapsedSeconds) {
    if (!dayTexture_) return;

    const float cycleTime = std::fmod(std::max(0.f, elapsedSeconds), BACKGROUND_CYCLE_SECONDS);
    const int phase = static_cast<int>(cycleTime / BACKGROUND_PHASE_SECONDS);

    const std::vector<float>* frameDurations = nullptr;
    const std::string* framesDirectory = nullptr;
    sf::Texture* animationTexture = nullptr;
    std::size_t* activeFrame = nullptr;
    float animationTime = cycleTime;
    if (phase == 0 && !dayFrameDurations_.empty()) {
        frameDurations = &dayFrameDurations_;
        framesDirectory = &dayFramesDirectory_;
        animationTexture = &animatedDayTexture_;
        activeFrame = &activeDayFrame_;
    } else if (phase == 1 && !sunsetFrameDurations_.empty()) {
        frameDurations = &sunsetFrameDurations_;
        framesDirectory = &sunsetFramesDirectory_;
        animationTexture = &animatedSunsetTexture_;
        activeFrame = &activeSunsetFrame_;
        animationTime -= BACKGROUND_PHASE_SECONDS;
    } else if (phase == 2 && !nightFrameDurations_.empty()) {
        frameDurations = &nightFrameDurations_;
        framesDirectory = &nightFramesDirectory_;
        animationTexture = &animatedNightTexture_;
        activeFrame = &activeNightFrame_;
        animationTime -= BACKGROUND_PHASE_SECONDS * 2.f;
    }

    if (frameDurations && framesDirectory && animationTexture && activeFrame) {
        float animationDuration = 0.f;
        for (float frameDuration : *frameDurations)
            animationDuration += frameDuration;

        if (animationDuration > 0.f) {
            animationTime = std::fmod(animationTime, animationDuration);
            std::size_t frameIndex = 0;
            while (frameIndex + 1 < frameDurations->size() &&
                   animationTime >= (*frameDurations)[frameIndex]) {
                animationTime -= (*frameDurations)[frameIndex];
                ++frameIndex;
            }

            if (frameIndex != *activeFrame) {
                std::string frameNumber = std::to_string(frameIndex);
                frameNumber.insert(0, 3 - frameNumber.size(), '0');
                sf::Image frame;
                const std::string framePath = *framesDirectory + "/frame_" +
                                              frameNumber + ".png";
                if (frame.loadFromFile(framePath)) {
                    animationTexture->update(frame);
                    *activeFrame = frameIndex;
                }
            }
        }
    }

    const sf::Texture* nextTexture = dayTexture_;
    if (phase == 1 && sunsetTexture_) nextTexture = sunsetTexture_;
    else if (phase == 2 && nightTexture_) nextTexture = nightTexture_;

    if (nextTexture != activeTexture_) {
        activeTexture_ = nextTexture;
        useTexture(*nextTexture);
    }
}

void Background::draw(sf::RenderTarget& w) const {
    w.draw(skyFallback_);
    if (hasTexture_) w.draw(sky_);
}
