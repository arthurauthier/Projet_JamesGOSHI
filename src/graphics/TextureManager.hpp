#ifndef TEXTURE_MANAGER_HPP
#define TEXTURE_MANAGER_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

// Charge et conserve les textures, indexées par un nom ("baby", "sky", ...).
// Les textures ne bougent jamais en mémoire : les sprites peuvent les référencer.
class TextureManager {
public:
    bool load(const std::string& name, const std::string& path);
    bool has(const std::string& name) const;

    // Précondition : has(name). Lance std::out_of_range sinon.
    const sf::Texture& get(const std::string& name) const;

private:
    std::map<std::string, sf::Texture> textures_;
};

#endif // TEXTURE_MANAGER_HPP
