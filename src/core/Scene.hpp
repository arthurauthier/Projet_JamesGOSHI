#ifndef SCENE_HPP
#define SCENE_HPP

#pragma once

// Écran / état courant du jeu.
enum class Scene {
    MAIN,        // écran principal : la créature, le HUD et les boutons
    GAME_SELECT, // choix du mini-jeu à lancer
    MINIGAME,    // un mini-jeu est en cours (Chifoumi, Morpion)
    DEMO_HELP,   // page des raccourcis du mode démo
    GAME_OVER    // la créature est morte : la partie est perdue
};

#endif // SCENE_HPP
