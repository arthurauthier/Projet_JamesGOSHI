#ifndef MORPION_HPP
#define MORPION_HPP

#pragma once

#include <random>
#include <vector>

#include "Cell.hpp"
#include "MiniGame.hpp"

// Morpion (3x3) contre l'ordinateur. Le joueur joue les croix et commence.
// En cas de match nul, la grille est vidée et on recommence.
class Morpion : public MiniGame {
public:
    Morpion();

    void handleClick(int x, int y) override;
    void update(float dt) override;
    bool isFinished() const override;
    bool hasPlayerWon() const override;
    void draw(sf::RenderTarget& w) const override;
    void layout(float windowW, float windowH) override;

private:
    Cell checkWinner() const;                 // Cell::EMPTY s'il n'y a pas de gagnant
    int findCompletingMove(Cell who) const;   // case qui complète une ligne pour `who`, ou -1
    bool isBoardFull() const;
    void computerMove();
    void endTurn();
    void resetBoard();

    std::vector<Cell> grid_;
    bool playerTurn_ = true;
    bool finished_ = false;
    bool playerWon_ = false;
    float endTimer_ = 0.f;
    float computerDelay_ = 0.f;
    float drawTimer_ = 0.f;                   // > 0 pendant l'affichage du match nul
    float boardX_ = 250.f;
    float boardY_ = 150.f;
    float cellSize_ = 100.f;
    std::mt19937 rng_;
};

#endif // MORPION_HPP
