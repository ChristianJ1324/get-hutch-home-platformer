#pragma once
#include <SFML/Graphics.hpp>
#include <optional>

enum class TileType
{
    Solid,
    OneWay,
    MovingPlatform,
    PressurePlate,
    PressureBarrier,
    Spike,
    Bone,
    Steak,
    Door,
    Switch,
    Barrier
};

class Tile
{
public:
    Tile(TileType eType, const sf::Vector2f& v2Position, const sf::Vector2f& v2Size);

    sf::Vector2f Update(float fDt);
    void Draw(sf::RenderWindow& wndTarget) const;

    sf::FloatRect GetBounds() const;

    TileType GetType() const;

    bool IsActive() const;
    void SetActive(bool bActive);

    bool IsSolid() const;
    bool IsOneWay() const;
    bool IsMovingPlatform() const;

    void SetColor(sf::Color clrTile);
    void ResetColor();

    void SetTexture(const sf::Texture* pTexture);

private:
    void MoveShapeAndSprite(const sf::Vector2f& v2Delta);

    TileType m_eType;
    sf::RectangleShape m_rectShape;
    bool m_bActive = true;
    std::optional<sf::Sprite> m_optSprite;
    bool m_bHasTexture = false;

    float m_fMoveOffsetX = 0.f;
    float m_fMoveDirection = 1.f;

    static constexpr float k_fMoveRange = 96.f;
    static constexpr float k_fMoveSpeed = 90.f;
};
