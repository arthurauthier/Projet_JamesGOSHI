#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#pragma once

#include <SFML/Audio.hpp>
#include <cstddef>
#include <map>
#include <string>
#include <vector>

#include "Sfx.hpp"
#include "../creature/EvolutionQuality.hpp"

class AudioManager {
public:
    AudioManager();

    // Charge tous les fichiers .wav du dossier (ex : "assets/sons").
    // Retourne false si un fichier manque.
    bool load(const std::string& folder);

    void play(Sfx s);
    void playEvolution(EvolutionQuality q);
    void playGameResult(bool won);
    void playDemo(bool on);

    void startMusic();
    void stopMusic();

    void setMuted(bool m);
    bool isMuted() const { return muted_; }
    void setVolume(float v);   // 0 à 100

private:
    std::map<Sfx, sf::SoundBuffer> buffers_;
    std::vector<sf::Sound> pool_;   // plusieurs sons peuvent se chevaucher
    std::size_t nextSlot_ = 0;
    sf::Music music_;
    bool muted_ = false;
    float volume_ = 70.f;
};

#endif // AUDIO_MANAGER_HPP