#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Character.h"
#include "Level.h"
#include "PushBlock.h"

class PushBlockSystem
{
public:
    void Rebuild(const std::vector<sf::Vector2f>& vecSpawnPositions);
    void Update(float fDt, const Level& lvlCurrent);
    void Draw(sf::RenderWindow& wndTarget) const;
    void ResolvePlayerInteractions(Character& chrPlayer, float fDt, const Level& lvlCurrent);
    bool IsPlatePressed(const Tile& tilePlate) const;

private:
    void ResolveBlockOverlaps();
    void ResolveBlockPair(std::size_t uLeftIndex, std::size_t uRightIndex);
    bool CanMoveHorizontal(std::size_t uBlockIndex, float fDistance) const;
    void HandleSideContact(
        Character& chrPlayer,
        PushBlock& pushBlock,
        std::size_t uBlockIndex,
        const sf::FloatRect& rectPlayerBounds,
        const sf::FloatRect& rectBlockBounds,
        const sf::FloatRect& rectOverlap,
        float fDt,
        const Level& lvlCurrent);
    void HandleVerticalContact(
        Character& chrPlayer,
        const sf::FloatRect& rectPlayerBounds,
        const sf::FloatRect& rectBlockBounds,
        const sf::FloatRect& rectOverlap);
    bool IsPlayerOnTop(const sf::FloatRect& rectPlayerBounds, const sf::FloatRect& rectBlockBounds) const;

    std::vector<PushBlock> m_vecBlocks;
};
