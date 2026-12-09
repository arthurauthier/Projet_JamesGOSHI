#ifndef MINI_GAME_HPP
#define MINI_GAME_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

#include "../audio/Sfx.hpp"

// Mini-jeu : le joueur gagne ou perd, et la créature réagit au résultat.
class MiniGame {
public:
    virtual ~MiniGame() = default;

    virtual void handleClick(int x, int y) = 0;
    virtual void update(float dt) = 0;
    virtual bool isFinished() const = 0;
    virtual bool hasPlayerWon() const = 0;
    virtual void draw(sf::RenderTarget& w) const = 0;

    virtual bool handlesKeyboard() const;
    virtual void handleKeyPressed(sf::Keyboard::Key key);
    virtual void handleKeyReleased(sf::Keyboard::Key key);
    virtual bool affectsCreatureOnFinish() const;
    virtual bool drawsOwnBackground() const;
    virtual void layout(float windowW, float windowH);

    // Police utilisée pour les textes (celle du Renderer)
    virtual void setFont(const sf::Font& font);

    // Permet au mini-jeu de déclencher des sons sans connaître AudioManager
    void setSoundCallback(std::function<void(Sfx)> callback);

protected:
    void playSound(Sfx s) const;
    void drawCenteredText(sf::RenderTarget& w, const std::string& text,
                          float x, float y, unsigned size, const sf::Color& color) const;

    const sf::Font* font_ = nullptr;
    float windowW_ = 800.f;
    float windowH_ = 600.f;

private:
    std::function<void(Sfx)> soundCallback_;
};

#endif // MINI_GAME_HPP
