#include "Collisions.h"

void Collisions::ResolveXOverlap(sf::Shape& shapeA, const sf::FloatRect& rectB)
{
    const sf::FloatRect rectBoundsA = shapeA.getGlobalBounds();
    const float fCenterAX = rectBoundsA.position.x + rectBoundsA.size.x * 0.5f;
    const float fCenterBX = rectB.position.x + rectB.size.x * 0.5f;

    if (fCenterAX <= fCenterBX)
    {
        const float fOffset = -(rectBoundsA.position.x + rectBoundsA.size.x - rectB.position.x);
        shapeA.move({ fOffset, 0.f });
        return;
    }

    const float fOffset = (rectB.position.x + rectB.size.x) - rectBoundsA.position.x;
    shapeA.move({ fOffset, 0.f });
}

void Collisions::ResolveYOverlap(sf::Shape& shapeA, const sf::FloatRect& rectB)
{
    const sf::FloatRect rectBoundsA = shapeA.getGlobalBounds();
    const float fCenterAY = rectBoundsA.position.y + rectBoundsA.size.y * 0.5f;
    const float fCenterBY = rectB.position.y + rectB.size.y * 0.5f;

    if (fCenterAY <= fCenterBY)
    {
        const float fOffset = -(rectBoundsA.position.y + rectBoundsA.size.y - rectB.position.y);
        shapeA.move({ 0.f, fOffset });
        return;
    }

    const float fOffset = (rectB.position.y + rectB.size.y) - rectBoundsA.position.y;
    shapeA.move({ 0.f, fOffset });
}

bool Collisions::IsRectAboveTarget(const sf::FloatRect& rectA, const sf::FloatRect& rectB)
{
    const float fCenterAY = rectA.position.y + rectA.size.y * 0.5f;
    const float fCenterBY = rectB.position.y + rectB.size.y * 0.5f;
    return fCenterAY < fCenterBY;
}

bool Collisions::CanLandOnOneWay(
    float fVelocityY,
    bool bIgnoreOneWay,
    float fPreviousBottom,
    const sf::FloatRect& rectPlatform)
{
    constexpr float k_fOneWayTolerance = 2.f;

    if (fVelocityY < 0.f || bIgnoreOneWay)
    {
        return false;
    }

    return fPreviousBottom <= rectPlatform.position.y + k_fOneWayTolerance;
}
