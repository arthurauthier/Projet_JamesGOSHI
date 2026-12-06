#include "AudioManager.hpp"
#include <iostream>
#include <algorithm>

AudioManager::AudioManager() : pool_(8) {}

bool AudioManager::load(const std::string& folder) {
    const std::map<Sfx, std::string> files = {
        {Sfx::CLICK, "clic_bouton.wav"},
        {Sfx::FEED, "nourrir.wav"},
        {Sfx::CLEAN, "nettoyer.wav"},
        {Sfx::PLAY, "jouer.wav"},
        {Sfx::WIN, "victoire.wav"},
        {Sfx::LOSE, "defaite.wav"},
        {Sfx::DRAW, "egalite.wav"},
        {Sfx::PLACE, "placer_pion.wav"},
        {Sfx::ALERT, "alerte_besoin.wav"},
        {Sfx::HAPPY, "creature_heureuse.wav"},
        {Sfx::DEMO_ON, "demo_on.wav"},
        {Sfx::DEMO_OFF, "demo_off.wav"},
        {Sfx::EVOLUTION_GOOD, "evolution_favorable.wav"},
        {Sfx::EVOLUTION_NEUTRAL, "evolution_neutre.wav"},
        {Sfx::EVOLUTION_BAD, "evolution_defavorable.wav"},
    };

    bool ok = true;
    for (const auto& [sfx, name] : files) {
        if (!buffers_[sfx].loadFromFile(folder + "/" + name)) {
            std::cerr << "Son introuvable : " << folder << "/" << name << "\n";
            buffers_.erase(sfx);   // évite de jouer un buffer vide
            ok = false;
        }
    }

    if (!music_.openFromFile(folder + "/musique_fond.wav")) {
        std::cerr << "Musique introuvable : " << folder << "/musique_fond.wav\n";
        ok = false;
    }
    music_.setLoop(true);
    music_.setVolume(volume_ * 0.5f); // musique plus discrète que les effets
    return ok;
}

void AudioManager::play(Sfx s) {
    if (muted_) return;
    auto it = buffers_.find(s);
    if (it == buffers_.end()) return;

    sf::Sound& slot = pool_[nextSlot_];
    nextSlot_ = (nextSlot_ + 1) % pool_.size();
    slot.setBuffer(it->second);
    slot.setVolume(volume_);
    slot.play();
}

void AudioManager::playEvolution(EvolutionQuality q) {
    switch (q) {
        case EvolutionQuality::FAVORABLE:   play(Sfx::EVOLUTION_GOOD);    break;
        case EvolutionQuality::NEUTRAL:     play(Sfx::EVOLUTION_NEUTRAL); break;
        case EvolutionQuality::UNFAVORABLE: play(Sfx::EVOLUTION_BAD);     break;
        case EvolutionQuality::NONE:        break;   // pas de son d'évolution
    }
}

void AudioManager::setMuted(bool m) {
    muted_ = m;
    if (muted_) {
        music_.pause();
    } else if (music_.getStatus() == sf::Music::Paused) {
        music_.play();   // reprend seulement si elle était en pause
    }
}

void AudioManager::setVolume(float v) {
    volume_ = std::clamp(v, 0.f, 100.f);
    music_.setVolume(volume_ * 0.5f);
}

void AudioManager::playGameResult(bool won) {
    play(won ? Sfx::WIN : Sfx::LOSE);
}

void AudioManager::playDemo(bool on) {
    play(on ? Sfx::DEMO_ON : Sfx::DEMO_OFF);
}

void AudioManager::startMusic() {
    if (!muted_ && music_.getStatus() != sf::Music::Playing) music_.play();
}

void AudioManager::stopMusic() {
    music_.stop();
}

