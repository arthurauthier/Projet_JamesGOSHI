#ifndef SFX_HPP
#define SFX_HPP

#pragma once

// Identifiants des effets sonores du jeu.
// Chaque valeur correspond à un fichier son chargé par AudioManager.
enum class Sfx {
    // Interface
    CLICK,

    // Actions sur la créature
    FEED,
    CLEAN,
    PLAY,

    // Résultats des mini-jeux
    WIN,
    LOSE,
    DRAW,
    PLACE,      // pion posé (Morpion)

    // Alertes et état de la créature
    ALERT,      // besoin critique
    HAPPY,

    // Mode démo
    DEMO_ON,
    DEMO_OFF,

    // Évolution (selon EvolutionQuality)
    EVOLUTION_GOOD,
    EVOLUTION_NEUTRAL,
    EVOLUTION_BAD
};

#endif // SFX_HPP