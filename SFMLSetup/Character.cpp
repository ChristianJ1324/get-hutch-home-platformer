#include "Character.h"
#include "Collisions.h"
#include <algorithm>
#include <cmath>

namespace
{
    constexpr float k_fMovingPlatformUnderTolerance = 2.f;

    bool IsPassingUpThroughMovingPlatform(
        const sf::FloatRect& rectPlayer,
        const sf::FloatRect& rectPlatform,
        float fVelocityY)
    {
        if (fVelocityY >= 0.f)
        {
            return false;
        }

        const float fPlayerCenterY = rectPlayer.position.y + (rectPlayer.size.y * 0.5f);
        const float fPlatformBottom = rectPlatform.position.y + rectPlatform.size.y;
        return fPlayerCenterY >= fPlatformBottom - k_fMovingPlatformUnderTolerance;
    }
}

Character::Character()
{
    m_rectBody.setSize(sf::Vector2f(32.f, 32.f));
    m_rectBody.setFillColor(sf::Color(50, 220, 80));
}

void Character::Reset(const sf::Vector2f& v2SpawnPosition)
{
    m_bHasBone = false;
    m_bInvincible = false;
    m_iHealth = 3;
    m_bFacingRight = true;
    m_iCurrentFrame = 0;
    m_fAnimationTimer = 0.f;
    SetPosition(v2SpawnPosition);
}

void Character::Update(float fDt, const Level& lvlCurrent, bool bDropThroughOneWay, AudioManager& audioManager)
{
    // this is the main player step each frame
    // hang onto the old ground state so we can spot landings and walk offs
    m_bWasOnGround = m_bOnGround;

    HandleInput(fDt, audioManager);
    ApplyGravity(fDt);
    MoveAndCollide(fDt, lvlCurrent, bDropThroughOneWay);

    // walking off an edge should still cost one jump, coyote time is always our best friend
    if (!m_bOnGround &&
        m_bWasOnGround &&
        m_v2Velocity.y > 0.f &&
        m_iRemainingJumps == m_iMaxJumpCount)
    {
        m_iRemainingJumps = m_iMaxJumpCount - 1;
    }

    if (m_bOnGround && !m_bWasOnGround)
    {
        OnLand();
    }

    UpdateGroundBounce(fDt);
    UpdateAnimation(fDt);
}

void Character::Draw(sf::RenderWindow& wndTarget) const
{
    const float fAbsVelocityX = std::abs(m_v2Velocity.x);
    const bool bUseWalkSprite = m_bOnGround && m_bHasWalkTexture && fAbsVelocityX > 15.f;

    if (bUseWalkSprite && m_optWalkSprite.has_value())
    {
        wndTarget.draw(*m_optWalkSprite);
        return;
    }

    if (m_bHasIdleTexture && m_optIdleSprite.has_value())
    {
        wndTarget.draw(*m_optIdleSprite);
        return;
    }

    wndTarget.draw(m_rectBody);
}

void Character::LoadSprites(const TextureManager& texManager)
{
    const sf::Texture* pIdleTexture = texManager.GetTexture("player_idle");
    const sf::Texture* pWalkTexture = texManager.GetTexture("player_walk");

    // grab frame size from whichever sheet actually loaded
    const sf::Texture* pFrameTexture = pIdleTexture != nullptr ? pIdleTexture : pWalkTexture;
    if (pFrameTexture != nullptr)
    {
        const int iFrameCount = pIdleTexture != nullptr ? m_iIdleFrameCount : m_iWalkFrameCount;
        m_iFrameWidth = static_cast<int>(pFrameTexture->getSize().x / static_cast<unsigned int>(iFrameCount));
        m_iFrameHeight = static_cast<int>(pFrameTexture->getSize().y);
    }

    const sf::IntRect rectFirstFrame(
        sf::Vector2i(0, 0),
        sf::Vector2i(m_iFrameWidth, m_iFrameHeight));

    SetupSprite(m_optIdleSprite, pIdleTexture, m_bHasIdleTexture, rectFirstFrame);
    SetupSprite(m_optWalkSprite, pWalkTexture, m_bHasWalkTexture, rectFirstFrame);
}

void Character::SetPosition(const sf::Vector2f& v2Position)
{
    m_rectBody.setPosition(v2Position);
    ResetMotionState();
    ResetBounceState();
    RefreshSpriteTransforms();
}

void Character::Damage(int iAmount)
{
    if (m_bInvincible)
    {
        return;
    }

    m_iHealth = std::max(0, m_iHealth - iAmount);
}

void Character::Heal(int iAmount)
{
    if (iAmount <= 0)
    {
        return;
    }

    m_iHealth += iAmount;
}

void Character::SetOnGround(bool bOnGround)
{
    m_bOnGround = bOnGround;

    if (bOnGround)
    {
        m_iRemainingJumps = m_iMaxJumpCount;
    }
}

void Character::SetBounceEnabled(bool bEnabled)
{
    m_bBounceEnabled = bEnabled;

    if (!bEnabled)
    {
        ResetBounceState();
    }
}

void Character::ResetMotionState()
{
    m_v2Velocity = { 0.f, 0.f };
    m_bOnGround = false;
    m_bWasOnGround = false;
    m_iRemainingJumps = m_iMaxJumpCount;
    m_bJumpHeldLastFrame = false;
}

void Character::ResetBounceState()
{
    m_fCurrentBounceMultiplier = 1.0f;
    m_fTimeSinceLanding = 0.f;
}

void Character::SetupSprite(
    std::optional<sf::Sprite>& optSprite,
    const sf::Texture* pTexture,
    bool& bHasTexture,
    const sf::IntRect& rectFirstFrame)
{
    bHasTexture = (pTexture != nullptr);

    if (!bHasTexture)
    {
        optSprite.reset();
        return;
    }

    const float fSpriteScale = m_rectBody.getSize().y / static_cast<float>(m_iFrameHeight);

    // keep the wider sprite centered on the smaller collision box
    optSprite.emplace(*pTexture);
    optSprite->setTextureRect(rectFirstFrame);
    ApplyAnimatedSpriteTransform(optSprite, m_rectBody.getPosition(), fSpriteScale, fSpriteScale);
}

void Character::ApplyHorizontalInput(float fHorizontalInput, float fDt)
{
    m_bFacingRight = (fHorizontalInput > 0.f);

    const float fAcceleration = m_bOnGround ? m_fGroundAcceleration : m_fAirAcceleration;
    const float fMaxSpeed = m_bOnGround ? m_fMaxGroundSpeed : m_fMaxAirSpeed;

    m_v2Velocity.x += fHorizontalInput * fAcceleration * fDt;
    m_v2Velocity.x = std::clamp(m_v2Velocity.x, -fMaxSpeed, fMaxSpeed);
}

void Character::TryJump(bool bJumpKeyDown, bool bJumpPressedThisFrame, AudioManager& audioManager)
{
    const bool bCanGroundJump = m_bOnGround && bJumpKeyDown;
    const bool bCanAirJump = !m_bOnGround && bJumpPressedThisFrame && m_iRemainingJumps > 0;

    if (!bCanGroundJump && !bCanAirJump)
    {
        return;
    }

    // ground jumps can use the bounce bonus but air jumps stay normal
    const float fJumpMultiplier = bCanGroundJump ? m_fCurrentBounceMultiplier : 1.0f;
    m_v2Velocity.y = -m_fBaseJumpStrength * fJumpMultiplier;
    m_bOnGround = false;

    if (bCanGroundJump)
    {
        m_iRemainingJumps = m_iMaxJumpCount - 1;
    }
    else
    {
        --m_iRemainingJumps;
    }

    audioManager.PlaySound("jump");
}

void Character::UpdateGroundBounce(float fDt)
{
    if (!m_bOnGround || !m_bBounceEnabled)
    {
        return;
    }

    m_fTimeSinceLanding += fDt;

    if (m_fTimeSinceLanding <= m_fBounceWindow)
    {
        return;
    }

    m_fCurrentBounceMultiplier = std::max(1.0f, m_fCurrentBounceMultiplier - (m_fBounceDecayRate * fDt));
}

void Character::HandleInput(float fDt, AudioManager& audioManager)
{
    // key reads stay here so movement and jumping are easy to trace
    float fHorizontalInput = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        fHorizontalInput -= 1.f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        fHorizontalInput += 1.f;
    }

    const bool bJumpKeyDown =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);

    if (fHorizontalInput != 0.f)
    {
        ApplyHorizontalInput(fHorizontalInput, fDt);
    }
    else if (m_bOnGround)
    {
        m_v2Velocity.x *= m_fGroundFriction;

        if (std::abs(m_v2Velocity.x) < 5.f)
        {
            m_v2Velocity.x = 0.f;
        }
    }
    else
    {
        m_v2Velocity.x *= m_fAirDrag;
    }

    const bool bJumpPressedThisFrame = bJumpKeyDown && !m_bJumpHeldLastFrame;
    TryJump(bJumpKeyDown, bJumpPressedThisFrame, audioManager);
    m_bJumpHeldLastFrame = bJumpKeyDown;
}

void Character::ApplyGravity(float fDt)
{
    constexpr float k_fMaxFallSpeed = 800.f;

    m_v2Velocity.y = std::min(m_v2Velocity.y + (m_fGravity * fDt), k_fMaxFallSpeed);
}

void Character::OnLand()
{
    m_fTimeSinceLanding = 0.f;
    m_iRemainingJumps = m_iMaxJumpCount;

    if (m_bBounceEnabled)
    {
        m_fCurrentBounceMultiplier = std::min(
            m_fCurrentBounceMultiplier + m_fBounceGainPerLanding,
            m_fMaxBounceMultiplier);
    }
}

void Character::UpdateAnimation(float fDt)
{
    if (m_iFrameWidth <= 0 || m_iFrameHeight <= 0)
    {
        return;
    }

    m_fAnimationTimer += fDt;

    if (m_fAnimationTimer >= m_fAnimationFrameTime)
    {
        m_fAnimationTimer -= m_fAnimationFrameTime;
        ++m_iCurrentFrame;
    }

    RefreshSpriteTransforms();
}

void Character::RefreshSpriteTransforms()
{
    const sf::Vector2f v2Position = m_rectBody.getPosition();
    const float fSpriteScale = m_rectBody.getSize().y / static_cast<float>(m_iFrameHeight);

    UpdateAnimatedSprite(m_optIdleSprite, m_bHasIdleTexture, m_iIdleFrameCount, v2Position, fSpriteScale);
    UpdateAnimatedSprite(m_optWalkSprite, m_bHasWalkTexture, m_iWalkFrameCount, v2Position, fSpriteScale);
}

void Character::UpdateAnimatedSprite(
    std::optional<sf::Sprite>& optSprite,
    bool bHasTexture,
    int iFrameCount,
    const sf::Vector2f& v2Position,
    float fSpriteScale)
{
    if (!bHasTexture || !optSprite.has_value())
    {
        return;
    }

    // both sheets are just one row of frames
    const int iFrame = m_iCurrentFrame % iFrameCount;
    optSprite->setTextureRect(sf::IntRect(
        sf::Vector2i(iFrame * m_iFrameWidth, 0),
        sf::Vector2i(m_iFrameWidth, m_iFrameHeight)));
    ApplyAnimatedSpriteTransform(optSprite, v2Position, fSpriteScale, fSpriteScale);
}

void Character::ApplyAnimatedSpriteTransform(
    std::optional<sf::Sprite>& optSprite,
    const sf::Vector2f& v2Position,
    float fScaleX,
    float fScaleY)
{
    if (!optSprite.has_value())
    {
        return;
    }

    const float fSpriteWidth = static_cast<float>(m_iFrameWidth) * std::abs(fScaleX);
    const float fOffsetX = (fSpriteWidth - m_rectBody.getSize().x) * 0.5f;
    const float fDrawX = v2Position.x - fOffsetX;

    // flip the art around its draw width so the body stays put
    if (m_bFacingRight)
    {
        optSprite->setScale(sf::Vector2f(fScaleX, fScaleY));
        optSprite->setPosition(sf::Vector2f(fDrawX, v2Position.y));
    }
    else
    {
        optSprite->setScale(sf::Vector2f(-fScaleX, fScaleY));
        optSprite->setPosition(sf::Vector2f(fDrawX + fSpriteWidth, v2Position.y));
    }
}

void Character::MoveAndCollide(float fDt, const Level& lvlCurrent, bool bDropThroughOneWay)
{
    const std::vector<Tile>& vecTiles = lvlCurrent.GetTiles();
    const float fPreviousBottom = m_rectBody.getPosition().y + m_rectBody.getSize().y;

    MoveOnXAxis(fDt, vecTiles);
    MoveOnYAxis(fDt, vecTiles, bDropThroughOneWay, fPreviousBottom);
}

void Character::MoveOnXAxis(float fDt, const std::vector<Tile>& vecTiles)
{
    // x movement is just side walls, doors, and barriers
    m_rectBody.move(sf::Vector2f(m_v2Velocity.x * fDt, 0.f));

    for (const Tile& tileCurrent : vecTiles)
    {
        if (!tileCurrent.IsActive())
        {
            continue;
        }

        bool bBlocksX = tileCurrent.IsSolid();

        if (!bBlocksX)
        {
            switch (tileCurrent.GetType())
            {
            case TileType::MovingPlatform:
            case TileType::Barrier:
            case TileType::PressureBarrier:
                bBlocksX = true;
                break;

            case TileType::Door:
                bBlocksX = !m_bHasBone;
                break;

            default:
                break;
            }
        }

        if (!bBlocksX)
        {
            continue;
        }

        const sf::FloatRect rectPlayer = m_rectBody.getGlobalBounds();
        const sf::FloatRect rectTile = tileCurrent.GetBounds();

        if (tileCurrent.GetType() == TileType::MovingPlatform &&
            IsPassingUpThroughMovingPlatform(rectPlayer, rectTile, m_v2Velocity.y))
        {
            continue;
        }

        if (rectPlayer.findIntersection(rectTile))
        {
            Collisions::ResolveXOverlap(m_rectBody, rectTile);
            m_v2Velocity.x = 0.f;
            ResetBounceState();
        }
    }
}

void Character::MoveOnYAxis(
    float fDt,
    const std::vector<Tile>& vecTiles,
    bool bDropThroughOneWay,
    float fPreviousBottom)
{
    // y movement also decides if the player should count as grounded this frame
    m_rectBody.move(sf::Vector2f(0.f, m_v2Velocity.y * fDt));
    m_bOnGround = false;

    for (const Tile& tileCurrent : vecTiles)
    {
        if (!tileCurrent.IsActive())
        {
            continue;
        }

        bool bIsOneWayTile = false;

        if (!ShouldCollideYWithTile(tileCurrent, bDropThroughOneWay, fPreviousBottom, bIsOneWayTile))
        {
            continue;
        }

        const sf::FloatRect rectPlayer = m_rectBody.getGlobalBounds();
        const sf::FloatRect rectTile = tileCurrent.GetBounds();

        if (rectPlayer.findIntersection(rectTile))
        {
            ResolveYTileOverlap(rectTile, bIsOneWayTile);
        }
    }
}

bool Character::ShouldCollideYWithTile(
    const Tile& tileCurrent,
    bool bDropThroughOneWay,
    float fPreviousBottom,
    bool& bIsOneWayTile) const
{
    if (tileCurrent.IsSolid())
    {
        return true;
    }

    switch (tileCurrent.GetType())
    {
    case TileType::Barrier:
    case TileType::PressureBarrier:
        return true;

    case TileType::Door:
        return !m_bHasBone;

    case TileType::MovingPlatform:
        // green moving platforms are proper obstacles, not pass-through floors
        return true;

    case TileType::OneWay:
        bIsOneWayTile = true;
        break;

    default:
        return false;
    }

    // one-way tiles only count when we are falling onto them from above
    return Collisions::CanLandOnOneWay(
        m_v2Velocity.y,
        bDropThroughOneWay,
        fPreviousBottom,
        tileCurrent.GetBounds());
}

void Character::ResolveYTileOverlap(const sf::FloatRect& rectTile, bool bIsOneWayTile)
{
    const sf::FloatRect rectPlayer = m_rectBody.getGlobalBounds();

    // landing from above should stop the fall and put the jump count back
    if (Collisions::IsRectAboveTarget(rectPlayer, rectTile))
    {
        Collisions::ResolveYOverlap(m_rectBody, rectTile);
        m_v2Velocity.y = 0.f;
        m_bOnGround = true;
        return;
    }

    if (bIsOneWayTile)
    {
        return;
    }

    // anything else here is a ceiling hit or getting pushed up from underneath
    Collisions::ResolveYOverlap(m_rectBody, rectTile);
    m_v2Velocity.y = 0.f;
}
