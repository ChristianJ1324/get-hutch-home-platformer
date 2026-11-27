#include "DebugMenu.h"
#include <algorithm>
#include <string>
#include <optional>
#include <cstdio>
#include <utility>

namespace
{
    constexpr unsigned int k_uDebugWidth = 560;
    constexpr unsigned int k_uDebugHeight = 450;
    constexpr int k_iWindowGap = 16;
    constexpr float k_fMusicVolumeStep = 5.f;
    constexpr float k_fMusicVolumeMax = 100.f;

    std::string FormatTwoDp(float fValue)
    {
        char szValue[32];
        std::snprintf(szValue, sizeof(szValue), "%.2f", fValue);
        return std::string(szValue);
    }

    std::string FormatPercent(float fValue)
    {
        return std::to_string(static_cast<int>(fValue + 0.5f)) + "%";
    }
}

DebugMenu::DebugMenu()
{
    sf::Font fntUi;

    if (fntUi.openFromFile("Assets/Fonts/default.ttf"))
    {
        m_optFont.emplace(std::move(fntUi));
    }
}

// just in case the debug window is still hanging around on shutdown
DebugMenu::~DebugMenu()
{
    if (m_wndDebug.isOpen())
    {
        m_wndDebug.close();
    }
}

void DebugMenu::Open(const sf::Vector2i& v2GameWindowPos, const sf::Vector2u& v2GameWindowSize)
{
    if (m_bIsOpen)
    {
        return;
    }

    const sf::Vector2u v2WindowSize(k_uDebugWidth, k_uDebugHeight);

    // lock the debug window to a fixed size so the layout never shifts around
    m_wndDebug.create(
        sf::VideoMode(v2WindowSize),
        "DEBUG MENU",
        sf::Style::Titlebar | sf::Style::Close);
    m_wndDebug.setMinimumSize(std::optional<sf::Vector2u>(v2WindowSize));
    m_wndDebug.setMaximumSize(std::optional<sf::Vector2u>(v2WindowSize));
    m_wndDebug.setPosition(GetWindowPosition(v2GameWindowPos, v2GameWindowSize));
    m_bIsOpen = true;
}

sf::Vector2i DebugMenu::GetWindowPosition(const sf::Vector2i& v2GameWindowPos, const sf::Vector2u& v2GameWindowSize) const
{
    const sf::VideoMode modeDesktop = sf::VideoMode::getDesktopMode();
    const int iDesktopWidth = static_cast<int>(modeDesktop.size.x);
    const int iDesktopHeight = static_cast<int>(modeDesktop.size.y);
    const int iGameRight = v2GameWindowPos.x + static_cast<int>(v2GameWindowSize.x);
    const int iGameBottom = v2GameWindowPos.y + static_cast<int>(v2GameWindowSize.y);

    int iTargetX = iGameRight + k_iWindowGap;
    int iTargetY = v2GameWindowPos.y;
    const bool bFitsRight = (iTargetX + static_cast<int>(k_uDebugWidth) <= iDesktopWidth - k_iWindowGap);

    if (!bFitsRight)
    {
        iTargetX = v2GameWindowPos.x;
        iTargetY = iGameBottom + k_iWindowGap;
    }

    if (iTargetX + static_cast<int>(k_uDebugWidth) > iDesktopWidth - k_iWindowGap)
    {
        iTargetX = iDesktopWidth - static_cast<int>(k_uDebugWidth) - k_iWindowGap;
    }

    if (iTargetY + static_cast<int>(k_uDebugHeight) > iDesktopHeight - k_iWindowGap)
    {
        iTargetY = iDesktopHeight - static_cast<int>(k_uDebugHeight) - k_iWindowGap;
    }

    if (iTargetX < k_iWindowGap)
    {
        iTargetX = k_iWindowGap;
    }

    if (iTargetY < k_iWindowGap)
    {
        iTargetY = k_iWindowGap;
    }

    return sf::Vector2i(iTargetX, iTargetY);
}

void DebugMenu::Close()
{
    if (!m_bIsOpen)
    {
        return;
    }

    m_wndDebug.close();
    m_bIsOpen = false;
}

bool DebugMenu::ProcessEvents(Character& chrPlayer, float& fMusicVolume)
{
    if (!m_bIsOpen || !m_wndDebug.isOpen())
    {
        return false;
    }

    bool bSkipLevelRequested = false;

    while (const std::optional optEvent = m_wndDebug.pollEvent())
    {
        if (optEvent->is<sf::Event::Closed>())
        {
            Close();
            return false;
        }

        if (const auto* pKeyEvent = optEvent->getIf<sf::Event::KeyPressed>())
        {
            if (HandleDebugKey(pKeyEvent->code, chrPlayer, fMusicVolume))
            {
                bSkipLevelRequested = true;
            }
        }
    }

    return bSkipLevelRequested;
}

bool DebugMenu::HandleDebugKey(sf::Keyboard::Key eKey, Character& chrPlayer, float& fMusicVolume)
{
    switch (eKey)
    {
    case sf::Keyboard::Key::Num1:
        chrPlayer.SetInvincible(!chrPlayer.IsInvincible());
        break;

    case sf::Keyboard::Key::Num2:
        chrPlayer.SetHealth(chrPlayer.GetHealth() + 1);
        break;

    case sf::Keyboard::Key::Num3:
        if (chrPlayer.GetHealth() > 0)
        {
            chrPlayer.SetHealth(chrPlayer.GetHealth() - 1);
        }
        break;

    case sf::Keyboard::Key::Num4:
        ApplyValueStep(chrPlayer.GetMoveSpeedRef(), 20.f, 0.f, true);
        break;

    case sf::Keyboard::Key::Num5:
        ApplyValueStep(chrPlayer.GetMoveSpeedRef(), 20.f, 20.f, false);
        break;

    case sf::Keyboard::Key::Num6:
        ApplyValueStep(chrPlayer.GetGravityRef(), 50.f, 0.f, true);
        break;

    case sf::Keyboard::Key::Num7:
        ApplyValueStep(chrPlayer.GetGravityRef(), 50.f, 50.f, false);
        break;

    case sf::Keyboard::Key::Num8:
        ApplyValueStep(chrPlayer.GetJumpStrengthRef(), 20.f, 0.f, true);
        break;

    case sf::Keyboard::Key::Num9:
        ApplyValueStep(chrPlayer.GetJumpStrengthRef(), 20.f, 50.f, false);
        break;

    case sf::Keyboard::Key::B:
        chrPlayer.SetBounceEnabled(!chrPlayer.IsBounceEnabled());
        break;

    case sf::Keyboard::Key::V:
        chrPlayer.ResetVelocity();
        break;

    case sf::Keyboard::Key::N:
        ApplyValueStep(chrPlayer.GetMaxBounceRef(), 0.05f, 0.f, true);
        break;

    case sf::Keyboard::Key::M:
        ApplyValueStep(chrPlayer.GetMaxBounceRef(), 0.05f, 1.05f, false);
        break;

    case sf::Keyboard::Key::J:
        ApplyValueStep(chrPlayer.GetGroundAccelRef(), 50.f, 0.f, true);
        break;

    case sf::Keyboard::Key::L:
        ApplyValueStep(chrPlayer.GetGroundAccelRef(), 50.f, 100.f, false);
        break;

    case sf::Keyboard::Key::E:
        ApplyValueStep(fMusicVolume, k_fMusicVolumeStep, 0.f, true);
        fMusicVolume = std::min(fMusicVolume, k_fMusicVolumeMax);
        break;

    case sf::Keyboard::Key::Q:
        ApplyValueStep(fMusicVolume, k_fMusicVolumeStep, 0.f, false);
        break;

    case sf::Keyboard::Key::G:
        return true;

    default:
        break;
    }

    return false;
}

void DebugMenu::ApplyValueStep(float& fValue, float fStep, float fMinValue, bool bIncrease)
{
    if (bIncrease)
    {
        fValue += fStep;
        return;
    }

    if (fValue <= fMinValue)
    {
        return;
    }

    fValue = std::max(fMinValue, fValue - fStep);
}

void DebugMenu::Update(Character& chrPlayer, int iCurrentLevel, float fMusicVolume)
{
    if (!m_bIsOpen || !m_wndDebug.isOpen())
    {
        return;
    }

    m_wndDebug.setTitle(BuildWindowTitle(chrPlayer, iCurrentLevel, fMusicVolume));
    m_strOverlayText = BuildOverlayText(chrPlayer, iCurrentLevel, fMusicVolume);
}

std::string DebugMenu::BuildWindowTitle(Character& chrPlayer, int iCurrentLevel, float fMusicVolume) const
{
    const std::string strInvincible = chrPlayer.IsInvincible() ? "ON" : "OFF";
    const std::string strBounce = chrPlayer.IsBounceEnabled() ? "ON" : "OFF";

    std::string strTitle = "Lv:" + std::to_string(iCurrentLevel + 1);
    strTitle += " HP:" + std::to_string(chrPlayer.GetHealth());
    strTitle += " Inv:" + strInvincible;
    strTitle += " Vel:" + std::to_string(static_cast<int>(chrPlayer.GetVelocityX()));
    strTitle += " Spd:" + std::to_string(static_cast<int>(chrPlayer.GetMoveSpeedRef()));
    strTitle += " Acc:" + std::to_string(static_cast<int>(chrPlayer.GetGroundAccelRef()));
    strTitle += " Grav:" + std::to_string(static_cast<int>(chrPlayer.GetGravityRef()));
    strTitle += " Jump:" + std::to_string(static_cast<int>(chrPlayer.GetJumpStrengthRef()));
    strTitle += " Bnc:" + FormatTwoDp(chrPlayer.GetBounceMultiplier());
    strTitle += " B:" + strBounce;
    strTitle += " Mus:" + FormatPercent(fMusicVolume);
    return strTitle;
}

void DebugMenu::Draw()
{
    if (!m_bIsOpen || !m_wndDebug.isOpen())
    {
        return;
    }

    // this just draws one text panel so the debug info stays cheap and readable
    m_wndDebug.clear(sf::Color(20, 20, 30));

    if (m_optFont.has_value())
    {
        constexpr float k_fOuterMargin = 16.f;
        constexpr float k_fPanelPadding = 14.f;
        constexpr unsigned int k_uInitialTextSize = 20;
        constexpr unsigned int k_uMinTextSize = 14;

        const sf::Vector2u v2WindowSize = m_wndDebug.getSize();
        const float fPanelX = k_fOuterMargin;
        const float fPanelY = k_fOuterMargin;
        const float fPanelWidth = static_cast<float>(v2WindowSize.x) - (k_fOuterMargin * 2.f);
        const float fPanelHeight = static_cast<float>(v2WindowSize.y) - (k_fOuterMargin * 2.f);

        sf::Text txtOverlay(*m_optFont);
        txtOverlay.setCharacterSize(k_uInitialTextSize);
        txtOverlay.setLineSpacing(1.02f);
        txtOverlay.setFillColor(sf::Color::White);
        txtOverlay.setOutlineColor(sf::Color::Black);
        txtOverlay.setOutlineThickness(1.0f);
        txtOverlay.setString(m_strOverlayText);

        sf::FloatRect rectBounds = txtOverlay.getLocalBounds();
        unsigned int uTextSize = k_uInitialTextSize;

        while (uTextSize > k_uMinTextSize &&
            (rectBounds.size.x > (fPanelWidth - (k_fPanelPadding * 2.f)) ||
             rectBounds.size.y > (fPanelHeight - (k_fPanelPadding * 2.f))))
        {
            --uTextSize;
            txtOverlay.setCharacterSize(uTextSize);
            rectBounds = txtOverlay.getLocalBounds();
        }

        txtOverlay.setPosition(sf::Vector2f(
            fPanelX + k_fPanelPadding - rectBounds.position.x,
            fPanelY + k_fPanelPadding - rectBounds.position.y));

        sf::RectangleShape rectBackground;
        rectBackground.setSize(sf::Vector2f(fPanelWidth, fPanelHeight));
        rectBackground.setPosition(sf::Vector2f(fPanelX, fPanelY));
        rectBackground.setFillColor(sf::Color(0, 0, 0, 220));
        rectBackground.setOutlineColor(sf::Color::White);
        rectBackground.setOutlineThickness(2.f);

        m_wndDebug.draw(rectBackground);
        m_wndDebug.draw(txtOverlay);
    }

    m_wndDebug.display();
}

std::string DebugMenu::BuildOverlayText(Character& chrPlayer, int iCurrentLevel, float fMusicVolume) const
{
    const std::string strInvincible = chrPlayer.IsInvincible() ? "ON" : "OFF";
    const std::string strBounceEnabled = chrPlayer.IsBounceEnabled() ? "ON" : "OFF";

    const std::string strBounceValue = FormatTwoDp(chrPlayer.GetBounceMultiplier()) + "x";

    std::string strText = "=== DEBUG MENU ===\n\n";
    strText += "Level: " + std::to_string(iCurrentLevel + 1) + "\n";
    strText += "Health: " + std::to_string(chrPlayer.GetHealth()) + "\n";
    strText += "Invincible: " + strInvincible + "\n";
    strText += "Move Speed: " + std::to_string(static_cast<int>(chrPlayer.GetMoveSpeedRef())) + "\n";
    strText += "Ground Accel: " + std::to_string(static_cast<int>(chrPlayer.GetGroundAccelRef())) + "\n";
    strText += "Gravity: " + std::to_string(static_cast<int>(chrPlayer.GetGravityRef())) + "\n";
    strText += "Jump Strength: " + std::to_string(static_cast<int>(chrPlayer.GetJumpStrengthRef())) + "\n";
    strText += "Music Volume: " + FormatPercent(fMusicVolume) + "\n";
    strText += "Bounce: " + strBounceValue + " (" + strBounceEnabled + ")\n\n";

    strText += "1: Toggle Invincible";
    strText += "\n2/3: Health + / -";
    strText += "\n4/5: Move Speed + / -";
    strText += "\n6/7: Gravity + / -";
    strText += "\n8/9: Jump Strength + / -";
    strText += "\nJ/L: Ground Accel + / -";
    strText += "\nN/M: Max Bounce + / -";
    strText += "\nQ/E: Music Volume - / +";
    strText += "\nG: Skip Level";
    strText += "\nB: Toggle Bounce";
    strText += "\nV: Reset Velocity";

    return strText;
}
