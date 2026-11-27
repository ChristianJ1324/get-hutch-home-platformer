#pragma once
#include <SFML/Graphics.hpp>
#include <cstddef>
#include <optional>
#include <string>

enum class EStartMenuAction
{
    None,
    StartGame,
    OpenLevelSelect,
    Quit
};

struct SLevelSelectAction
{
    int iLevelIndex = -1;
    bool bBackToMenu = false;
};

class GameUi
{
public:
    void DrawStartMenu(sf::RenderWindow& wndTarget, const std::optional<sf::Font>& optFont) const;
    void DrawLevelSelectMenu(
        sf::RenderWindow& wndTarget,
        const std::optional<sf::Font>& optFont,
        std::size_t uLevelCount) const;
    void DrawHud(
        sf::RenderWindow& wndTarget,
        const std::optional<sf::Font>& optFont,
        const std::string& strHudText,
        unsigned int uHudBarHeight) const;
    void DrawCenteredOverlay(
        sf::RenderWindow& wndTarget,
        const std::optional<sf::Font>& optFont,
        const std::string& strOverlayText,
        sf::Color clrText,
        unsigned int uHudBarHeight,
        unsigned int uGameplayHeight) const;
    void DrawHelpOverlay(
        sf::RenderWindow& wndTarget,
        const std::optional<sf::Font>& optFont,
        const std::string& strHelpText,
        unsigned int uHudBarHeight,
        unsigned int uGameplayHeight) const;

    EStartMenuAction GetStartMenuAction(const sf::RenderWindow& wndTarget, sf::Vector2i v2MousePixels) const;
    SLevelSelectAction GetLevelSelectAction(
        const sf::RenderWindow& wndTarget,
        sf::Vector2i v2MousePixels,
        std::size_t uLevelCount) const;
};
