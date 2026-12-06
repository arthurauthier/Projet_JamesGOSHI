#ifndef UTF8_HPP
#define UTF8_HPP

#pragma once

#include <SFML/System.hpp>
#include <string>

// Convertit une std::string UTF-8 (accents compris) en sf::String pour sf::Text.
inline sf::String utf8(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}

#endif // UTF8_HPP
