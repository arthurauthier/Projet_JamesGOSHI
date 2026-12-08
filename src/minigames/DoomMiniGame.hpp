#ifndef DOOM_MINI_GAME_HPP
#define DOOM_MINI_GAME_HPP

#pragma once

#include "MiniGame.hpp"

class DoomMiniGame : public MiniGame {
public:
    DoomMiniGame();

    void handleClick(int x, int y) override;
    void update(float dt) override;
    bool isFinished() const override;
    bool hasPlayerWon() const override;
    bool affectsCreatureOnFinish() const override;
    bool drawsOwnBackground() const override;
    bool handlesKeyboard() const override;
    void handleKeyPressed(sf::Keyboard::Key key) override;
    void handleKeyReleased(sf::Keyboard::Key key) override;
    void draw(sf::RenderTarget& w) const override;

    bool isReady() const;

private:
    bool ready_ = false;
    bool finished_ = false;
    bool leftControlHeld_ = false;
    bool rightControlHeld_ = false;
};

#endif // DOOM_MINI_GAME_HPP
