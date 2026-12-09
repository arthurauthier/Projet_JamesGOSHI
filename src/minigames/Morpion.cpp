#include "Morpion.hpp"

#include <algorithm>
#include <vector>

namespace {
    constexpr float RESULT_DELAY = 1.5f;      // durée d'affichage du résultat final
    constexpr float COMPUTER_THINK = 0.5f;    // pause avant le coup de l'ordinateur
    constexpr float DRAW_DELAY = 1.2f;        // pause avant de recommencer après un nul

    constexpr int LINES[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},      // lignes
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},      // colonnes
        {0, 4, 8}, {2, 4, 6}                  // diagonales
    };
}

Morpion::Morpion()
    : grid_(9, Cell::EMPTY), rng_(std::random_device{}())
{
    layout(windowW_, windowH_);
}

void Morpion::layout(float windowW, float windowH) {
    MiniGame::layout(windowW, windowH);
    cellSize_ = std::min(windowW_ * 0.12f, windowH_ * 0.16f);
    const float boardSize = cellSize_ * 3.f;
    boardX_ = (windowW_ - boardSize) / 2.f;
    boardY_ = windowH_ * 0.25f;
}

void Morpion::handleClick(int x, int y) {
    if (finished_ || drawTimer_ > 0.f || !playerTurn_) return;

    const float fx = static_cast<float>(x) - boardX_;
    const float fy = static_cast<float>(y) - boardY_;
    if (fx < 0.f || fy < 0.f || fx >= 3.f * cellSize_ || fy >= 3.f * cellSize_) return;

    const int col = static_cast<int>(fx / cellSize_);
    const int row = static_cast<int>(fy / cellSize_);
    const int index = row * 3 + col;
    if (grid_[index] != Cell::EMPTY) return;

    grid_[index] = Cell::PLAYER;
    playSound(Sfx::PLACE);
    endTurn();
}

void Morpion::update(float dt) {
    if (finished_) {
        endTimer_ += dt;
        return;
    }

    if (drawTimer_ > 0.f) {
        drawTimer_ -= dt;
        if (drawTimer_ <= 0.f) resetBoard();
        return;
    }

    if (!playerTurn_) {
        computerDelay_ -= dt;
        if (computerDelay_ <= 0.f) computerMove();
    }
}

bool Morpion::isFinished() const {
    return finished_ && endTimer_ >= RESULT_DELAY;
}

bool Morpion::hasPlayerWon() const {
    return playerWon_;
}

Cell Morpion::checkWinner() const {
    for (const auto& line : LINES) {
        const Cell c = grid_[line[0]];
        if (c != Cell::EMPTY && c == grid_[line[1]] && c == grid_[line[2]])
            return c;
    }
    return Cell::EMPTY;
}

int Morpion::findCompletingMove(Cell who) const {
    for (const auto& line : LINES) {
        int mine = 0;
        int empty = -1;
        for (int i = 0; i < 3; ++i) {
            if (grid_[line[i]] == who)              ++mine;
            else if (grid_[line[i]] == Cell::EMPTY) empty = line[i];
        }
        if (mine == 2 && empty >= 0) return empty;
    }
    return -1;
}

bool Morpion::isBoardFull() const {
    for (Cell c : grid_)
        if (c == Cell::EMPTY) return false;
    return true;
}

void Morpion::computerMove() {
    int index = findCompletingMove(Cell::COMPUTER);               // gagner
    if (index < 0) index = findCompletingMove(Cell::PLAYER);      // bloquer
    if (index < 0 && grid_[4] == Cell::EMPTY) index = 4;          // centre

    if (index < 0) {                                              // sinon au hasard
        std::vector<int> empties;
        for (int i = 0; i < 9; ++i)
            if (grid_[i] == Cell::EMPTY) empties.push_back(i);
        index = empties[std::uniform_int_distribution<std::size_t>(0, empties.size() - 1)(rng_)];
    }

    grid_[index] = Cell::COMPUTER;
    playSound(Sfx::PLACE);
    endTurn();
}

void Morpion::endTurn() {
    const Cell winner = checkWinner();

    if (winner != Cell::EMPTY) {
        finished_ = true;
        playerWon_ = (winner == Cell::PLAYER);
    } else if (isBoardFull()) {
        drawTimer_ = DRAW_DELAY;
        playSound(Sfx::DRAW);
    } else {
        playerTurn_ = !playerTurn_;
        if (!playerTurn_) computerDelay_ = COMPUTER_THINK;
    }
}

void Morpion::resetBoard() {
    grid_.assign(9, Cell::EMPTY);
    playerTurn_ = true;
}

void Morpion::draw(sf::RenderTarget& w) const {
    drawCenteredText(w, "Morpion", windowW_ * 0.5f, windowH_ * 0.10f,
                     static_cast<unsigned>(std::max(20.f, windowH_ * 0.06f)), sf::Color::White);

    std::string status;
    if (finished_)             status = playerWon_ ? "Gagné !" : "Perdu...";
    else if (drawTimer_ > 0.f) status = "Égalité ! On recommence.";
    else if (playerTurn_)      status = "À toi de jouer (croix)";
    else                       status = "L'ordinateur réfléchit...";
    drawCenteredText(w, status, windowW_ * 0.5f, windowH_ * 0.18f,
                     static_cast<unsigned>(std::max(12.f, windowH_ * 0.037f)), sf::Color::White);

    // Plateau
    sf::RectangleShape board(sf::Vector2f(3.f * cellSize_, 3.f * cellSize_));
    board.setPosition(boardX_, boardY_);
    board.setFillColor(sf::Color(245, 245, 245));
    w.draw(board);

    const float lineThickness = std::max(2.f, cellSize_ * 0.04f);
    for (int i = 1; i < 3; ++i) {
        sf::RectangleShape vertical(sf::Vector2f(lineThickness, 3.f * cellSize_));
        vertical.setPosition(boardX_ + i * cellSize_ - lineThickness / 2.f, boardY_);
        vertical.setFillColor(sf::Color(60, 60, 60));
        w.draw(vertical);

        sf::RectangleShape horizontal(sf::Vector2f(3.f * cellSize_, lineThickness));
        horizontal.setPosition(boardX_, boardY_ + i * cellSize_ - lineThickness / 2.f);
        horizontal.setFillColor(sf::Color(60, 60, 60));
        w.draw(horizontal);
    }

    // Pions
    for (int i = 0; i < 9; ++i) {
        const float cx = boardX_ + static_cast<float>(i % 3) * cellSize_ + cellSize_ / 2.f;
        const float cy = boardY_ + static_cast<float>(i / 3) * cellSize_ + cellSize_ / 2.f;

        if (grid_[i] == Cell::PLAYER) {
            for (float angle : {45.f, -45.f}) {
                sf::RectangleShape bar(sf::Vector2f(cellSize_ * 0.7f, std::max(4.f, cellSize_ * 0.1f)));
                bar.setOrigin(cellSize_ * 0.35f, std::max(2.f, cellSize_ * 0.05f));
                bar.setPosition(cx, cy);
                bar.setRotation(angle);
                bar.setFillColor(sf::Color(200, 60, 60));
                w.draw(bar);
            }
        } else if (grid_[i] == Cell::COMPUTER) {
            const float radius = cellSize_ * 0.28f;
            sf::CircleShape ring(radius);
            ring.setOrigin(radius, radius);
            ring.setPosition(cx, cy);
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineColor(sf::Color(60, 90, 200));
            ring.setOutlineThickness(std::max(4.f, cellSize_ * 0.09f));
            w.draw(ring);
        }
    }
}
