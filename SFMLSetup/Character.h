#pragma once
#include "Level.h"
#include "TextureManager.h"
#include "AudioManager.h"
#include <SFML/Graphics.hpp>
#include <optional>

class Character
{
public:
    Character();
    ~Character() = default;

    void Reset(const sf::Vector2f& v2SpawnPosition);
    void Update(float fDt, const Level& lvlCurrent, bool bDropThroughOneWay, AudioManager& audioManager);
    void Draw(sf::RenderWindow& wndTarget) const;
    void LoadSprites(const TextureManager& texManager);

    sf::FloatRect GetBounds() const
    {
        return m_rectBody.getGlobalBounds();
    }

    sf::Vector2f GetPosition() const
    {
        return m_rectBody.getPosition();
    }

    void SetPosition(const sf::Vector2f& v2Position);
    void MoveBy(const sf::Vector2f& v2Delta)
    {
        m_rectBody.move(v2Delta);
    }

    int GetHealth() const
    {
        return m_iHealth;
    }

    void SetHealth(int iHealth)
    {
        m_iHealth = iHealth;
    }

    void Damage(int iAmount);
    void Heal(int iAmount);
    bool IsDead() const
    {
        return m_iHealth <= 0;
    }

    bool HasBone() const
    {
        return m_bHasBone;
    }

    void SetHasBone(bool bHasBone)
    {
        m_bHasBone = bHasBone;
    }

    void SetInvincible(bool bInvincible)
    {
        m_bInvincible = bInvincible;
    }

    bool IsInvincible() const
    {
        return m_bInvincible;
    }

    float& GetMoveSpeedRef()
    {
        return m_fMaxGroundSpeed;
    }

    float& GetGravityRef()
    {
        return m_fGravity;
    }

    float& GetJumpStrengthRef()
    {
        return m_fBaseJumpStrength;
    }

    float& GetMaxBounceRef()
    {
        return m_fMaxBounceMultiplier;
    }

    float& GetGroundAccelRef()
    {
        return m_fGroundAcceleration;
    }

    float GetVelocityX() const
    {
        return m_v2Velocity.x;
    }

    void SetVelocityX(float fVelocityX)
    {
        m_v2Velocity.x = fVelocityX;
    }

    float GetVelocityY() const
    {
        return m_v2Velocity.y;
    }

    void SetVelocityY(float fVelocityY)
    {
        m_v2Velocity.y = fVelocityY;
    }

    void SetOnGround(bool bOnGround);
    float GetBounceMultiplier() const
    {
        return m_fCurrentBounceMultiplier;
    }

    void SetBounceEnabled(bool bEnabled);
    bool IsBounceEnabled() const
    {
        return m_bBounceEnabled;
    }

    void ResetVelocity()
    {
        m_v2Velocity = { 0.f, 0.f };
    }

private:
    void ResetMotionState();
    void ResetBounceState();
    void SetupSprite(
        std::optional<sf::Sprite>& optSprite,
        const sf::Texture* pTexture,
        bool& bHasTexture,
        const sf::IntRect& rectFirstFrame);

    void ApplyHorizontalInput(float fHorizontalInput, float fDt);
    void TryJump(bool bJumpKeyDown, bool bJumpPressedThisFrame, AudioManager& audioManager);
    void UpdateGroundBounce(float fDt);
    void HandleInput(float fDt, AudioManager& audioManager);
    void ApplyGravity(float fDt);
    void MoveAndCollide(float fDt, const Level& lvlCurrent, bool bDropThroughOneWay);
    void MoveOnXAxis(float fDt, const std::vector<Tile>& vecTiles);
    void MoveOnYAxis(float fDt, const std::vector<Tile>& vecTiles, bool bDropThroughOneWay, float fPreviousBottom);
    void OnLand();

    void UpdateAnimation(float fDt);
    void RefreshSpriteTransforms();
    void UpdateAnimatedSprite(
        std::optional<sf::Sprite>& optSprite,
        bool bHasTexture,
        int iFrameCount,
        const sf::Vector2f& v2Position,
        float fSpriteScale);
    void ApplyAnimatedSpriteTransform(std::optional<sf::Sprite>& optSprite, const sf::Vector2f& v2Position, float fScaleX, float fScaleY);

    bool ShouldCollideYWithTile(
        const Tile& tileCurrent,
        bool bDropThroughOneWay,
        float fPreviousBottom,
        bool& bIsOneWayTile) const;
    void ResolveYTileOverlap(const sf::FloatRect& rectTile, bool bIsOneWayTile);

    sf::RectangleShape m_rectBody;
    std::optional<sf::Sprite> m_optIdleSprite;
    std::optional<sf::Sprite> m_optWalkSprite;
    bool m_bHasIdleTexture = false;
    bool m_bHasWalkTexture = false;

    int m_iIdleFrameCount = 4;
    int m_iWalkFrameCount = 6;
    int m_iFrameWidth = 32;
    int m_iFrameHeight = 32;
    int m_iCurrentFrame = 0;
    float m_fAnimationFrameTime = 0.12f;
    float m_fAnimationTimer = 0.f;
    bool m_bFacingRight = true;

    sf::Vector2f m_v2Velocity = { 0.f, 0.f };

    float m_fGroundAcceleration = 1200.f;
    float m_fAirAcceleration = 650.f;
    float m_fMaxGroundSpeed = 260.f;
    float m_fMaxAirSpeed = 240.f;
    float m_fGroundFriction = 0.82f;
    float m_fAirDrag = 0.98f;

    float m_fGravity = 950.f;
    float m_fBaseJumpStrength = 420.f;
    int m_iMaxJumpCount = 2;
    int m_iRemainingJumps = 2;
    bool m_bJumpHeldLastFrame = false;

    float m_fCurrentBounceMultiplier = 1.0f;
    float m_fMaxBounceMultiplier = 1.35f;
    float m_fBounceGainPerLanding = 0.06f;
    float m_fBounceDecayRate = 0.45f;
    float m_fTimeSinceLanding = 0.f;
    float m_fBounceWindow = 0.35f;
    bool m_bBounceEnabled = true;

    bool m_bOnGround = false;
    bool m_bWasOnGround = false;
    bool m_bHasBone = false;
    bool m_bInvincible = false;

    int m_iHealth = 3;
};
