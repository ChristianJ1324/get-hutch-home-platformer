#include "PushBlockSystem.h"
#include <cmath>

namespace
{
    constexpr int k_iResolvePasses = 2;
    constexpr float k_fSeparationPadding = 0.05f;
    constexpr float k_fPushVelocityBoost = 220.f;
    constexpr float k_fTopContactTolerance = 10.f;
    constexpr float k_fPlateProbeHeight = 6.f;
}

void PushBlockSystem::Rebuild(const std::vector<sf::Vector2f>& vecSpawnPositions)
{
    m_vecBlocks.clear();

    for (const sf::Vector2f& v2SpawnPosition : vecSpawnPositions)
    {
        m_vecBlocks.emplace_back(v2SpawnPosition);
    }
}

void PushBlockSystem::Update(float fDt, const Level& lvlCurrent)
{
    for (PushBlock& pushBlock : m_vecBlocks)
    {
        pushBlock.Update(fDt, lvlCurrent);
    }

    ResolveBlockOverlaps();
}

void PushBlockSystem::Draw(sf::RenderWindow& wndTarget) const
{
    for (const PushBlock& pushBlock : m_vecBlocks)
    {
        pushBlock.Draw(wndTarget);
    }
}

void PushBlockSystem::ResolvePlayerInteractions(Character& chrPlayer, float fDt, const Level& lvlCurrent)
{
    // player contact with a block is either a side push or a landing on top
    for (std::size_t uBlockIndex = 0; uBlockIndex < m_vecBlocks.size(); ++uBlockIndex)
    {
        PushBlock& pushBlock = m_vecBlocks[uBlockIndex];
        const sf::FloatRect rectPlayerBounds = chrPlayer.GetBounds();
        const sf::FloatRect rectBlockBounds = pushBlock.GetBounds();
        const std::optional<sf::FloatRect> optOverlap = rectPlayerBounds.findIntersection(rectBlockBounds);

        if (!optOverlap.has_value())
        {
            continue;
        }

        const sf::FloatRect rectOverlap = *optOverlap;

        if (!IsPlayerOnTop(rectPlayerBounds, rectBlockBounds) &&
            rectOverlap.size.x < rectOverlap.size.y)
        {
            HandleSideContact(
                chrPlayer,
                pushBlock,
                uBlockIndex,
                rectPlayerBounds,
                rectBlockBounds,
                rectOverlap,
                fDt,
                lvlCurrent);
            continue;
        }

        HandleVerticalContact(chrPlayer, rectPlayerBounds, rectBlockBounds, rectOverlap);
    }
}

bool PushBlockSystem::IsPlatePressed(const Tile& tilePlate) const
{
    const sf::FloatRect rectPlateBounds = tilePlate.GetBounds();
    const sf::FloatRect rectProbe(
        sf::Vector2f(rectPlateBounds.position.x, rectPlateBounds.position.y - k_fPlateProbeHeight),
        sf::Vector2f(rectPlateBounds.size.x, k_fPlateProbeHeight + 2.f));

    for (const PushBlock& pushBlock : m_vecBlocks)
    {
        if (pushBlock.GetBounds().findIntersection(rectProbe))
        {
            return true;
        }
    }

    return false;
}

void PushBlockSystem::ResolveBlockOverlaps()
{
    if (m_vecBlocks.size() < 2)
    {
        return;
    }

    // two quick passes are enough here and stop the blocks bunching up
    for (int iPass = 0; iPass < k_iResolvePasses; ++iPass)
    {
        for (std::size_t uLeftIndex = 0; uLeftIndex < m_vecBlocks.size(); ++uLeftIndex)
        {
            for (std::size_t uRightIndex = uLeftIndex + 1; uRightIndex < m_vecBlocks.size(); ++uRightIndex)
            {
                ResolveBlockPair(uLeftIndex, uRightIndex);
            }
        }
    }
}

void PushBlockSystem::ResolveBlockPair(std::size_t uLeftIndex, std::size_t uRightIndex)
{
    const sf::FloatRect rectLeft = m_vecBlocks[uLeftIndex].GetBounds();
    const sf::FloatRect rectRight = m_vecBlocks[uRightIndex].GetBounds();
    const std::optional<sf::FloatRect> optOverlap = rectLeft.findIntersection(rectRight);

    if (!optOverlap.has_value())
    {
        return;
    }

    const sf::FloatRect rectOverlap = *optOverlap;

    if (rectOverlap.size.x < rectOverlap.size.y)
    {
        const float fHalfSeparation = (rectOverlap.size.x * 0.5f) + k_fSeparationPadding;
        const bool bLeftIsLeft = rectLeft.position.x < rectRight.position.x;
        const float fMoveSign = bLeftIsLeft ? -1.f : 1.f;

        m_vecBlocks[uLeftIndex].MoveBy(sf::Vector2f(fMoveSign * fHalfSeparation, 0.f));
        m_vecBlocks[uRightIndex].MoveBy(sf::Vector2f(-fMoveSign * fHalfSeparation, 0.f));
        return;
    }

    const float fHalfSeparation = (rectOverlap.size.y * 0.5f) + k_fSeparationPadding;
    const bool bLeftIsAbove = rectLeft.position.y < rectRight.position.y;
    const float fMoveSign = bLeftIsAbove ? -1.f : 1.f;

    m_vecBlocks[uLeftIndex].MoveBy(sf::Vector2f(0.f, fMoveSign * fHalfSeparation));
    m_vecBlocks[uRightIndex].MoveBy(sf::Vector2f(0.f, -fMoveSign * fHalfSeparation));
}

bool PushBlockSystem::CanMoveHorizontal(std::size_t uBlockIndex, float fDistance) const
{
    if (uBlockIndex >= m_vecBlocks.size())
    {
        return false;
    }

    sf::FloatRect rectTarget = m_vecBlocks[uBlockIndex].GetBounds();
    rectTarget.position.x += fDistance;

    for (std::size_t uOtherIndex = 0; uOtherIndex < m_vecBlocks.size(); ++uOtherIndex)
    {
        if (uOtherIndex == uBlockIndex)
        {
            continue;
        }

        if (rectTarget.findIntersection(m_vecBlocks[uOtherIndex].GetBounds()))
        {
            return false;
        }
    }

    return true;
}

void PushBlockSystem::HandleSideContact(
    Character& chrPlayer,
    PushBlock& pushBlock,
    std::size_t uBlockIndex,
    const sf::FloatRect& rectPlayerBounds,
    const sf::FloatRect& rectBlockBounds,
    const sf::FloatRect& rectOverlap,
    float fDt,
    const Level& lvlCurrent)
{
    const bool bPlayerOnLeft = rectPlayerBounds.position.x < rectBlockBounds.position.x;
    const float fPushDirection = bPlayerOnLeft ? 1.f : -1.f;
    const float fPushDistance = rectOverlap.size.x + 0.5f;
    const float fRequestedMove = fPushDirection * fPushDistance;
    const float fPushVelocity = std::abs(chrPlayer.GetVelocityX()) + k_fPushVelocityBoost;
    const bool bCanMoveIntoGap = CanMoveHorizontal(uBlockIndex, fRequestedMove);
    const bool bMoved = bCanMoveIntoGap &&
        pushBlock.TryMoveHorizontal(fRequestedMove, lvlCurrent);

    // if the block can move, let it slide and pick up some speed from the shove
    if (bMoved)
    {
        pushBlock.AddHorizontalVelocity(fPushDirection * fPushVelocity * fDt);
        return;
    }

    // if not, the block wins and the player gets pushed back out
    chrPlayer.MoveBy(sf::Vector2f(-fPushDirection * fPushDistance, 0.f));
    chrPlayer.SetVelocityX(0.f);
}

void PushBlockSystem::HandleVerticalContact(
    Character& chrPlayer,
    const sf::FloatRect& rectPlayerBounds,
    const sf::FloatRect& rectBlockBounds,
    const sf::FloatRect& rectOverlap)
{
    const bool bPlayerAbove = rectPlayerBounds.position.y < rectBlockBounds.position.y;
    const float fVerticalOffset = bPlayerAbove ? -rectOverlap.size.y : rectOverlap.size.y;
    chrPlayer.MoveBy(sf::Vector2f(0.f, fVerticalOffset));

    if (bPlayerAbove)
    {
        chrPlayer.SetVelocityY(0.f);
        chrPlayer.SetOnGround(true);
    }
}

bool PushBlockSystem::IsPlayerOnTop(const sf::FloatRect& rectPlayerBounds, const sf::FloatRect& rectBlockBounds) const
{
    const float fPlayerBottom = rectPlayerBounds.position.y + rectPlayerBounds.size.y;
    return rectPlayerBounds.position.y < rectBlockBounds.position.y &&
        fPlayerBottom <= rectBlockBounds.position.y + k_fTopContactTolerance;
}
