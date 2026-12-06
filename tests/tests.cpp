#include <cassert>
#include <cmath>
#include <iostream>

#include "creature/Need.hpp"
#include "core/GameClock.hpp"

namespace {
    bool almostEqual(float a, float b) {
        return std::fabs(a - b) < 0.001f;
    }
}

void testNeedDecay() {
    Need n("faim", 1.0f, 50.0f);
    n.decay(10.0f);
    assert(almostEqual(n.getValue(), 40.0f));
    std::cout << "[OK] testNeedDecay\n";
}

void testNeedBounds() {
    Need n("faim", 1.0f, 5.0f);
    n.decay(100.0f);
    assert(n.isEmpty());
    n.increase(1000.0f);
    assert(almostEqual(n.getValue(), 100.0f));
    assert(n.isAlmostFull());
    std::cout << "[OK] testNeedBounds\n";
}

void testNeedConstructorClampsInitialValue() {
    Need belowZero("faim", 1.0f, -10.0f);
    Need aboveMaximum("faim", 1.0f, 150.0f);
    assert(almostEqual(belowZero.getValue(), 0.0f));
    assert(almostEqual(aboveMaximum.getValue(), 100.0f));
    std::cout << "[OK] testNeedConstructorClampsInitialValue\n";
}

void testNeedIncrease() {
    Need n("bonheur", 0.0f, 70.0f);
    n.increase(15.0f);
    assert(almostEqual(n.getValue(), 85.0f));
    n.increase(30.0f);
    assert(almostEqual(n.getValue(), 100.0f));
    std::cout << "[OK] testNeedIncrease\n";
}

void testNeedSetValueClamps() {
    Need n("proprete", 0.0f, 50.0f);
    n.setValue(-5.0f);
    assert(almostEqual(n.getValue(), 0.0f));
    n.setValue(42.5f);
    assert(almostEqual(n.getValue(), 42.5f));
    n.setValue(110.0f);
    assert(almostEqual(n.getValue(), 100.0f));
    std::cout << "[OK] testNeedSetValueClamps\n";
}

void testNeedRatioAndName() {
    Need n("bonheur", 0.0f, 75.0f);
    assert(almostEqual(n.getRatio(), 0.75f));
    assert(n.getName() == "bonheur");
    std::cout << "[OK] testNeedRatioAndName\n";
}

void testNeedThresholds() {
    Need n("faim", 0.0f, 90.0f);
    assert(n.isAlmostFull());
    assert(!n.isAlmostEmpty());

    n.setValue(89.0f);
    assert(!n.isAlmostFull());
    n.setValue(25.0f);
    assert(n.isAlmostEmpty());
    assert(!n.isEmpty());
    n.setValue(24.0f);
    assert(n.isAlmostEmpty());
    std::cout << "[OK] testNeedThresholds\n";
}

void testGameClockSpeedAndTick() {
    GameClock c(2.0f);
    assert(almostEqual(c.tick(1.0f), 2.0f));
    assert(almostEqual(c.getElapsed(), 2.0f));
    c.setSpeed(0.5f);
    assert(almostEqual(c.tick(2.0f), 1.0f));
    assert(almostEqual(c.getElapsed(), 3.0f));
    std::cout << "[OK] testGameClockSpeedAndTick\n";
}

void testGameClockPause() {
    GameClock c;
    c.tick(1.0f);
    c.pause();
    assert(c.isPaused());
    assert(almostEqual(c.tick(5.0f), 0.0f));
    assert(almostEqual(c.getElapsed(), 1.0f));
    c.resume();
    assert(!c.isPaused());
    assert(almostEqual(c.tick(1.0f), 1.0f));
    std::cout << "[OK] testGameClockPause\n";
}

void testGameClockClampsNegativeSpeed() {
    GameClock c(1.0f);
    c.setSpeed(-2.0f);
    assert(almostEqual(c.getSpeed(), 0.0f));
    assert(almostEqual(c.tick(3.0f), 0.0f));
    assert(almostEqual(c.getElapsed(), 0.0f));
    std::cout << "[OK] testGameClockClampsNegativeSpeed\n";
}

void testGameClockClampsElapsed() {
    GameClock c;
    c.setElapsed(-10.0f);
    assert(almostEqual(c.getElapsed(), 0.0f));
    c.setElapsed(12.5f);
    assert(almostEqual(c.getElapsed(), 12.5f));
    std::cout << "[OK] testGameClockClampsElapsed\n";
}

void testGameClockIgnoresNegativeDelta() {
    GameClock c(2.0f);
    assert(almostEqual(c.tick(-4.0f), 0.0f));
    assert(almostEqual(c.getElapsed(), 0.0f));
    std::cout << "[OK] testGameClockIgnoresNegativeDelta\n";
}

void testGameClockReset() {
    GameClock c(3.0f);
    c.tick(2.0f);
    c.pause();
    c.reset();
    assert(almostEqual(c.getElapsed(), 0.0f));
    assert(!c.isPaused());
    assert(almostEqual(c.getSpeed(), 3.0f));
    assert(almostEqual(c.tick(1.0f), 3.0f));
    std::cout << "[OK] testGameClockReset\n";
}

void lancerTests() {
    std::cout << "=== Lancement des tests ===\n";
    testNeedDecay();
    testNeedBounds();
    testNeedConstructorClampsInitialValue();
    testNeedIncrease();
    testNeedSetValueClamps();
    testNeedRatioAndName();
    testNeedThresholds();
    testGameClockSpeedAndTick();
    testGameClockPause();
    testGameClockClampsNegativeSpeed();
    testGameClockClampsElapsed();
    testGameClockIgnoresNegativeDelta();
    testGameClockReset();
    std::cout << "=== Tous les tests sont passes ! (13) ===\n";
}

int main() {
    lancerTests();
    return 0;
}
