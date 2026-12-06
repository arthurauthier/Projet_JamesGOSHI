#include "TextureManager.hpp"

bool TextureManager::load(const std::string& name, const std::string& path) {
    if (!textures_[name].loadFromFile(path)) {
        textures_.erase(name);   // pas de texture vide dans la table
        return false;
    }
    return true;
}

bool TextureManager::has(const std::string& name) const {
    return textures_.find(name) != textures_.end();
}

const sf::Texture& TextureManager::get(const std::string& name) const {
    return textures_.at(name);
}
