#pragma once
#include <SFML/Graphics.hpp>
#include "Level.h"

class PushBlock
{
public:
    explicit PushBlock(const sf::Vector2f& v2SpawnPosition);

    void Update(float fDt, const Level& lvlCurrent);
    void Draw(sf::RenderWindow& wndTarget) const;

    sf::FloatRect GetBounds() const;
    void MoveBy(const sf::Vector2f& v2Delta);

    void AddHorizontalVelocity(float fAmount);
    bool TryMoveHorizontal(float fDistance, const Level& lvlCurrent);

private:
    void ApplyGravity(float fDt);
    void ApplyHorizontalDamping();
    void MoveAndCollide(float fDt, const Level& lvlCurrent);
    bool ShouldProcessVerticalTile(const Tile& tileCurrent, float fPreviousBottom, bool& bOneWayTile) const;
    bool IsBlockingTile(const Tile& tileCurrent) const;
    void ResolveXCollision(const sf::FloatRect& rectTileBounds);
    void ResolveYCollision(const sf::FloatRect& rectTileBounds, bool bOneWayTile);

    sf::RectangleShape m_rectBody;
    sf::Vector2f m_v2Velocity = { 0.f, 0.f };
    bool m_bOnGround = false;

    float m_fGravity = 950.f;
    float m_fGroundFriction = 0.84f;
    float m_fAirDrag = 0.98f;
    float m_fMaxHorizontalSpeed = 230.f;
    float m_fMaxFallSpeed = 800.f;
};
