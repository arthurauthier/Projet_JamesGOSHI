#include "MiniGame.hpp"

#include "../core/Config.hpp"
#include "../graphics/Utf8.hpp"

void MiniGame::setFont(const sf::Font& font) {
    font_ = &font;
}

void MiniGame::layout(float windowW, float windowH) {
    windowW_ = windowW;
    windowH_ = windowH;
}

bool MiniGame::handlesKeyboard() const {
    return false;
}

void MiniGame::handleKeyPressed(sf::Keyboard::Key) {
}

void MiniGame::handleKeyReleased(sf::Keyboard::Key) {
}

bool MiniGame::affectsCreatureOnFinish() const {
    return true;
}

bool MiniGame::drawsOwnBackground() const {
    return false;
}

void MiniGame::setSoundCallback(std::function<void(Sfx)> callback) {
    soundCallback_ = std::move(callback);
}

void MiniGame::playSound(Sfx s) const {
    if (soundCallback_) soundCallback_(s);
}

void MiniGame::drawCenteredText(sf::RenderTarget& w, const std::string& text,
                                float x, float y, unsigned size, const sf::Color& color) const {
    if (!font_) return;

    sf::Text t(utf8(text), *font_, size);
    t.setFillColor(color);
    t.setOutlineColor(sf::Color::Black);
    t.setOutlineThickness(2.f);

    const sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    t.setPosition(x, y);
    w.draw(t);
}
