#include "LevelRules.h"

void LevelRules::Reset()
{
    m_bSwitchActivated = false;
}

void LevelRules::UpdateBarriers(Level& lvlCurrent, const PushBlockSystem& pbsBlocks)
{
    const bool bPlateBarrierOpen = UpdatePressurePlates(lvlCurrent, pbsBlocks);

    // both barrier types use the same pass so they always stay in sync
    for (Tile& tileCurrent : lvlCurrent.GetTiles())
    {
        switch (tileCurrent.GetType())
        {
        case TileType::Barrier:
            tileCurrent.SetActive(!m_bSwitchActivated);
            break;

        case TileType::PressureBarrier:
            tileCurrent.SetActive(!bPlateBarrierOpen);
            break;

        default:
            break;
        }
    }
}

ELevelEvent LevelRules::HandlePlayerTiles(
    Character& chrPlayer,
    Level& lvlCurrent,
    const PushBlockSystem& pbsBlocks,
    AudioManager& audioManager)
{
    // stop on the first tile that changes the level state
    for (Tile& tileCurrent : lvlCurrent.GetTiles())
    {
        if (!tileCurrent.IsActive() || !IsPlayerOverlappingTile(chrPlayer, tileCurrent))
        {
            continue;
        }

        if (tileCurrent.GetType() == TileType::Spike && !IsPlayerTouchingSpike(chrPlayer, tileCurrent))
        {
            continue;
        }

        const ELevelEvent eEvent = HandleTile(
            chrPlayer,
            tileCurrent,
            lvlCurrent,
            pbsBlocks,
            audioManager);

        if (eEvent != ELevelEvent::None)
        {
            return eEvent;
        }
    }

    return ELevelEvent::None;
}

ELevelEvent LevelRules::HandleOutOfBounds(
    Character& chrPlayer,
    const Level& lvlCurrent,
    float fFallDeathY)
{
    // falling below the map uses the same damage and respawn flow as spikes
    if (chrPlayer.GetPosition().y <= fFallDeathY)
    {
        return ELevelEvent::None;
    }

    if (chrPlayer.IsInvincible())
    {
        chrPlayer.SetPosition(lvlCurrent.GetPlayerSpawn());
        return ELevelEvent::None;
    }

    return ApplyDamageAndRespawn(chrPlayer, lvlCurrent, 1) ? ELevelEvent::Lost : ELevelEvent::None;
}

bool LevelRules::UpdatePressurePlates(Level& lvlCurrent, const PushBlockSystem& pbsBlocks) const
{
    bool bHasPressurePlates = false;
    bool bAllPressurePlatesPressed = true;

    for (Tile& tileCurrent : lvlCurrent.GetTiles())
    {
        if (tileCurrent.GetType() != TileType::PressurePlate)
        {
            continue;
        }

        bHasPressurePlates = true;
        const bool bPressed = pbsBlocks.IsPlatePressed(tileCurrent);
        bAllPressurePlatesPressed = bAllPressurePlatesPressed && bPressed;
        tileCurrent.SetColor(bPressed ? sf::Color(80, 200, 80) : sf::Color(200, 140, 40));
    }

    return bHasPressurePlates && bAllPressurePlatesPressed;
}

bool LevelRules::IsPlayerOverlappingTile(const Character& chrPlayer, const Tile& tileCurrent) const
{
    return chrPlayer.GetBounds().findIntersection(tileCurrent.GetBounds()).has_value();
}

bool LevelRules::IsPlayerTouchingSpike(const Character& chrPlayer, const Tile& tileSpike) const
{
    const sf::FloatRect rectPlayer = chrPlayer.GetBounds();
    const sf::FloatRect rectSpike = tileSpike.GetBounds();

    const sf::FloatRect rectPlayerHit(
        sf::Vector2f(rectPlayer.position.x + 3.f, rectPlayer.position.y + 2.f),
        sf::Vector2f(rectPlayer.size.x - 6.f, rectPlayer.size.y - 3.f));

    const sf::FloatRect rectSpikeHit(
        sf::Vector2f(rectSpike.position.x + rectSpike.size.x * 0.2f, rectSpike.position.y + rectSpike.size.y * 0.25f),
        sf::Vector2f(rectSpike.size.x * 0.6f, rectSpike.size.y * 0.75f));

    return rectPlayerHit.findIntersection(rectSpikeHit).has_value();
}

ELevelEvent LevelRules::HandleTile(
    Character& chrPlayer,
    Tile& tileCurrent,
    Level& lvlCurrent,
    const PushBlockSystem& pbsBlocks,
    AudioManager& audioManager)
{
    // tile reactions stay grouped here so the overlap loop above stays small
    switch (tileCurrent.GetType())
    {
    case TileType::Spike:
        return HandleSpike(chrPlayer, lvlCurrent, audioManager);

    case TileType::Bone:
        HandleBone(chrPlayer, tileCurrent, audioManager);
        return ELevelEvent::None;

    case TileType::Steak:
        HandleSteak(chrPlayer, tileCurrent);
        return ELevelEvent::None;

    case TileType::Door:
        return HandleDoor(chrPlayer, audioManager);

    case TileType::Switch:
        HandleSwitch(tileCurrent, lvlCurrent, pbsBlocks, audioManager);
        return ELevelEvent::None;

    default:
        return ELevelEvent::None;
    }
}

ELevelEvent LevelRules::HandleSpike(Character& chrPlayer, const Level& lvlCurrent, AudioManager& audioManager)
{
    if (chrPlayer.IsInvincible())
    {
        return ELevelEvent::None;
    }

    audioManager.PlaySound("hurt");
    return ApplyDamageAndRespawn(chrPlayer, lvlCurrent, 1) ? ELevelEvent::Lost : ELevelEvent::None;
}

void LevelRules::HandleBone(Character& chrPlayer, Tile& tileBone, AudioManager& audioManager)
{
    audioManager.PlaySound("bone");
    chrPlayer.SetHasBone(true);
    tileBone.SetActive(false);
}

void LevelRules::HandleSteak(Character& chrPlayer, Tile& tileSteak)
{
    chrPlayer.Heal(1);
    tileSteak.SetActive(false);
}

ELevelEvent LevelRules::HandleDoor(const Character& chrPlayer, AudioManager& audioManager) const
{
    if (!chrPlayer.HasBone())
    {
        return ELevelEvent::None;
    }

    audioManager.PlaySound("door");
    audioManager.PlaySound("complete");
    return ELevelEvent::Won;
}

void LevelRules::HandleSwitch(
    Tile& tileSwitch,
    Level& lvlCurrent,
    const PushBlockSystem& pbsBlocks,
    AudioManager& audioManager)
{
    if (m_bSwitchActivated)
    {
        return;
    }

    // switches only need to fire once for the whole level
    audioManager.PlaySound("switch");
    m_bSwitchActivated = true;
    tileSwitch.SetColor(sf::Color(20, 100, 100));
    UpdateBarriers(lvlCurrent, pbsBlocks);
}

bool LevelRules::ApplyDamageAndRespawn(Character& chrPlayer, const Level& lvlCurrent, int iDamage) const
{
    chrPlayer.Damage(iDamage);

    if (chrPlayer.IsDead())
    {
        return true;
    }

    chrPlayer.SetPosition(lvlCurrent.GetPlayerSpawn());
    return false;
}
