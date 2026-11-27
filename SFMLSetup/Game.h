#pragma once
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <string>
#include <optional>
#include "Character.h"
#include "Level.h"
#include "DebugMenu.h"
#include "CHelper.h"
#include "TextureManager.h"
#include "AudioManager.h"
#include "PushBlockSystem.h"
#include "GameUi.h"
#include "LevelRules.h"

enum class EGameState
{
    StartMenu,
    LevelSelect,
    LevelIntro,
    Playing,
    Won,
    Lost
};

class Game
{
public:
    Game();
    ~Game() = default;

    void Run();

private:
    void ProcessEvents();
    void Update(float fDt);
    void Draw();
    void DrawGameplayScene();
    void UpdateDebugWindow();

    void LoadCurrentLevel(bool bKeepHealth = false);
    void AdvanceLevel();
    void RestartCurrentLevel();
    void StartNewGame();
    void ReturnToStartMenu();

    void ToggleDebugWindow();
    void LoadTextures();
    void LoadAudio();
    void DrawStateOverlay();
    std::string BuildHudText() const;
    void HandleKeyPressed(sf::Keyboard::Key eKey);
    void HandleMousePressed(sf::Mouse::Button eButton, sf::Vector2i v2MousePixels);

    void ApplyLevelEvent(ELevelEvent eEvent);
    void UpdateGameplaySimulation(float fDt);
    void MovePlayerWithMovingPlatforms();
    void UpdateWindowTitle();
    bool IsFinalLevel() const;


    sf::RenderWindow m_wndMain;
    Character m_chrPlayer;
    Level m_lvlCurrent;
    LevelRules m_lvlRules;
    DebugMenu m_dbgMenu;
    PushBlockSystem m_pbsBlocks;
    GameUi m_guiGame;
    CHelper m_timeHelper;
    TextureManager m_texManager;
    AudioManager m_audioManager;


    std::optional<sf::Font> m_optFont;
    std::optional<sf::Sprite> m_optBackgroundSprite;
    sf::Music m_musBackground;
    bool m_bShowHelp = false;
    int m_iCurrentLevelIndex = 0;
    EGameState m_eState = EGameState::Playing;
    bool m_bDebugOpen = false;
    bool m_bDropThroughHeld = false;
    float m_fMusicVolume = 20.f;


    static constexpr unsigned int k_uGameplayWidth = 1024;
    static constexpr unsigned int k_uGameplayHeight = 768;
    static constexpr unsigned int k_uHudBarHeight = 40;

    static constexpr float k_fFallDeathY = 900.f;
};
