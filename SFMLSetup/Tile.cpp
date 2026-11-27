#include "Tile.h"

namespace
{
    constexpr float k_fTileOutlineThickness = 1.f;

    bool ShouldDrawOutline(TileType eType)
    {
        switch (eType)
        {
        case TileType::Solid:
        case TileType::OneWay:
        case TileType::MovingPlatform:
            return true;
        default:
            return false;
        }
    }

    sf::Color GetDefaultTileColor(TileType eType)
    {
        switch (eType)
        {
        case TileType::Solid:
            return sf::Color(100, 100, 100);
        case TileType::OneWay:
            return sf::Color(80, 140, 220);
        case TileType::MovingPlatform:
            return sf::Color(60, 185, 95);
        case TileType::PressurePlate:
            return sf::Color(200, 140, 40);
        case TileType::PressureBarrier:
            return sf::Color(120, 70, 185);
        case TileType::Spike:
            return sf::Color(220, 50, 50);
        case TileType::Bone:
            return sf::Color(255, 220, 50);
        case TileType::Steak:
            return sf::Color(170, 75, 55);
        case TileType::Door:
            return sf::Color(160, 80, 200);
        case TileType::Switch:
            return sf::Color(50, 210, 210);
        case TileType::Barrier:
            return sf::Color(160, 40, 40);
        default:
            return sf::Color::White;
        }
    }

    sf::RectangleShape BuildOutlineRect(const sf::Vector2f& v2Pos, const sf::Vector2f& v2Size)
    {
        sf::RectangleShape rectOutline(v2Size);
        rectOutline.setPosition(v2Pos);
        rectOutline.setFillColor(sf::Color::Transparent);
        rectOutline.setOutlineColor(sf::Color::Black);
        rectOutline.setOutlineThickness(-k_fTileOutlineThickness);
        return rectOutline;
    }
}

Tile::Tile(TileType eType, const sf::Vector2f& v2Position, const sf::Vector2f& v2Size)
    : m_eType(eType)
{
    m_rectShape.setSize(v2Size);
    m_rectShape.setPosition(v2Position);
    m_rectShape.setFillColor(GetDefaultTileColor(m_eType));
}

sf::Vector2f Tile::Update(float fDt)
{
    if (!m_bActive || m_eType != TileType::MovingPlatform)
    {
        return sf::Vector2f(0.f, 0.f);
    }

    const float fStep = k_fMoveSpeed * m_fMoveDirection * fDt;
    float fNextOffsetX = m_fMoveOffsetX + fStep;

    if (fNextOffsetX > k_fMoveRange)
    {
        fNextOffsetX = k_fMoveRange;
        m_fMoveDirection = -1.f;
    }
    else if (fNextOffsetX < -k_fMoveRange)
    {
        fNextOffsetX = -k_fMoveRange;
        m_fMoveDirection = 1.f;
    }

    const float fDeltaX = fNextOffsetX - m_fMoveOffsetX;
    m_fMoveOffsetX = fNextOffsetX;

    if (fDeltaX != 0.f)
    {
        MoveShapeAndSprite(sf::Vector2f(fDeltaX, 0.f));
    }

    return sf::Vector2f(fDeltaX, 0.f);
}

void Tile::Draw(sf::RenderWindow& wndTarget) const
{
    if (!m_bActive)
    {
        return;
    }

    const bool bDrawOutline = ShouldDrawOutline(m_eType);

    if (m_eType == TileType::PressurePlate && !m_bHasTexture)
    {
        const sf::Vector2f v2Pos = m_rectShape.getPosition();
        const sf::Vector2f v2Size = m_rectShape.getSize();

        sf::RectangleShape rectHousing(sf::Vector2f(v2Size.x - 6.f, 4.f));
        rectHousing.setPosition(sf::Vector2f(v2Pos.x + 3.f, v2Pos.y + 2.f));
        rectHousing.setFillColor(sf::Color(70, 70, 70));

        sf::RectangleShape rectPlate(sf::Vector2f(v2Size.x - 10.f, 3.f));
        rectPlate.setPosition(sf::Vector2f(v2Pos.x + 5.f, v2Pos.y + 3.f));
        rectPlate.setFillColor(m_rectShape.getFillColor());

        wndTarget.draw(rectHousing);
        wndTarget.draw(rectPlate);
        return;
    }

    if (m_bHasTexture && m_optSprite.has_value())
    {
        wndTarget.draw(*m_optSprite);

        if (bDrawOutline)
        {
            wndTarget.draw(BuildOutlineRect(m_rectShape.getPosition(), m_rectShape.getSize()));
        }
    }
    else
    {
        wndTarget.draw(m_rectShape);

        if (bDrawOutline)
        {
            wndTarget.draw(BuildOutlineRect(m_rectShape.getPosition(), m_rectShape.getSize()));
        }
    }
}

sf::FloatRect Tile::GetBounds() const
{
    return m_rectShape.getGlobalBounds();
}

TileType Tile::GetType() const
{
    return m_eType;
}

bool Tile::IsActive() const
{
    return m_bActive;
}

void Tile::SetActive(bool bActive)
{
    m_bActive = bActive;
}

bool Tile::IsSolid() const
{
    return m_eType == TileType::Solid;
}

bool Tile::IsOneWay() const
{
    return m_eType == TileType::OneWay ||
        m_eType == TileType::MovingPlatform;
}

bool Tile::IsMovingPlatform() const
{
    return m_eType == TileType::MovingPlatform;
}

void Tile::SetColor(sf::Color clrTile)
{
    m_rectShape.setFillColor(clrTile);
}

void Tile::ResetColor()
{
    m_rectShape.setFillColor(GetDefaultTileColor(m_eType));
}

void Tile::SetTexture(const sf::Texture* pTexture)
{
    if (pTexture == nullptr)
    {
        m_optSprite.reset();
        m_bHasTexture = false;
        return;
    }

    m_optSprite.emplace(*pTexture);

    const sf::Vector2u v2uTextureSize = pTexture->getSize();

    if (v2uTextureSize.x > 0 && v2uTextureSize.y > 0)
    {
        const float fScaleX = m_rectShape.getSize().x / static_cast<float>(v2uTextureSize.x);
        const float fScaleY = m_rectShape.getSize().y / static_cast<float>(v2uTextureSize.y);
        m_optSprite->setScale(sf::Vector2f(fScaleX, fScaleY));
    }

    m_optSprite->setPosition(m_rectShape.getPosition());
    m_bHasTexture = true;
}

void Tile::MoveShapeAndSprite(const sf::Vector2f& v2Delta)
{
    m_rectShape.move(v2Delta);

    if (m_bHasTexture && m_optSprite.has_value())
    {
        m_optSprite->move(v2Delta);
    }
}
