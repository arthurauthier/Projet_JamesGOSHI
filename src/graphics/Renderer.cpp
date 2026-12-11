#include "Renderer.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>
#include <vector>

#include "../core/Config.hpp"
#include "Utf8.hpp"

namespace {
    constexpr float MESSAGE_DURATION  = 3.f;
    constexpr float ANIMATION_LENGTH  = 1.2f;

    sf::Color multiply(const sf::Color& a, const sf::Color& b) {
        return sf::Color(static_cast<sf::Uint8>(a.r * b.r / 255),
                         static_cast<sf::Uint8>(a.g * b.g / 255),
                         static_cast<sf::Uint8>(a.b * b.b / 255));
    }

    // Couleur de la forme de remplacement quand l'image du sprite est absente
    sf::Color placeholderColor(const Creature& c) {
        if (c.getStage() == EvolutionStage::BABY) return sf::Color(250, 220, 90);
        switch (c.getQuality()) {
            case EvolutionQuality::FAVORABLE:   return sf::Color(110, 210, 120);
            case EvolutionQuality::UNFAVORABLE: return sf::Color(170, 110, 200);
            default:                            return sf::Color(130, 170, 220);
        }
    }

    std::string deathSpriteName(const Creature& creature) {
        if (creature.getStage() == EvolutionStage::BABY) return "baby_dead";

        switch (creature.getQuality()) {
            case EvolutionQuality::FAVORABLE:   return "adult_good_dead";
            case EvolutionQuality::NEUTRAL:     return "adult_neutral_dead";
            case EvolutionQuality::UNFAVORABLE: return "adult_bad_dead";
            case EvolutionQuality::NONE:        return "";
        }
        return "";
    }
}

bool Renderer::loadResources(const std::string& folder) {
    bool ok = true;

    if (!font_.loadFromFile(folder + "/fonts/font.ttf")) {
        std::cerr << "Police introuvable : " << folder << "/fonts/font.ttf\n";
        ok = false;
    }

    const std::vector<std::string> names = {
        "baby", "adult_good", "adult_neutral", "adult_bad", "sky", "sky_sunset", "sky_night",
        "icon_happy", "icon_fed", "icon_clean", "icon_fit",
        "icon_sad", "icon_hungry", "icon_dirty", "icon_sick", "icon_dying",
        "btn_feed", "btn_clean", "btn_play", "btn_demo", "btn_shortcuts",
        "bnt_back", "bnt_chifoumi", "bnt_doom", "btn_morpion", "need",
        "btn_stone", "btn_papier", "btn_ciseaux"
    };
    for (const std::string& name : names) {
        const std::string path = folder + "/images/" + name + ".png";
        if (!textures_.load(name, path)) {
            std::cerr << "Image introuvable : " << path << "\n";
            ok = false;
        }
    }

    // Variantes facultatives : une image de mort par qualité d'adulte.
    const std::vector<std::pair<std::string, std::string>> deathSprites = {
        {"adult_good_dead", "adult_good_dead.png"},
        {"adult_neutral_dead", "adult_neutral_dead.png"},
        {"adult_bad_dead", "adult_bad_dead.png"},
        {"baby_dead", "adult_neutral_dead.png"}
    };
    for (const auto& sprite : deathSprites)
        textures_.load(sprite.first, folder + "/images/" + sprite.second);

    if (textures_.has("sky")) {
        background_.setTextures(
            textures_.get("sky"),
            textures_.has("sky_sunset") ? &textures_.get("sky_sunset") : nullptr,
            textures_.has("sky_night") ? &textures_.get("sky_night") : nullptr);
        if (!background_.setDayAnimation(folder + "/images/sky_day_animation")) {
            std::cerr << "Animation du ciel de jour introuvable : image fixe utilisée.\n";
        }
        if (!background_.setSunsetAnimation(folder + "/images/sky_sunset_animation")) {
            std::cerr << "Animation du coucher de soleil introuvable : image fixe utilisée.\n";
        }
        if (!background_.setNightAnimation(folder + "/images/sky_night_animation")) {
            std::cerr << "Animation du ciel de nuit introuvable : image fixe utilisée.\n";
        }
    }
    hud_.setFont(font_);
    hud_.setTextures(textures_);
    buttonPanel_.setFont(font_);
    if (textures_.has("btn_feed"))      buttonPanel_.setButtonTexture(Button::FEED, textures_.get("btn_feed"));
    if (textures_.has("btn_clean"))     buttonPanel_.setButtonTexture(Button::CLEAN, textures_.get("btn_clean"));
    if (textures_.has("btn_play"))      buttonPanel_.setButtonTexture(Button::PLAY, textures_.get("btn_play"));
    if (textures_.has("btn_demo"))      buttonPanel_.setButtonTexture(Button::DEMO, textures_.get("btn_demo"));
    if (textures_.has("btn_shortcuts")) buttonPanel_.setButtonTexture(Button::SHORTCUTS, textures_.get("btn_shortcuts"));
    if (textures_.has("bnt_chifoumi"))  buttonPanel_.setButtonTexture(Button::CHIFOUMI, textures_.get("bnt_chifoumi"));
    if (textures_.has("btn_morpion"))   buttonPanel_.setButtonTexture(Button::MORPION, textures_.get("btn_morpion"));
    if (textures_.has("bnt_back"))      buttonPanel_.setButtonTexture(Button::BACK, textures_.get("bnt_back"));
    if (textures_.has("bnt_doom"))      buttonPanel_.setButtonTexture(Button::DOOM, textures_.get("bnt_doom"));
    onWindowResized(static_cast<unsigned>(WINDOW_W), static_cast<unsigned>(WINDOW_H));

    currentSprite_.clear();   // force la mise à jour du sprite au prochain update()
    return ok;
}

void Renderer::update(float dt, const Creature& c) {
    time_ += dt;
    background_.updateTime(time_);

    if (messageTimer_ > 0.f) messageTimer_ -= dt;
    if (animationTimer_ > 0.f) {
        animationTimer_ -= dt;
        if (animationTimer_ <= 0.f) currentAnimation_ = AnimationType::IDLE;
    }

    std::string spriteName = c.spriteName();
    if (c.hasState(CreatureState::DYING)) {
        const std::string deadSprite = deathSpriteName(c);
        if (!deadSprite.empty() && textures_.has(deadSprite)) spriteName = deadSprite;
    }
    if (spriteName != currentSprite_) refreshSprite(spriteName);
    creatureSprite_.update(dt);
}

void Renderer::refreshSprite(const std::string& name) {
    currentSprite_ = name;
    hasCreatureTexture_ = textures_.has(name);
    if (!hasCreatureTexture_) return;

    // Planche d'images carrées alignées horizontalement ; une seule image sinon.
    const sf::Texture& tex = textures_.get(name);
    const int w = static_cast<int>(tex.getSize().x);
    const int h = static_cast<int>(tex.getSize().y);
    const int frameW = (h > 0 && w % h == 0) ? h : w;

    creatureSprite_.setTexture(tex);
    creatureSprite_.setFrames(w / frameW, frameW, h);
    const float displayedHeight = (name == "baby_dead") ? creatureHeight_ * 0.65f : creatureHeight_;
    creatureSprite_.setScale(displayedHeight / static_cast<float>(h));
}

AnimationType Renderer::effectiveAnimation(const Creature& c) const {
    if (currentAnimation_ != AnimationType::IDLE) return currentAnimation_;
    // La maladie et la mort n'appliquent aucun effet visuel au sprite.
    if (c.hasState(CreatureState::DYING) || c.hasState(CreatureState::SICK))
        return AnimationType::IDLE;
    if (c.hasState(CreatureState::SAD))  return AnimationType::SAD;
    return AnimationType::IDLE;
}

void Renderer::drawBackground(sf::RenderTarget& w) {
    background_.draw(w);
}

void Renderer::drawCreature(sf::RenderTarget& w, const Creature& c) {
    std::string spriteName = c.spriteName();
    if (c.hasState(CreatureState::DYING)) {
        const std::string deadSprite = deathSpriteName(c);
        if (!deadSprite.empty() && textures_.has(deadSprite)) spriteName = deadSprite;
    }
    if (spriteName != currentSprite_) refreshSprite(spriteName);

    const float moveScale = windowH_ / 600.f;
    sf::Vector2f offset(0.f, 0.f);
    sf::Color tint = sf::Color::White;

    switch (effectiveAnimation(c)) {
        case AnimationType::IDLE:
            offset.y = std::sin(time_ * 2.f) * 4.f * moveScale;
            break;
        case AnimationType::EATING:
            offset.y = -std::fabs(std::sin(time_ * 10.f)) * 12.f * moveScale;
            break;
        case AnimationType::WASHING:
            offset.x = std::sin(time_ * 25.f) * 8.f * moveScale;
            break;
        case AnimationType::PLAYING:
            offset.y = -std::fabs(std::sin(time_ * 8.f)) * 30.f * moveScale;
            break;
        case AnimationType::SAD:
        case AnimationType::SICK:
            // Les états triste et malade gardent les couleurs d'origine du sprite.
            break;
    }

    const float x = creatureX_ + offset.x;
    const float y = creatureBaseY_ + offset.y;

    if (hasCreatureTexture_) {
        creatureSprite_.setPosition(x, y);
        creatureSprite_.setColor(tint);
        creatureSprite_.draw(w);
    } else {
        const float bodyRadius = creatureHeight_ * 0.4f;
        sf::CircleShape body(bodyRadius);
        body.setOrigin(bodyRadius, bodyRadius * 2.f);   // bas du cercle = position des pieds
        body.setPosition(x, y);
        body.setFillColor(multiply(placeholderColor(c), tint));
        w.draw(body);

        for (float dx : {-bodyRadius * 0.31f, bodyRadius * 0.31f}) {
            sf::CircleShape eye(bodyRadius * 0.1f);
            eye.setOrigin(eye.getRadius(), eye.getRadius());
            eye.setPosition(x + dx, y - bodyRadius * 1.25f);
            eye.setFillColor(sf::Color::Black);
            w.draw(eye);
        }
    }

    const std::string stage = (c.getStage() == EvolutionStage::BABY) ? "Bébé" : "Adulte";
    const unsigned labelSize = static_cast<unsigned>(std::max(14.f, windowH_ * 0.033f));
    drawCenteredText(w, c.getName() + " - " + stage, creatureX_, windowH_ * 0.75f, labelSize, sf::Color::White);
}

void Renderer::drawHUD(sf::RenderTarget& w, const Creature& c) {
    hud_.update(c);
    hud_.draw(w);

    if (messageTimer_ > 0.f) {
        const float mainBtnH = windowH_ * 0.16f;
        const float mainTop = windowH_ - mainBtnH - windowH_ * 0.06f;
        const float messageY = mainTop - windowH_ * 0.035f;
        drawCenteredText(w, message_, windowW_ / 2.f, messageY,
                         static_cast<unsigned>(std::max(14.f, windowH_ * 0.037f)), sf::Color::White);
    }

    if (demoActive_)
        drawCenteredText(w, "MODE DÉMO", windowW_ / 2.f, windowH_ * 0.02f,
                         static_cast<unsigned>(std::max(14.f, windowH_ * 0.033f)), sf::Color(255, 90, 90));
}

void Renderer::drawButtons(sf::RenderTarget& w) {
    buttonPanel_.draw(w);
}

void Renderer::drawGameSelection(sf::RenderTarget& w) {
    drawCenteredText(w, "Choisis un mini-jeu", windowW_ / 2.f, windowH_ * 0.30f,
                     static_cast<unsigned>(std::max(20.f, windowH_ * 0.06f)), sf::Color::White);
    drawCenteredText(w, "Clique sur le jeu auquel tu veux jouer", windowW_ / 2.f, windowH_ * 0.38f,
                     static_cast<unsigned>(std::max(12.f, windowH_ * 0.033f)), sf::Color::White);
    buttonPanel_.draw(w);
}

void Renderer::drawDemoHelp(sf::RenderTarget& w) const {
    const float x = windowW_ / 2.f;
    drawCenteredText(w, "Raccourcis clavier - mode démo", x, windowH_ * 0.12f,
                     static_cast<unsigned>(std::max(18.f, windowH_ * 0.053f)), sf::Color::White);
    drawCenteredText(w, "Besoins (variation de 20 points)", x, windowH_ * 0.22f,
                     static_cast<unsigned>(std::max(14.f, windowH_ * 0.037f)), sf::Color(255, 220, 100));
    drawCenteredText(w, "Faim : A augmente / Q diminue", x, windowH_ * 0.28f,
                     static_cast<unsigned>(std::max(12.f, windowH_ * 0.033f)), sf::Color::White);
    drawCenteredText(w, "Propreté : Z augmente / S diminue", x, windowH_ * 0.34f,
                     static_cast<unsigned>(std::max(12.f, windowH_ * 0.033f)), sf::Color::White);
    drawCenteredText(w, "Humeur : E augmente / D diminue", x, windowH_ * 0.40f,
                     static_cast<unsigned>(std::max(12.f, windowH_ * 0.033f)), sf::Color::White);
    drawCenteredText(w, "F : remplir tous les besoins    G : besoins presque vides", x, windowH_ * 0.48f,
                     static_cast<unsigned>(std::max(11.f, windowH_ * 0.03f)), sf::Color::White);
    drawCenteredText(w, "K : mort immédiate", x, windowH_ * 0.53f,
                     static_cast<unsigned>(std::max(11.f, windowH_ * 0.03f)), sf::Color::White);
    drawCenteredText(w, "1 : bébé    2 : évolution favorable", x, windowH_ * 0.61f,
                     static_cast<unsigned>(std::max(11.f, windowH_ * 0.03f)), sf::Color::White);
    drawCenteredText(w, "3 : évolution neutre    4 : évolution défavorable", x, windowH_ * 0.66f,
                     static_cast<unsigned>(std::max(11.f, windowH_ * 0.03f)), sf::Color::White);
    drawCenteredText(w, "5 : évolution selon les besoins actuels", x, windowH_ * 0.71f,
                     static_cast<unsigned>(std::max(11.f, windowH_ * 0.03f)), sf::Color::White);
    drawCenteredText(w, "F1 : activer ou désactiver le mode démo", x, windowH_ * 0.78f,
                     static_cast<unsigned>(std::max(11.f, windowH_ * 0.03f)), sf::Color(255, 220, 100));
    buttonPanel_.draw(w);
}

void Renderer::drawGameOver(sf::RenderTarget& w) {
    sf::RectangleShape overlay(sf::Vector2f(windowW_, windowH_));
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    w.draw(overlay);

    drawCenteredText(w, "Votre créature est morte...", windowW_ / 2.f, windowH_ * 0.43f,
                     static_cast<unsigned>(std::max(22.f, windowH_ * 0.067f)), sf::Color::White);
    drawCenteredText(w, "Entrée ou clic : recommencer", windowW_ / 2.f, windowH_ * 0.55f,
                     static_cast<unsigned>(std::max(14.f, windowH_ * 0.037f)), sf::Color::White);
}

void Renderer::onWindowResized(unsigned width, unsigned height) {
    windowW_ = static_cast<float>(width);
    windowH_ = static_cast<float>(height);
    creatureX_ = windowW_ / 2.f;
    creatureBaseY_ = windowH_ * 0.73f;
    creatureHeight_ = windowH_ * 0.33f;

    buttonPanel_.layout(windowW_, windowH_);
    background_.setTargetSize(windowW_, windowH_);
    hud_.layout(windowW_, windowH_);

    if (hasCreatureTexture_ && textures_.has(currentSprite_)) {
        const sf::Texture& tex = textures_.get(currentSprite_);
        const int h = static_cast<int>(tex.getSize().y);
        if (h > 0) {
            const float displayedHeight = (currentSprite_ == "baby_dead") ? creatureHeight_ * 0.65f : creatureHeight_;
            creatureSprite_.setScale(displayedHeight / static_cast<float>(h));
        }
    }
}

Button Renderer::buttonAt(const sf::Vector2i& pos) const {
    return buttonPanel_.buttonAt(pos);
}

void Renderer::playAnimation(AnimationType a) {
    currentAnimation_ = a;
    animationTimer_ = (a == AnimationType::IDLE) ? 0.f : ANIMATION_LENGTH;
}

void Renderer::showMessage(const std::string& text) {
    message_ = text;
    messageTimer_ = MESSAGE_DURATION;
}

void Renderer::setDemoActive(bool on) {
    demoActive_ = on;
    buttonPanel_.setDemoActive(on);
}

void Renderer::setGameChoiceMode(bool enabled) {
    buttonPanel_.setGameChoiceMode(enabled);
}

void Renderer::setDoomAvailable(bool available) {
    buttonPanel_.setDoomAvailable(available);
}

void Renderer::setDemoHelpMode(bool enabled) {
    buttonPanel_.setHelpMode(enabled);
}

const sf::Font& Renderer::getFont() const {
    return font_;
}

bool Renderer::hasTexture(const std::string& name) const {
    return textures_.has(name);
}

const sf::Texture& Renderer::getTexture(const std::string& name) const {
    return textures_.get(name);
}

void Renderer::drawCenteredText(sf::RenderTarget& w, const std::string& text,
                                float x, float y, unsigned size, const sf::Color& color) const {
    sf::Text t(utf8(text), font_, size);
    t.setFillColor(color);
    t.setOutlineColor(sf::Color::Black);
    t.setOutlineThickness(2.f);

    const sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    t.setPosition(x, y);
    w.draw(t);
}
