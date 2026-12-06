#include <cassert>
#include <iostream>
#include "creature/Need.hpp"
#include "core/GameClock.hpp"

void testNeedDecay() {
    Need n("faim", 1.0f, 50.0f);        // nom, decayRate, startValue
    n.decay(10.0f);
    assert(n.getValue() == 40.0f);
    std::cout << "[OK] testNeedDecay" << std::endl;
}

void testNeedBornes() {
    Need n("faim", 1.0f, 5.0f);
    n.decay(100.0f);
    assert(n.isEmpty());                // ne descend pas sous 0
    n.increase(1000.0f);
    assert(n.isAlmostFull());           // ne dépasse pas le max
    std::cout << "[OK] testNeedBornes" << std::endl;
}

void testGameClock() {
    GameClock c(2.0f);                  // vitesse x2
    assert(c.tick(1.0f) == 2.0f);
    c.pause();
    assert(c.isPaused());
    c.resume();
    assert(!c.isPaused());
    std::cout << "[OK] testGameClock" << std::endl;
}

void lancerTests() {
    std::cout << "=== Lancement des tests ===" << std::endl;
    testNeedDecay();
    testNeedBornes();
    testGameClock();
    std::cout << "=== Tous les tests sont passes ! ===" << std::endl;
}

int main() {
    lancerTests();
    return 0;
}