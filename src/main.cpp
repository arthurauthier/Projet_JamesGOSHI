#include "core/Game.hpp"

int main() {
    Game game;     // crée la fenêtre, la créature, charge les sons...
    game.run();    // boucle principale : événements, mise à jour, affichage
    return 0;
}