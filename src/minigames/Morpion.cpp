#include "Morpion.hpp"

#include <vector>

namespace {
    constexpr float BOARD_X = 250.f;
    constexpr float BOARD_Y = 150.f;
    constexpr float CELL_SIZE = 100.f;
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
}

void Morpion::handleClick(int x, int y) {
    if (finished_ || drawTimer_ > 0.f || !playerTurn_) return;

    const float fx = static_cast<float>(x) - BOARD_X;
    const float fy = static_cast<float>(y) - BOARD_Y;
    if (fx < 0.f || fy < 0.f || fx >= 3.f * CELL_SIZE || fy >= 3.f * CELL_SIZE) return;

    const int col = static_cast<int>(fx / CELL_SIZE);
    const int row = static_cast<int>(fy / CELL_SIZE);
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
    drawCenteredText(w, "Morpion", 400.f, 70.f, 36, sf::Color::White);

    std::string status;
    if (finished_)             status = playerWon_ ? "Gagné !" : "Perdu...";
    else if (drawTimer_ > 0.f) status = "Égalité ! On recommence.";
    else if (playerTurn_)      status = "À toi de jouer (croix)";
    else                       status = "L'ordinateur réfléchit...";
    drawCenteredText(w, status, 400.f, 115.f, 22, sf::Color::White);

    // Plateau
    sf::RectangleShape board(sf::Vector2f(3.f * CELL_SIZE, 3.f * CELL_SIZE));
    board.setPosition(BOARD_X, BOARD_Y);
    board.setFillColor(sf::Color(245, 245, 245));
    w.draw(board);

    for (int i = 1; i < 3; ++i) {
        sf::RectangleShape vertical(sf::Vector2f(4.f, 3.f * CELL_SIZE));
        vertical.setPosition(BOARD_X + i * CELL_SIZE - 2.f, BOARD_Y);
        vertical.setFillColor(sf::Color(60, 60, 60));
        w.draw(vertical);

        sf::RectangleShape horizontal(sf::Vector2f(3.f * CELL_SIZE, 4.f));
        horizontal.setPosition(BOARD_X, BOARD_Y + i * CELL_SIZE - 2.f);
        horizontal.setFillColor(sf::Color(60, 60, 60));
        w.draw(horizontal);
    }

    // Pions
    for (int i = 0; i < 9; ++i) {
        const float cx = BOARD_X + static_cast<float>(i % 3) * CELL_SIZE + CELL_SIZE / 2.f;
        const float cy = BOARD_Y + static_cast<float>(i / 3) * CELL_SIZE + CELL_SIZE / 2.f;

        if (grid_[i] == Cell::PLAYER) {
            for (float angle : {45.f, -45.f}) {
                sf::RectangleShape bar(sf::Vector2f(CELL_SIZE * 0.7f, 10.f));
                bar.setOrigin(CELL_SIZE * 0.35f, 5.f);
                bar.setPosition(cx, cy);
                bar.setRotation(angle);
                bar.setFillColor(sf::Color(200, 60, 60));
                w.draw(bar);
            }
        } else if (grid_[i] == Cell::COMPUTER) {
            sf::CircleShape ring(28.f);
            ring.setOrigin(28.f, 28.f);
            ring.setPosition(cx, cy);
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineColor(sf::Color(60, 90, 200));
            ring.setOutlineThickness(9.f);
            w.draw(ring);
        }
    }
}
