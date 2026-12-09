#include "DoomMiniGame.hpp"

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <set>
#include <string>
#include <thread>
#include <vector>

extern "C" {
#include "doomgeneric.h"
#include "doomkeys.h"
}

namespace {
    struct DoomRuntime {
        sf::Texture frame;
        std::vector<sf::Uint8> rgba;
        std::deque<std::pair<int, unsigned char>> keyQueue;
        std::set<unsigned char> heldKeys;
        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        std::string wadPath;
        bool frameReady = false;
        bool initialized = false;
    };

    DoomRuntime& runtime() {
        static DoomRuntime instance;
        return instance;
    }

    void queueKey(int pressed, unsigned char key) {
        if (key == 0) return;

        DoomRuntime& state = runtime();
        state.keyQueue.emplace_back(pressed, key);
        if (pressed) state.heldKeys.insert(key);
        else state.heldKeys.erase(key);
    }

    unsigned char toDoomKey(sf::Keyboard::Key key) {
        using Key = sf::Keyboard::Key;

        switch (key) {
            case Key::Escape:    return KEY_ESCAPE;
            case Key::Return:    return KEY_ENTER;
            case Key::BackSpace: return KEY_BACKSPACE;
            case Key::Tab:       return KEY_TAB;
            case Key::Space:     return KEY_USE;
            case Key::LControl:
            case Key::RControl:  return KEY_FIRE;
            case Key::LShift:
            case Key::RShift:   return KEY_RSHIFT;
            case Key::LAlt:
            case Key::RAlt:     return KEY_LALT;
            case Key::Left:      return KEY_LEFTARROW;
            case Key::Right:     return KEY_RIGHTARROW;
            case Key::Up:        return KEY_UPARROW;
            case Key::Down:      return KEY_DOWNARROW;
            case Key::F1:        return KEY_F1;
            case Key::F2:        return KEY_F2;
            case Key::F3:        return KEY_F3;
            case Key::F4:        return KEY_F4;
            case Key::F5:        return KEY_F5;
            case Key::F6:        return KEY_F6;
            case Key::F7:        return KEY_F7;
            case Key::F8:        return KEY_F8;
            case Key::F9:        return KEY_F9;
            case Key::F10:       return KEY_F10;
            case Key::F11:       return KEY_F11;
            case Key::F12:       return KEY_F12;
            case Key::Add:       return KEYP_PLUS;
            case Key::Subtract:  return KEYP_MINUS;
            case Key::Multiply:  return KEYP_MULTIPLY;
            case Key::Divide:    return KEYP_DIVIDE;
            default: break;
        }

        if (key >= Key::A && key <= Key::Z)
            return static_cast<unsigned char>('a' + (key - Key::A));
        if (key >= Key::Num0 && key <= Key::Num9)
            return static_cast<unsigned char>('0' + (key - Key::Num0));

        return 0;
    }

    bool initializeDoom() {
        DoomRuntime& state = runtime();
        if (state.initialized) return true;

        const std::filesystem::path wadDirectory = std::filesystem::path("assets") / "doom";
        const std::array<std::filesystem::path, 3> candidates = {
            wadDirectory / "doom.wad",
            wadDirectory / "doom1.wad",
            wadDirectory / "freedoom1.wad"
        };
        const auto wad = std::find_if(candidates.begin(), candidates.end(),
                                      [](const auto& candidate) { return std::filesystem::exists(candidate); });
        if (wad == candidates.end()) return false;

        state.wadPath = std::filesystem::absolute(*wad).string();
        static char executable[] = "JAMESgoshi";
        static char iwadOption[] = "-iwad";
        static char* arguments[] = { executable, iwadOption, nullptr };
        arguments[2] = state.wadPath.data();

        doomgeneric_Create(3, arguments);
        state.initialized = state.frameReady;
        return state.initialized;
    }

    void tickDoom() {
        if (runtime().initialized) doomgeneric_Tick();
    }

    void releaseAllKeys() {
        DoomRuntime& state = runtime();
        for (unsigned char key : state.heldKeys)
            state.keyQueue.emplace_back(0, key);
        state.heldKeys.clear();
    }

    const sf::Texture* doomTexture() {
        const DoomRuntime& state = runtime();
        return state.frameReady ? &state.frame : nullptr;
    }
}

extern "C" void DG_Init() {
    DoomRuntime& state = runtime();
    state.frameReady = state.frame.create(DOOMGENERIC_RESX, DOOMGENERIC_RESY);
    state.frame.setSmooth(false);
    state.rgba.resize(static_cast<std::size_t>(DOOMGENERIC_RESX) * DOOMGENERIC_RESY * 4);
}

extern "C" void DG_DrawFrame() {
    DoomRuntime& state = runtime();
    if (!state.frameReady || DG_ScreenBuffer == nullptr) return;

    const std::size_t pixelCount = static_cast<std::size_t>(DOOMGENERIC_RESX) * DOOMGENERIC_RESY;
    for (std::size_t i = 0; i < pixelCount; ++i) {
        const std::uint32_t pixel = static_cast<std::uint32_t>(DG_ScreenBuffer[i]);
        state.rgba[i * 4]     = static_cast<sf::Uint8>((pixel >> 16) & 0xff);
        state.rgba[i * 4 + 1] = static_cast<sf::Uint8>((pixel >> 8) & 0xff);
        state.rgba[i * 4 + 2] = static_cast<sf::Uint8>(pixel & 0xff);
        state.rgba[i * 4 + 3] = 255;
    }
    state.frame.update(state.rgba.data());
}

extern "C" void DG_SleepMs(std::uint32_t ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

extern "C" std::uint32_t DG_GetTicksMs() {
    const auto elapsed = std::chrono::steady_clock::now() - runtime().start;
    return static_cast<std::uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count());
}

extern "C" int DG_GetKey(int* pressed, unsigned char* key) {
    DoomRuntime& state = runtime();
    if (state.keyQueue.empty()) return 0;

    *pressed = state.keyQueue.front().first;
    *key = state.keyQueue.front().second;
    state.keyQueue.pop_front();
    return 1;
}

extern "C" void DG_SetWindowTitle(const char*) {
}

DoomMiniGame::DoomMiniGame()
    : ready_(initializeDoom())
{
}

void DoomMiniGame::handleClick(int, int) {
    if (ready_ && !finished_) {
        queueKey(1, KEY_FIRE);
        queueKey(0, KEY_FIRE);
    }
}

void DoomMiniGame::update(float) {
    if (ready_ && !finished_) tickDoom();
}

bool DoomMiniGame::isFinished() const {
    return finished_;
}

bool DoomMiniGame::hasPlayerWon() const {
    return false;
}

bool DoomMiniGame::affectsCreatureOnFinish() const {
    return false;
}

bool DoomMiniGame::drawsOwnBackground() const {
    return true;
}

bool DoomMiniGame::handlesKeyboard() const {
    return true;
}

void DoomMiniGame::handleKeyPressed(sf::Keyboard::Key key) {
    if (!ready_ || finished_) return;
    if (key == sf::Keyboard::LControl) leftControlHeld_ = true;
    if (key == sf::Keyboard::RControl) rightControlHeld_ = true;
    if (key == sf::Keyboard::BackSpace && (leftControlHeld_ || rightControlHeld_)) {
        finished_ = true;
        releaseAllKeys();
        leftControlHeld_ = false;
        rightControlHeld_ = false;
        return;
    }
    queueKey(1, toDoomKey(key));
}

void DoomMiniGame::handleKeyReleased(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::LControl) leftControlHeld_ = false;
    if (key == sf::Keyboard::RControl) rightControlHeld_ = false;
    if (!ready_ || finished_) return;
    queueKey(0, toDoomKey(key));
}

void DoomMiniGame::draw(sf::RenderTarget& w) const {
    const sf::View& view = w.getView();
    const sf::Vector2f viewSize = view.getSize();
    const sf::Vector2f viewCenter = view.getCenter();
    const sf::Vector2f viewTopLeft(viewCenter.x - viewSize.x / 2.f,
                                   viewCenter.y - viewSize.y / 2.f);
    const sf::Texture* texture = doomTexture();
    if (!ready_ || texture == nullptr) {
        drawCenteredText(w, "Doom est indisponible : fichier de jeu introuvable.",
                         viewCenter.x, viewCenter.y - 20.f, 20, sf::Color::White);
        drawCenteredText(w, "Échap : retour au jeu", viewCenter.x, viewCenter.y + 25.f,
                         18, sf::Color::White);
        return;
    }

    sf::Sprite frame(*texture);
    const sf::Vector2u frameSize = texture->getSize();
    const sf::Vector2u targetSize = w.getSize();
    const sf::FloatRect viewport = view.getViewport();
    const float viewportPixelWidth = static_cast<float>(targetSize.x) * viewport.width;
    const float viewportPixelHeight = static_cast<float>(targetSize.y) * viewport.height;
    const float pixelsPerViewX = viewportPixelWidth / viewSize.x;
    const float pixelsPerViewY = viewportPixelHeight / viewSize.y;
    const float pixelScale = std::min(viewportPixelWidth / static_cast<float>(frameSize.x),
                                      viewportPixelHeight / static_cast<float>(frameSize.y));
    const float scaleX = pixelScale / pixelsPerViewX;
    const float scaleY = pixelScale / pixelsPerViewY;

    frame.setOrigin(static_cast<float>(frameSize.x) / 2.f,
                    static_cast<float>(frameSize.y) / 2.f);
    frame.setScale(scaleX, scaleY);
    frame.setPosition(viewCenter);
    w.draw(frame);

    constexpr float HELP_BAR_HEIGHT = 52.f;
    sf::RectangleShape helpBar(sf::Vector2f(viewSize.x, HELP_BAR_HEIGHT));
    helpBar.setPosition(viewTopLeft.x, viewTopLeft.y + viewSize.y - HELP_BAR_HEIGHT);
    helpBar.setFillColor(sf::Color(0, 0, 0, 190));
    w.draw(helpBar);
    drawCenteredText(w, "Flèches : bouger / tourner    Ctrl : tirer    Espace : utiliser",
                     viewCenter.x, viewTopLeft.y + viewSize.y - HELP_BAR_HEIGHT / 2.f - 10.f,
                     14, sf::Color::White);
    drawCenteredText(w, "Échap : menus    Ctrl + Retour arrière : revenir à JAMESgoshi",
                     viewCenter.x, viewTopLeft.y + viewSize.y - HELP_BAR_HEIGHT / 2.f + 10.f,
                     14, sf::Color::White);
}

bool DoomMiniGame::isReady() const {
    return ready_;
}
