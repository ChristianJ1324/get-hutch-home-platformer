#include "Game.h"
#include <array>
#include <string>
#include <cstdio>
#include <utility>
#include <cmath>

namespace
{
    constexpr const char* k_szGameTitle = "Get Hutch Home!";

    constexpr std::array<const char*, 5> k_arrLevelPaths = {
        "Levels/Level1.txt",
        "Levels/Level2.txt",
        "Levels/Level3.txt",
        "Levels/Level4.txt",
        "Levels/Level5.txt"
    };

    constexpr const char* k_szHelpText = R"(Controls

A/D or Left/Right|Move
Space/W/Up|Jump and double jump
S or Down|Drop through platforms
R|Restart level (-1 HP)
Esc|Return to menu
F1 or ~|Toggle debug menu
H|Close this help

Level Info

Bone|Needed to unlock the kennel
Steak|Adds +1 health on pickup
Bounce|Clean landings build stronger jumps
Bounce Fade|Standing still too long resets it
Spikes|Deal damage
Moving Platforms|Carry you across gaps
Switches|Open red barriers
Push Blocks|Can hold down pressure plates
Pressure Plates|Open purple barriers
)";

    bool IsConfirmKey(sf::Keyboard::Key eKey)
    {
        return eKey == sf::Keyboard::Key::Space || eKey == sf::Keyboard::Key::Enter;
    }

    struct SAssetEntry
    {
        const char* szName;
        const char* szPath;
    };

    void DrawMenuBackground(sf::RenderWindow& wndTarget, const std::optional<sf::Sprite>& optBackgroundSprite)
    {
        if (!optBackgroundSprite.has_value())
        {
            return;
        }

        const sf::Texture& texBackground = optBackgroundSprite->getTexture();
        sf::Sprite sprBackground(texBackground);
        const sf::Vector2u v2TextureSize = texBackground.getSize();
        const sf::Vector2u v2WindowSize = wndTarget.getSize();

        if (v2TextureSize.x > 0 && v2TextureSize.y > 0)
        {
            const float fScaleX = static_cast<float>(v2WindowSize.x) / static_cast<float>(v2TextureSize.x);
            const float fScaleY = static_cast<float>(v2WindowSize.y) / static_cast<float>(v2TextureSize.y);
            sprBackground.setScale(sf::Vector2f(fScaleX, fScaleY));
        }

        sprBackground.setPosition(sf::Vector2f(0.f, 0.f));
        wndTarget.draw(sprBackground);
    }
}

Game::Game()
    : m_wndMain(
        sf::VideoMode({ k_uGameplayWidth, k_uGameplayHeight + k_uHudBarHeight }),
        k_szGameTitle)
    , m_eState(EGameState::StartMenu)
    , m_bDebugOpen(false)
    , m_bDropThroughHeld(false)
    , m_iCurrentLevelIndex(0)
{
    m_wndMain.setFramerateLimit(60);

    LoadTextures();
    LoadAudio();

    sf::Font fntUi;

    if (fntUi.openFromFile("Assets/Fonts/default.ttf"))
    {
        m_optFont.emplace(std::move(fntUi));
    }

    m_chrPlayer.LoadSprites(m_texManager);
}

void Game::LoadAudio()
{
    // loaded in one place so sound paths are easy to change later
    const std::array<SAssetEntry, 6> arrSounds = { {
        { "jump", "Assets/Audio/jump.wav" },
        { "bone", "Assets/Audio/bone_pickup.wav" },
        { "hurt", "Assets/Audio/hurt.wav" },
        { "door", "Assets/Audio/door_open.wav" },
        { "complete", "Assets/Audio/level_complete.wav" },
        { "switch", "Assets/Audio/switch.wav" }
    } };

    for (const SAssetEntry& soundCurrent : arrSounds)
    {
        m_audioManager.LoadSound(soundCurrent.szName, soundCurrent.szPath);
    }

    if (m_musBackground.openFromFile("Assets/Audio/background_music.wav"))
    {
        // music is streamed on its own so it can loop the whole time
        m_musBackground.setVolume(m_fMusicVolume);
        m_musBackground.setLooping(true);
        m_musBackground.play();
    }
}

void Game::LoadTextures()
{
    // same idea here so sprite loading stays easy to follow
    const std::array<SAssetEntry, 8> arrTextures = { {
        { "player_idle", "Assets/Sprites/player_idle.png" },
        { "player_walk", "Assets/Sprites/player_walk.png" },
        { "spike", "Assets/Sprites/spike.png" },
        { "bone", "Assets/Sprites/bone.png" },
        { "steak", "Assets/Sprites/steak.png" },
        { "door", "Assets/Sprites/door.png" },
        { "switch", "Assets/Sprites/switch.png" },
        { "background", "Assets/Sprites/background.png" }
    } };

    for (const SAssetEntry& textureCurrent : arrTextures)
    {
        m_texManager.LoadTexture(textureCurrent.szName, textureCurrent.szPath);
    }

    const sf::Texture* pBackgroundTexture = m_texManager.GetTexture("background");

    if (pBackgroundTexture == nullptr)
    {
        m_optBackgroundSprite.reset();
        return;
    }

    m_optBackgroundSprite.emplace(*pBackgroundTexture);

    const sf::Vector2u v2TextureSize = pBackgroundTexture->getSize();

    if (v2TextureSize.x > 0 && v2TextureSize.y > 0)
    {
        const float fScaleX = static_cast<float>(k_uGameplayWidth) / static_cast<float>(v2TextureSize.x);
        const float fScaleY = static_cast<float>(k_uGameplayHeight) / static_cast<float>(v2TextureSize.y);
        m_optBackgroundSprite->setScale(sf::Vector2f(fScaleX, fScaleY));
    }

    m_optBackgroundSprite->setPosition(sf::Vector2f(0.f, 0.f));
}

void Game::Run()
{
    while (m_wndMain.isOpen())
    {
        m_timeHelper.Tick();
        const float fDt = m_timeHelper.GetDeltaTime();

        ProcessEvents();

        if (m_eState == EGameState::Playing)
        {
            Update(fDt);
        }

        Draw();
        UpdateDebugWindow();
    }
}

void Game::ProcessEvents()
{
    // handle every waiting event before the next update step
    while (const std::optional optEvent = m_wndMain.pollEvent())
    {
        if (optEvent->is<sf::Event::Closed>())
        {
            m_wndMain.close();
            return;
        }

        if (const auto* pKeyEvent = optEvent->getIf<sf::Event::KeyPressed>())
        {
            HandleKeyPressed(pKeyEvent->code);
        }

        if (const auto* pMouseEvent = optEvent->getIf<sf::Event::MouseButtonPressed>())
        {
            HandleMousePressed(pMouseEvent->button, pMouseEvent->position);
        }
    }
}

void Game::Update(float fDt)
{
    // this only runs during actual gameplay and not while menu screens are up
    m_bDropThroughHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);

    UpdateGameplaySimulation(fDt);
    ApplyLevelEvent(m_lvlRules.HandlePlayerTiles(m_chrPlayer, m_lvlCurrent, m_pbsBlocks, m_audioManager));

    if (m_eState == EGameState::Playing)
    {
        ApplyLevelEvent(m_lvlRules.HandleOutOfBounds(m_chrPlayer, m_lvlCurrent, k_fFallDeathY));
    }

    UpdateWindowTitle();
}

void Game::UpdateGameplaySimulation(float fDt)
{
    // barriers get refreshed a few times here because blocks and switches can change them mid frame
    m_lvlRules.UpdateBarriers(m_lvlCurrent, m_pbsBlocks);
    m_lvlCurrent.UpdateMovingPlatforms(fDt);
    MovePlayerWithMovingPlatforms();
    m_pbsBlocks.Update(fDt, m_lvlCurrent);
    m_lvlRules.UpdateBarriers(m_lvlCurrent, m_pbsBlocks);

    m_chrPlayer.Update(fDt, m_lvlCurrent, m_bDropThroughHeld, m_audioManager);
    m_pbsBlocks.ResolvePlayerInteractions(m_chrPlayer, fDt, m_lvlCurrent);
    m_lvlRules.UpdateBarriers(m_lvlCurrent, m_pbsBlocks);
}

void Game::MovePlayerWithMovingPlatforms()
{
    constexpr float k_fRideTopTolerance = 2.5f;
    constexpr float k_fHorizontalInset = 2.f;

    // if the player was standing on a moving platform last frame, carry them along with it
    const sf::FloatRect rectPlayerBounds = m_chrPlayer.GetBounds();

    for (const SMovingPlatformMotion& motionPlatform : m_lvlCurrent.GetMovingPlatformMotions())
    {
        const sf::FloatRect rectPlatformBounds = motionPlatform.rectPreviousBounds;
        const float fPlayerBottom = rectPlayerBounds.position.y + rectPlayerBounds.size.y;
        const float fPlatformTop = rectPlatformBounds.position.y;
        const float fPlayerRight = rectPlayerBounds.position.x + rectPlayerBounds.size.x;
        const float fPlatformLeft = rectPlatformBounds.position.x;
        const float fPlatformRight = rectPlatformBounds.position.x + rectPlatformBounds.size.x;

        if (std::abs(fPlayerBottom - fPlatformTop) > k_fRideTopTolerance ||
            fPlayerRight <= fPlatformLeft + k_fHorizontalInset ||
            rectPlayerBounds.position.x >= fPlatformRight - k_fHorizontalInset)
        {
            continue;
        }

        m_chrPlayer.MoveBy(motionPlatform.v2Delta);
        return;
    }
}

void Game::UpdateWindowTitle()
{
    const std::string strBoneStatus = m_chrPlayer.HasBone() ? "YES" : "NO";
    const int iLevelNumber = m_iCurrentLevelIndex + 1;

    const std::string strTitle = "Get Hutch Home! | Level "
        + std::to_string(iLevelNumber)
        + " | HP: " + std::to_string(m_chrPlayer.GetHealth())
        + " | Bone: " + strBoneStatus;

    m_wndMain.setTitle(strTitle);
}

void Game::Draw()
{
    const sf::Color clrBackground(20, 20, 30);
    m_wndMain.clear(clrBackground);

    // menus use the default view and return early before any gameplay gets drawn
    switch (m_eState)
    {
    case EGameState::StartMenu:
        m_wndMain.setView(m_wndMain.getDefaultView());
        DrawMenuBackground(m_wndMain, m_optBackgroundSprite);
        m_guiGame.DrawStartMenu(m_wndMain, m_optFont);
        m_wndMain.display();
        return;

    case EGameState::LevelSelect:
        m_wndMain.setView(m_wndMain.getDefaultView());
        m_guiGame.DrawLevelSelectMenu(m_wndMain, m_optFont, k_arrLevelPaths.size());
        m_wndMain.display();
        return;

    default:
        break;
    }

    DrawGameplayScene();
    m_wndMain.setView(m_wndMain.getDefaultView());
    m_guiGame.DrawHud(m_wndMain, m_optFont, BuildHudText(), k_uHudBarHeight);

    if (m_eState == EGameState::LevelIntro ||
        m_eState == EGameState::Lost ||
        m_eState == EGameState::Won)
    {
        DrawStateOverlay();
    }

    if (m_bShowHelp)
    {
        m_guiGame.DrawHelpOverlay(
            m_wndMain,
            m_optFont,
            k_szHelpText,
            k_uHudBarHeight,
            k_uGameplayHeight);
    }

    m_wndMain.display();
}

void Game::DrawGameplayScene()
{
    const sf::Vector2u v2uWindowSize = m_wndMain.getSize();
    const float fViewportTop = static_cast<float>(k_uHudBarHeight) / static_cast<float>(v2uWindowSize.y);

    sf::View viewGameplay(sf::FloatRect(
        sf::Vector2f(0.f, 0.f),
        sf::Vector2f(static_cast<float>(k_uGameplayWidth), static_cast<float>(k_uGameplayHeight))));
    viewGameplay.setViewport(sf::FloatRect(
        sf::Vector2f(0.f, fViewportTop),
        sf::Vector2f(1.f, 1.f - fViewportTop)));

    m_wndMain.setView(viewGameplay);

    // background sits in world space so it stays behind the level and player
    if (m_optBackgroundSprite.has_value())
    {
        m_wndMain.draw(*m_optBackgroundSprite);
    }

    m_lvlCurrent.Draw(m_wndMain);
    m_pbsBlocks.Draw(m_wndMain);
    m_chrPlayer.Draw(m_wndMain);
}

void Game::UpdateDebugWindow()
{
    if (!m_bDebugOpen)
    {
        return;
    }

    const bool bSkipLevelRequested = m_dbgMenu.ProcessEvents(m_chrPlayer, m_fMusicVolume);
    m_musBackground.setVolume(m_fMusicVolume);

    if (bSkipLevelRequested)
    {
        AdvanceLevel();
    }

    m_dbgMenu.Update(m_chrPlayer, m_iCurrentLevelIndex, m_fMusicVolume);
    m_dbgMenu.Draw();
}

std::string Game::BuildHudText() const
{
    char szBounce[32];
    std::snprintf(szBounce, sizeof(szBounce), "Bounce: %.2fx", m_chrPlayer.GetBounceMultiplier());

    std::string strHud = "Level: " + std::to_string(m_iCurrentLevelIndex + 1);
    strHud += "  |  Health: " + std::to_string(m_chrPlayer.GetHealth());
    strHud += "  |  Bone: " + std::string(m_chrPlayer.HasBone() ? "Yes" : "No");
    strHud += "  |  ";
    strHud += szBounce;
    strHud += "  |  [Esc] Back to Menu  [F1] Debug  [H] Help";
    return strHud;
}

void Game::DrawStateOverlay()
{
    std::string strOverlayText;
    sf::Color clrOverlayText = sf::Color::White;

    switch (m_eState)
    {
    case EGameState::LevelIntro:
        strOverlayText = "LEVEL " + std::to_string(m_iCurrentLevelIndex + 1) + "\n\nPress SPACE or ENTER to Start";
        break;

    case EGameState::Lost:
        strOverlayText = "You Lost! Press R to Restart from Level 1";
        clrOverlayText = sf::Color::Red;
        break;

    case EGameState::Won:
        if (IsFinalLevel())
        {
            strOverlayText = "Game Complete! Press R to go back to Main Menu";
            clrOverlayText = sf::Color::Green;
        }
        else
        {
            strOverlayText = "Level Complete! Press Space or Enter to Continue";
            clrOverlayText = sf::Color::Yellow;
        }
        break;

    default:
        break;
    }

    m_guiGame.DrawCenteredOverlay(
        m_wndMain,
        m_optFont,
        strOverlayText,
        clrOverlayText,
        k_uHudBarHeight,
        k_uGameplayHeight);
}

void Game::LoadCurrentLevel(bool bKeepHealth)
{
    const int iSavedHealth = m_chrPlayer.GetHealth();

    if (m_iCurrentLevelIndex < 0 || m_iCurrentLevelIndex >= static_cast<int>(k_arrLevelPaths.size()))
    {
        m_iCurrentLevelIndex = 0;
    }

    // this is the full level reset path used for new levels and restarts
    m_eState = EGameState::LevelIntro;
    m_lvlRules.Reset();
    m_lvlCurrent.LoadLevel(k_arrLevelPaths[static_cast<std::size_t>(m_iCurrentLevelIndex)]);
    m_lvlCurrent.ApplyTextures(m_texManager);
    m_pbsBlocks.Rebuild(m_lvlCurrent.GetPushBlockSpawns());
    m_lvlRules.UpdateBarriers(m_lvlCurrent, m_pbsBlocks);
    m_chrPlayer.Reset(m_lvlCurrent.GetPlayerSpawn());

    if (bKeepHealth)
    {
        m_chrPlayer.SetHealth(iSavedHealth);
    }
}

void Game::AdvanceLevel()
{
    ++m_iCurrentLevelIndex;

    if (m_iCurrentLevelIndex >= static_cast<int>(k_arrLevelPaths.size()))
    {
        m_iCurrentLevelIndex = 0;
    }

    LoadCurrentLevel(true);
}

void Game::RestartCurrentLevel()
{
    int iHealthAfterRestart = m_chrPlayer.GetHealth() - 1;
    if (iHealthAfterRestart < 0)
    {
        iHealthAfterRestart = 0;
    }

    // restart the map then put the reduced health back on the player
    m_audioManager.PlaySound("hurt");
    LoadCurrentLevel();
    m_chrPlayer.SetHealth(iHealthAfterRestart);

    if (iHealthAfterRestart <= 0)
    {
        m_eState = EGameState::Lost;
    }
}

void Game::StartNewGame()
{
    m_iCurrentLevelIndex = 0;
    LoadCurrentLevel();
}

void Game::ReturnToStartMenu()
{
    m_eState = EGameState::StartMenu;
    m_bShowHelp = false;
    m_bDropThroughHeld = false;
    m_bDebugOpen = false;
    m_dbgMenu.Close();
    m_wndMain.setTitle(k_szGameTitle);
}

void Game::HandleKeyPressed(sf::Keyboard::Key eKey)
{
    // global shortcuts get handled first, then the current game state decides the rest
    switch (eKey)
    {
    case sf::Keyboard::Key::F1:
    case sf::Keyboard::Key::Grave:
        ToggleDebugWindow();
        return;

    case sf::Keyboard::Key::H:
        m_bShowHelp = !m_bShowHelp;
        return;

    case sf::Keyboard::Key::Escape:
        if (m_eState != EGameState::StartMenu)
        {
            ReturnToStartMenu();
        }
        return;

    case sf::Keyboard::Key::R:
        switch (m_eState)
        {
        case EGameState::Won:
            if (IsFinalLevel())
            {
                ReturnToStartMenu();
                break;
            }

            [[fallthrough]];

        case EGameState::Playing:
            RestartCurrentLevel();
            break;

        case EGameState::Lost:
            StartNewGame();
            break;

        default:
            break;
        }
        return;

    default:
        break;
    }

    if (m_eState == EGameState::LevelIntro && IsConfirmKey(eKey))
    {
        m_eState = EGameState::Playing;
    }
    else if (m_eState == EGameState::Won && !IsFinalLevel() && IsConfirmKey(eKey))
    {
        AdvanceLevel();
    }
}

void Game::HandleMousePressed(sf::Mouse::Button eButton, sf::Vector2i v2MousePixels)
{
    if (eButton != sf::Mouse::Button::Left)
    {
        return;
    }

    // only the menu screens care about mouse clicks right now
    switch (m_eState)
    {
    case EGameState::StartMenu:
    {
        switch (m_guiGame.GetStartMenuAction(m_wndMain, v2MousePixels))
        {
        case EStartMenuAction::StartGame:
            StartNewGame();
            break;

        case EStartMenuAction::OpenLevelSelect:
            m_eState = EGameState::LevelSelect;
            break;

        case EStartMenuAction::Quit:
            m_wndMain.close();
            break;

        default:
            break;
        }

        return;
    }

    case EGameState::LevelSelect:
    {
        const SLevelSelectAction actionLevelSelect =
            m_guiGame.GetLevelSelectAction(m_wndMain, v2MousePixels, k_arrLevelPaths.size());

        if (actionLevelSelect.iLevelIndex >= 0)
        {
            m_iCurrentLevelIndex = actionLevelSelect.iLevelIndex;
            LoadCurrentLevel();
            return;
        }

        if (actionLevelSelect.bBackToMenu)
        {
            ReturnToStartMenu();
        }

        return;
    }

    default:
        return;
    }
}

bool Game::IsFinalLevel() const
{
    return m_iCurrentLevelIndex >= static_cast<int>(k_arrLevelPaths.size()) - 1;
}

void Game::ToggleDebugWindow()
{
    m_bDebugOpen = !m_bDebugOpen;

    if (m_bDebugOpen)
    {
        m_dbgMenu.Open(m_wndMain.getPosition(), m_wndMain.getSize());
    }
    else
    {
        m_dbgMenu.Close();
    }
}

void Game::ApplyLevelEvent(ELevelEvent eEvent)
{
    if (eEvent == ELevelEvent::Lost)
    {
        m_eState = EGameState::Lost;
    }
    else if (eEvent == ELevelEvent::Won)
    {
        m_eState = EGameState::Won;
    }
}
