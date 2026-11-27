#pragma once
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include "Character.h"

class DebugMenu
{
public:
    DebugMenu();
    ~DebugMenu();

    void Open(const sf::Vector2i& v2GameWindowPos, const sf::Vector2u& v2GameWindowSize);
    void Close();
    bool ProcessEvents(Character& chrPlayer, float& fMusicVolume);
    void Update(Character& chrPlayer, int iCurrentLevel, float fMusicVolume);
    void Draw();

private:
    sf::Vector2i GetWindowPosition(const sf::Vector2i& v2GameWindowPos, const sf::Vector2u& v2GameWindowSize) const;
    bool HandleDebugKey(sf::Keyboard::Key eKey, Character& chrPlayer, float& fMusicVolume);
    void ApplyValueStep(float& fValue, float fStep, float fMinValue, bool bIncrease);
    std::string BuildWindowTitle(Character& chrPlayer, int iCurrentLevel, float fMusicVolume) const;
    std::string BuildOverlayText(Character& chrPlayer, int iCurrentLevel, float fMusicVolume) const;

    sf::RenderWindow m_wndDebug;
    bool m_bIsOpen = false;
    std::optional<sf::Font> m_optFont;
    std::string m_strOverlayText;
};
