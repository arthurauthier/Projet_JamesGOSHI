#ifndef RENDERER_HPP
#define RENDERER_HPP

#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "../creature/Creature.hpp"
#include "AnimatedSprite.hpp"
#include "AnimationType.hpp"
#include "Background.hpp"
#include "Button.hpp"
#include "ButtonPanel.hpp"
#include "HUD.hpp"
#include "TextureManager.hpp"

// Tout l'affichage de l'écran principal. Lit la créature sans jamais la modifier.
class Renderer {
public:
    // Charge la police ("font.ttf") et les images (.png) du dossier.
    // Renvoie false si un fichier manque : le jeu reste jouable avec des formes de remplacement.
    bool loadResources(const std::string& folder);

    void update(float dt, const Creature& c);

    void drawBackground(sf::RenderTarget& w);
    void drawCreature(sf::RenderTarget& w, const Creature& c);
    void drawHUD(sf::RenderTarget& w, const Creature& c);
    void drawButtons(sf::RenderTarget& w);
    void drawGameSelection(sf::RenderTarget& w);
    void drawDemoHelp(sf::RenderTarget& w) const;
    void drawGameOver(sf::RenderTarget& w);

    void onWindowResized(unsigned width, unsigned height);
    Button buttonAt(const sf::Vector2i& pos) const;
    void playAnimation(AnimationType a);
    void showMessage(const std::string& text);
    void setDemoActive(bool on);
    void setGameChoiceMode(bool enabled);
    void setDoomAvailable(bool available);
    void setDemoHelpMode(bool enabled);

    const sf::Font& getFont() const;
    bool hasTexture(const std::string& name) const;
    const sf::Texture& getTexture(const std::string& name) const;

private:
    void refreshSprite(const std::string& name);
    AnimationType effectiveAnimation(const Creature& c) const;
    void drawCenteredText(sf::RenderTarget& w, const std::string& text,
                          float x, float y, unsigned size, const sf::Color& color) const;

    TextureManager textures_;
    sf::Font font_;
    Background background_;
    AnimatedSprite creatureSprite_;
    HUD hud_;
    ButtonPanel buttonPanel_;

    std::string currentSprite_;
    AnimationType currentAnimation_ = AnimationType::IDLE;
    std::string message_;
    float messageTimer_ = 0.f;
    float animationTimer_ = 0.f;
    float time_ = 0.f;
    float windowW_ = 800.f;
    float windowH_ = 600.f;
    float creatureX_ = 400.f;
    float creatureBaseY_ = 475.f;
    float creatureHeight_ = 200.f;
    bool hasCreatureTexture_ = false;
    bool demoActive_ = false;
};

#endif // RENDERER_HPP
