#pragma once
#include <SFML/Graphics.hpp>

class Collisions
{
public:
    static void ResolveXOverlap(sf::Shape& shapeA, const sf::FloatRect& rectB);
    static void ResolveYOverlap(sf::Shape& shapeA, const sf::FloatRect& rectB);
    static bool IsRectAboveTarget(const sf::FloatRect& rectA, const sf::FloatRect& rectB);
    static bool CanLandOnOneWay(
        float fVelocityY,
        bool bIgnoreOneWay,
        float fPreviousBottom,
        const sf::FloatRect& rectPlatform);
};
