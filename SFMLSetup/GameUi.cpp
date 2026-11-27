#include "GameUi.h"
#include <sstream>
#include <vector>

namespace
{
    struct SMenuButton
    {
        sf::FloatRect rectBounds;
        std::string strLabel;
    };

    constexpr float k_fStartMenuButtonWidth = 260.f;
    constexpr float k_fStartMenuButtonHeight = 56.f;
    constexpr float k_fStartMenuButtonGap = 18.f;
    constexpr float k_fStartMenuFirstButtonY = 305.f;

    constexpr float k_fLevelSelectButtonWidth = 230.f;
    constexpr float k_fLevelSelectButtonHeight = 46.f;
    constexpr float k_fLevelSelectButtonGap = 12.f;
    constexpr float k_fLevelSelectFirstButtonY = 220.f;

    bool ContainsPoint(const sf::FloatRect& rectBounds, const sf::Vector2f& v2Point)
    {
        return v2Point.x >= rectBounds.position.x &&
            v2Point.x <= rectBounds.position.x + rectBounds.size.x &&
            v2Point.y >= rectBounds.position.y &&
            v2Point.y <= rectBounds.position.y + rectBounds.size.y;
    }

    sf::Vector2f GetMouseMenuPosition(const sf::RenderWindow& wndTarget, sf::Vector2i v2MousePixels)
    {
        return wndTarget.mapPixelToCoords(v2MousePixels, wndTarget.getDefaultView());
    }

    void SetTextTopLeft(sf::Text& txtTarget, float fX, float fY)
    {
        const sf::FloatRect rectBounds = txtTarget.getLocalBounds();
        txtTarget.setPosition(sf::Vector2f(fX - rectBounds.position.x, fY - rectBounds.position.y));
    }

    sf::FloatRect MakeCenteredButton(float fWindowWidth, float fButtonWidth, float fButtonHeight, float fYPos)
    {
        return sf::FloatRect(
            sf::Vector2f((fWindowWidth - fButtonWidth) * 0.5f, fYPos),
            sf::Vector2f(fButtonWidth, fButtonHeight));
    }

    std::vector<SMenuButton> BuildButtons(
        float fWindowWidth,
        const std::vector<std::string>& vecLabels,
        float fButtonWidth,
        float fButtonHeight,
        float fButtonGap,
        float fFirstButtonY)
    {
        std::vector<SMenuButton> vecButtons;
        vecButtons.reserve(vecLabels.size());

        for (std::size_t uLabelIndex = 0; uLabelIndex < vecLabels.size(); ++uLabelIndex)
        {
            const float fYPos = fFirstButtonY + static_cast<float>(uLabelIndex) * (fButtonHeight + fButtonGap);
            vecButtons.push_back({
                MakeCenteredButton(fWindowWidth, fButtonWidth, fButtonHeight, fYPos),
                vecLabels[uLabelIndex]
            });
        }

        return vecButtons;
    }

    std::vector<SMenuButton> BuildStartMenuButtons(float fWindowWidth)
    {
        return BuildButtons(
            fWindowWidth,
            { "Start Game", "Choose Level", "Quit" },
            k_fStartMenuButtonWidth,
            k_fStartMenuButtonHeight,
            k_fStartMenuButtonGap,
            k_fStartMenuFirstButtonY);
    }

    std::vector<SMenuButton> BuildLevelSelectButtons(float fWindowWidth, std::size_t uLevelCount)
    {
        std::vector<std::string> vecLabels;
        vecLabels.reserve(uLevelCount + 1);

        for (std::size_t uLevelIndex = 0; uLevelIndex < uLevelCount; ++uLevelIndex)
        {
            vecLabels.push_back("Level " + std::to_string(uLevelIndex + 1));
        }

        vecLabels.push_back("Back");

        return BuildButtons(
            fWindowWidth,
            vecLabels,
            k_fLevelSelectButtonWidth,
            k_fLevelSelectButtonHeight,
            k_fLevelSelectButtonGap,
            k_fLevelSelectFirstButtonY);
    }

    int GetClickedButtonIndex(const std::vector<SMenuButton>& vecButtons, const sf::Vector2f& v2MousePosition)
    {
        for (std::size_t uButtonIndex = 0; uButtonIndex < vecButtons.size(); ++uButtonIndex)
        {
            if (ContainsPoint(vecButtons[uButtonIndex].rectBounds, v2MousePosition))
            {
                return static_cast<int>(uButtonIndex);
            }
        }

        return -1;
    }

    void DrawMenuButton(
        sf::RenderWindow& wndTarget,
        const std::optional<sf::Font>& optFont,
        const sf::FloatRect& rectButton,
        const std::string& strLabel,
        bool bHovered)
    {
        sf::RectangleShape rectShape;
        rectShape.setSize(rectButton.size);
        rectShape.setPosition(rectButton.position);
        rectShape.setFillColor(bHovered ? sf::Color(120, 165, 210) : sf::Color(70, 95, 130));
        rectShape.setOutlineColor(sf::Color::White);
        rectShape.setOutlineThickness(2.f);
        wndTarget.draw(rectShape);

        if (!optFont.has_value())
        {
            return;
        }

        sf::Text txtLabel(*optFont);
        txtLabel.setString(strLabel);
        txtLabel.setCharacterSize(24);
        txtLabel.setFillColor(sf::Color::White);
        txtLabel.setOutlineColor(sf::Color::Black);
        txtLabel.setOutlineThickness(1.f);

        const sf::FloatRect rectTextBounds = txtLabel.getLocalBounds();
        SetTextTopLeft(
            txtLabel,
            rectButton.position.x + (rectButton.size.x - rectTextBounds.size.x) * 0.5f,
            rectButton.position.y + (rectButton.size.y - rectTextBounds.size.y) * 0.5f);
        wndTarget.draw(txtLabel);
    }

    void CenterOverlayText(
        sf::RenderWindow& wndTarget,
        sf::Text& txtOverlay,
        unsigned int uHudBarHeight,
        unsigned int uGameplayHeight)
    {
        const sf::FloatRect rectBounds = txtOverlay.getLocalBounds();
        const float fOverlayCenterX = static_cast<float>(wndTarget.getSize().x) * 0.5f;
        const float fOverlayCenterY = static_cast<float>(uHudBarHeight) + (static_cast<float>(uGameplayHeight) * 0.5f);

        txtOverlay.setPosition(sf::Vector2f(
            fOverlayCenterX - rectBounds.position.x - (rectBounds.size.x * 0.5f),
            fOverlayCenterY - rectBounds.position.y - (rectBounds.size.y * 0.5f)));
    }
}

void GameUi::DrawStartMenu(sf::RenderWindow& wndTarget, const std::optional<sf::Font>& optFont) const
{
    const float fWindowWidth = static_cast<float>(wndTarget.getSize().x);
    const sf::Vector2f v2MousePosition = GetMouseMenuPosition(wndTarget, sf::Mouse::getPosition(wndTarget));
    const std::vector<SMenuButton> vecButtons = BuildStartMenuButtons(fWindowWidth);

    sf::RectangleShape rectPanel;
    rectPanel.setSize(sf::Vector2f(420.f, 420.f));
    rectPanel.setPosition(sf::Vector2f((fWindowWidth - 420.f) * 0.5f, 150.f));
    rectPanel.setFillColor(sf::Color(0, 0, 0, 170));
    rectPanel.setOutlineColor(sf::Color(220, 220, 220));
    rectPanel.setOutlineThickness(2.f);
    wndTarget.draw(rectPanel);

    if (optFont.has_value())
    {
        sf::Text txtTitle(*optFont);
        txtTitle.setString("GET HUTCH HOME!");
        txtTitle.setCharacterSize(42);
        txtTitle.setFillColor(sf::Color::White);
        txtTitle.setOutlineColor(sf::Color::Black);
        txtTitle.setOutlineThickness(2.f);
        SetTextTopLeft(txtTitle, (fWindowWidth - txtTitle.getLocalBounds().size.x) * 0.5f, 180.f);
        wndTarget.draw(txtTitle);

        sf::Text txtSubtitle(*optFont);
        txtSubtitle.setString("Choose what to do next");
        txtSubtitle.setCharacterSize(22);
        txtSubtitle.setFillColor(sf::Color(210, 210, 210));
        SetTextTopLeft(txtSubtitle, (fWindowWidth - txtSubtitle.getLocalBounds().size.x) * 0.5f, 235.f);
        wndTarget.draw(txtSubtitle);
    }

    for (const SMenuButton& buttonCurrent : vecButtons)
    {
        DrawMenuButton(
            wndTarget,
            optFont,
            buttonCurrent.rectBounds,
            buttonCurrent.strLabel,
            ContainsPoint(buttonCurrent.rectBounds, v2MousePosition));
    }
}

void GameUi::DrawLevelSelectMenu(
    sf::RenderWindow& wndTarget,
    const std::optional<sf::Font>& optFont,
    std::size_t uLevelCount) const
{
    const float fWindowWidth = static_cast<float>(wndTarget.getSize().x);
    const sf::Vector2f v2MousePosition = GetMouseMenuPosition(wndTarget, sf::Mouse::getPosition(wndTarget));
    const std::vector<SMenuButton> vecButtons = BuildLevelSelectButtons(fWindowWidth, uLevelCount);

    sf::RectangleShape rectPanel;
    rectPanel.setSize(sf::Vector2f(420.f, 520.f));
    rectPanel.setPosition(sf::Vector2f((fWindowWidth - 420.f) * 0.5f, 115.f));
    rectPanel.setFillColor(sf::Color(0, 0, 0, 175));
    rectPanel.setOutlineColor(sf::Color(220, 220, 220));
    rectPanel.setOutlineThickness(2.f);
    wndTarget.draw(rectPanel);

    if (optFont.has_value())
    {
        sf::Text txtTitle(*optFont);
        txtTitle.setString("CHOOSE LEVEL");
        txtTitle.setCharacterSize(36);
        txtTitle.setFillColor(sf::Color::White);
        txtTitle.setOutlineColor(sf::Color::Black);
        txtTitle.setOutlineThickness(2.f);
        SetTextTopLeft(txtTitle, (fWindowWidth - txtTitle.getLocalBounds().size.x) * 0.5f, 145.f);
        wndTarget.draw(txtTitle);
    }

    for (const SMenuButton& buttonCurrent : vecButtons)
    {
        DrawMenuButton(
            wndTarget,
            optFont,
            buttonCurrent.rectBounds,
            buttonCurrent.strLabel,
            ContainsPoint(buttonCurrent.rectBounds, v2MousePosition));
    }
}

void GameUi::DrawHud(
    sf::RenderWindow& wndTarget,
    const std::optional<sf::Font>& optFont,
    const std::string& strHudText,
    unsigned int uHudBarHeight) const
{
    if (!optFont.has_value())
    {
        return;
    }

    constexpr float k_fHorizontalPadding = 10.f;
    constexpr unsigned int k_uStartCharSize = 19;
    constexpr unsigned int k_uMinCharSize = 14;

    const float fTopBarHeight = static_cast<float>(uHudBarHeight);

    sf::RectangleShape rectTopBar;
    rectTopBar.setSize(sf::Vector2f(static_cast<float>(wndTarget.getSize().x), fTopBarHeight));
    rectTopBar.setPosition(sf::Vector2f(0.f, 0.f));
    rectTopBar.setFillColor(sf::Color(0, 0, 0, 70));
    wndTarget.draw(rectTopBar);

    sf::Text txtHud(*optFont);
    txtHud.setCharacterSize(k_uStartCharSize);
    txtHud.setFillColor(sf::Color::White);
    txtHud.setOutlineColor(sf::Color::Black);
    txtHud.setOutlineThickness(1.f);
    txtHud.setString(strHudText);

    sf::FloatRect rectBounds = txtHud.getLocalBounds();
    unsigned int uCharSize = k_uStartCharSize;
    const float fMaxTextWidth = static_cast<float>(wndTarget.getSize().x) - (k_fHorizontalPadding * 2.f);
    const float fMaxTextHeight = fTopBarHeight - 6.f;

    // shrink the hud text a little if the whole status line gets too wide
    while (uCharSize > k_uMinCharSize &&
        (rectBounds.size.x > fMaxTextWidth || rectBounds.size.y > fMaxTextHeight))
    {
        --uCharSize;
        txtHud.setCharacterSize(uCharSize);
        rectBounds = txtHud.getLocalBounds();
    }

    txtHud.setPosition(sf::Vector2f(
        (static_cast<float>(wndTarget.getSize().x) - rectBounds.size.x) * 0.5f - rectBounds.position.x,
        ((fTopBarHeight - rectBounds.size.y) * 0.5f) - rectBounds.position.y));

    wndTarget.draw(txtHud);
}

void GameUi::DrawCenteredOverlay(
    sf::RenderWindow& wndTarget,
    const std::optional<sf::Font>& optFont,
    const std::string& strOverlayText,
    sf::Color clrText,
    unsigned int uHudBarHeight,
    unsigned int uGameplayHeight) const
{
    if (!optFont.has_value())
    {
        return;
    }

    sf::RectangleShape rectBackground;
    rectBackground.setSize(sf::Vector2f(
        static_cast<float>(wndTarget.getSize().x),
        static_cast<float>(uGameplayHeight)));
    rectBackground.setPosition(sf::Vector2f(0.f, static_cast<float>(uHudBarHeight)));
    rectBackground.setFillColor(sf::Color(0, 0, 0, 150));
    wndTarget.draw(rectBackground);

    sf::Text txtOverlay(*optFont);
    txtOverlay.setCharacterSize(40);
    txtOverlay.setOutlineColor(sf::Color::Black);
    txtOverlay.setOutlineThickness(3.f);
    txtOverlay.setFillColor(clrText);
    txtOverlay.setString(strOverlayText);

    CenterOverlayText(wndTarget, txtOverlay, uHudBarHeight, uGameplayHeight);
    wndTarget.draw(txtOverlay);
}

void GameUi::DrawHelpOverlay(
    sf::RenderWindow& wndTarget,
    const std::optional<sf::Font>& optFont,
    const std::string& strHelpText,
    unsigned int uHudBarHeight,
    unsigned int uGameplayHeight) const
{
    if (!optFont.has_value())
    {
        return;
    }

    constexpr float k_fPanelWidth = 700.f;
    constexpr float k_fPanelHeight = 610.f;
    constexpr float k_fPanelPadding = 28.f;
    constexpr float k_fColumnGap = 28.f;
    constexpr float k_fSectionGap = 16.f;
    constexpr float k_fLineStep = 27.f;
    constexpr float k_fLeftColumnWidth = 210.f;
    constexpr unsigned int k_uEntryTextSize = 18;
    constexpr unsigned int k_uHeadingTextSize = 20;

    const auto fnTrimText = [](const std::string& strText) -> std::string
    {
        const std::size_t uStart = strText.find_first_not_of(" \t\r");

        if (uStart == std::string::npos)
        {
            return "";
        }

        const std::size_t uEnd = strText.find_last_not_of(" \t\r");
        return strText.substr(uStart, uEnd - uStart + 1);
    };
    const sf::Vector2f v2PanelSize(k_fPanelWidth, k_fPanelHeight);
    const sf::Vector2f v2PanelPosition(
        (static_cast<float>(wndTarget.getSize().x) - v2PanelSize.x) * 0.5f,
        static_cast<float>(uHudBarHeight) + ((static_cast<float>(uGameplayHeight) - v2PanelSize.y) * 0.5f) - 12.f);

    sf::RectangleShape rectBackground;
    rectBackground.setSize(v2PanelSize);
    rectBackground.setPosition(v2PanelPosition);
    rectBackground.setFillColor(sf::Color(0, 0, 0, 220));
    rectBackground.setOutlineColor(sf::Color::White);
    rectBackground.setOutlineThickness(2.f);

    wndTarget.draw(rectBackground);

    float fDrawY = v2PanelPosition.y + k_fPanelPadding;
    const float fLeftX = v2PanelPosition.x + k_fPanelPadding;
    const float fRightX = fLeftX + k_fLeftColumnWidth + k_fColumnGap;

    // headings are plain lines and anything with a | gets split into two columns
    std::stringstream ssHelp(strHelpText);
    std::string strLine;

    while (std::getline(ssHelp, strLine))
    {
        const std::string strTrimmedLine = fnTrimText(strLine);

        if (strTrimmedLine.empty())
        {
            fDrawY += k_fSectionGap;
            continue;
        }

        const std::size_t uDividerIndex = strTrimmedLine.find('|');

        if (uDividerIndex == std::string::npos)
        {
            sf::Text txtHeading(*optFont);
            txtHeading.setCharacterSize(k_uHeadingTextSize);
            txtHeading.setFillColor(sf::Color(230, 230, 230));
            txtHeading.setString(strTrimmedLine);
            SetTextTopLeft(txtHeading, fLeftX, fDrawY);

            wndTarget.draw(txtHeading);
            fDrawY += k_fLineStep;
            continue;
        }

        const std::string strLeft = fnTrimText(strTrimmedLine.substr(0, uDividerIndex));
        const std::string strRight = fnTrimText(strTrimmedLine.substr(uDividerIndex + 1));

        sf::Text txtLeft(*optFont);
        txtLeft.setCharacterSize(k_uEntryTextSize);
        txtLeft.setFillColor(sf::Color::White);
        txtLeft.setString(strLeft);

        sf::Text txtRight(*optFont);
        txtRight.setCharacterSize(k_uEntryTextSize);
        txtRight.setFillColor(sf::Color::White);
        txtRight.setString(strRight);

        SetTextTopLeft(txtLeft, fLeftX, fDrawY);
        SetTextTopLeft(txtRight, fRightX, fDrawY);

        wndTarget.draw(txtLeft);
        wndTarget.draw(txtRight);

        fDrawY += k_fLineStep;
    }
}

EStartMenuAction GameUi::GetStartMenuAction(const sf::RenderWindow& wndTarget, sf::Vector2i v2MousePixels) const
{
    const std::vector<SMenuButton> vecButtons = BuildStartMenuButtons(static_cast<float>(wndTarget.getSize().x));
    const sf::Vector2f v2MousePosition = GetMouseMenuPosition(wndTarget, v2MousePixels);

    switch (GetClickedButtonIndex(vecButtons, v2MousePosition))
    {
    case 0:
        return EStartMenuAction::StartGame;

    case 1:
        return EStartMenuAction::OpenLevelSelect;

    case 2:
        return EStartMenuAction::Quit;

    default:
        return EStartMenuAction::None;
    }
}

SLevelSelectAction GameUi::GetLevelSelectAction(
    const sf::RenderWindow& wndTarget,
    sf::Vector2i v2MousePixels,
    std::size_t uLevelCount) const
{
    SLevelSelectAction actionResult;
    const std::vector<SMenuButton> vecButtons = BuildLevelSelectButtons(
        static_cast<float>(wndTarget.getSize().x),
        uLevelCount);
    const sf::Vector2f v2MousePosition = GetMouseMenuPosition(wndTarget, v2MousePixels);
    const int iClickedButton = GetClickedButtonIndex(vecButtons, v2MousePosition);

    if (iClickedButton >= 0 && iClickedButton < static_cast<int>(uLevelCount))
    {
        actionResult.iLevelIndex = iClickedButton;
    }
    else if (iClickedButton == static_cast<int>(uLevelCount))
    {
        actionResult.bBackToMenu = true;
    }

    return actionResult;
}
