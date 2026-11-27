#include "PushBlock.h"
#include "Collisions.h"
#include <algorithm>
#include <cmath>

PushBlock::PushBlock(const sf::Vector2f& v2SpawnPosition)
{
    m_rectBody.setSize(sf::Vector2f(30.f, 30.f));
    m_rectBody.setPosition(v2SpawnPosition);
    m_rectBody.setFillColor(sf::Color(175, 125, 70));
    m_rectBody.setOutlineColor(sf::Color(90, 60, 30));
    m_rectBody.setOutlineThickness(1.5f);
}

void PushBlock::Update(float fDt, const Level& lvlCurrent)
{
    ApplyGravity(fDt);
    MoveAndCollide(fDt, lvlCurrent);
    ApplyHorizontalDamping();
}

void PushBlock::Draw(sf::RenderWindow& wndTarget) const
{
    wndTarget.draw(m_rectBody);
}

sf::FloatRect PushBlock::GetBounds() const
{
    return m_rectBody.getGlobalBounds();
}

void PushBlock::MoveBy(const sf::Vector2f& v2Delta)
{
    m_rectBody.move(v2Delta);
}

void PushBlock::AddHorizontalVelocity(float fAmount)
{
    m_v2Velocity.x = std::clamp(
        m_v2Velocity.x + fAmount,
        -m_fMaxHorizontalSpeed,
        m_fMaxHorizontalSpeed);
}

bool PushBlock::TryMoveHorizontal(float fDistance, const Level& lvlCurrent)
{
    if (fDistance == 0.f)
    {
        return true;
    }

    // test the move first and snap back if it would clip a wall
    m_rectBody.move(sf::Vector2f(fDistance, 0.f));

    for (const Tile& tileCurrent : lvlCurrent.GetTiles())
    {
        if (!tileCurrent.IsActive() || !IsBlockingTile(tileCurrent))
        {
            continue;
        }

        if (m_rectBody.getGlobalBounds().findIntersection(tileCurrent.GetBounds()))
        {
            m_rectBody.move(sf::Vector2f(-fDistance, 0.f));
            return false;
        }
    }

    return true;
}

void PushBlock::ApplyGravity(float fDt)
{
    m_v2Velocity.y = std::min(m_v2Velocity.y + (m_fGravity * fDt), m_fMaxFallSpeed);
}

void PushBlock::ApplyHorizontalDamping()
{
    if (m_bOnGround)
    {
        m_v2Velocity.x *= m_fGroundFriction;
    }
    else
    {
        m_v2Velocity.x *= m_fAirDrag;
    }

    if (std::abs(m_v2Velocity.x) < 2.f)
    {
        m_v2Velocity.x = 0.f;
    }
}

void PushBlock::MoveAndCollide(float fDt, const Level& lvlCurrent)
{
    const float fPreviousBottom = m_rectBody.getPosition().y + m_rectBody.getSize().y;

    m_rectBody.move(sf::Vector2f(m_v2Velocity.x * fDt, 0.f));

    for (const Tile& tileCurrent : lvlCurrent.GetTiles())
    {
        if (!tileCurrent.IsActive() || !IsBlockingTile(tileCurrent))
        {
            continue;
        }

        if (m_rectBody.getGlobalBounds().findIntersection(tileCurrent.GetBounds()))
        {
            ResolveXCollision(tileCurrent.GetBounds());
        }
    }

    m_rectBody.move(sf::Vector2f(0.f, m_v2Velocity.y * fDt));
    m_bOnGround = false;

    for (const Tile& tileCurrent : lvlCurrent.GetTiles())
    {
        if (!tileCurrent.IsActive())
        {
            continue;
        }

        bool bOneWayTile = false;

        if (!ShouldProcessVerticalTile(tileCurrent, fPreviousBottom, bOneWayTile))
        {
            continue;
        }

        if (m_rectBody.getGlobalBounds().findIntersection(tileCurrent.GetBounds()))
        {
            ResolveYCollision(tileCurrent.GetBounds(), bOneWayTile);
        }
    }
}

bool PushBlock::ShouldProcessVerticalTile(const Tile& tileCurrent, float fPreviousBottom, bool& bOneWayTile) const
{
    bOneWayTile = false;

    if (IsBlockingTile(tileCurrent))
    {
        return true;
    }

    if (!tileCurrent.IsOneWay())
    {
        return false;
    }

    bOneWayTile = true;
    return Collisions::CanLandOnOneWay(
        m_v2Velocity.y,
        false,
        fPreviousBottom,
        tileCurrent.GetBounds());
}

bool PushBlock::IsBlockingTile(const Tile& tileCurrent) const
{
    if (tileCurrent.IsSolid())
    {
        return true;
    }

    switch (tileCurrent.GetType())
    {
    case TileType::MovingPlatform:
    case TileType::Barrier:
    case TileType::PressureBarrier:
    case TileType::Door:
        return true;

    default:
        return false;
    }
}

void PushBlock::ResolveXCollision(const sf::FloatRect& rectTileBounds)
{
    Collisions::ResolveXOverlap(m_rectBody, rectTileBounds);
    m_v2Velocity.x = 0.f;
}

void PushBlock::ResolveYCollision(const sf::FloatRect& rectTileBounds, bool bOneWayTile)
{
    const sf::FloatRect rectBlock = m_rectBody.getGlobalBounds();

    if (Collisions::IsRectAboveTarget(rectBlock, rectTileBounds))
    {
        Collisions::ResolveYOverlap(m_rectBody, rectTileBounds);
        m_v2Velocity.y = 0.f;
        m_bOnGround = true;
        return;
    }

    if (bOneWayTile)
    {
        return;
    }

    Collisions::ResolveYOverlap(m_rectBody, rectTileBounds);
    m_v2Velocity.y = 0.f;
}
