Creation du repo git

cmake -B build
cmake --build build -j4
./build/Cesichi

cmake -B build
cmake --build build --target Tests
./build/Tests

## Mini-jeu Doom

Le bouton Doom apparaît dans le choix des mini-jeux uniquement pour l’adulte défavorable. Il lance le moteur DoomGeneric dans la fenêtre SFML existante, avec la campagne Freedoom Phase 1 (36 niveaux) par défaut. Pour jouer avec une copie de Doom que vous possédez, placez `doom.wad` ou `doom1.wad` dans `assets/doom/` : elle sera prioritaire. Les données Freedoom et leurs licences sont dans `assets/doom/`; la licence du moteur est dans `third_party/doomgeneric/LICENSE`.

Commandes : flèches pour se déplacer et tourner, Ctrl ou clic gauche pour tirer, Espace pour utiliser, Échap pour naviguer dans les menus, Ctrl + Retour arrière pour revenir à JAMESgoshi.
