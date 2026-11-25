#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#pragma once
#include <SFML/Audio.hpp>
#include <map>
#include <string>
#include <vector>

// Suppose qu'un fichier EvolutionStage.h définit :
// enum class EvolutionStage { BABY, GOOD_FORM, NEUTRAL_FORM, BAD_FORM };
#include "../creature/EvolutionStage.hpp"

enum class Sfx { CLICK, FEED, CLEAN, PLAY, WIN, LOSE, DRAW, PLACE, ALERT, HAPPY, DEMO_ON, DEMO_OFF,
                 EVOLUTION_GOOD, EVOLUTION_NEUTRAL, EVOLUTION_BAD };

class AudioManager {
public:
    AudioManager();

    // Charge tous les fichiers .wav du dossier (ex : "sons/"). Retourne false si un fichier manque.
    bool load(const std::string& folder);

    void play(Sfx s);
    void playEvolution(EvolutionStage stage);
    void playGameResult(bool won);
    void playDemo(bool on);

    void startMusic();
    void stopMusic();

    void setMuted(bool m);
    bool isMuted() const { return muted_; }
    void setVolume(float v); // 0 à 100

private:
    std::map<Sfx, sf::SoundBuffer> buffers_;
    std::vector<sf::Sound> pool_;   // plusieurs sons peuvent se chevaucher
    std::size_t nextSlot_ = 0;
    sf::Music music_;
    bool muted_ = false;
    float volume_ = 70.f;
};

#endif // AUDIO_MANAGER_HPP