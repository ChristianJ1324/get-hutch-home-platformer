#pragma once
#include "AudioManager.h"
#include "Character.h"
#include "Level.h"
#include "PushBlockSystem.h"

enum class ELevelEvent
{
    None,
    Lost,
    Won
};

class LevelRules
{
public:
    void Reset();
    void UpdateBarriers(Level& lvlCurrent, const PushBlockSystem& pbsBlocks);
    ELevelEvent HandlePlayerTiles(
        Character& chrPlayer,
        Level& lvlCurrent,
        const PushBlockSystem& pbsBlocks,
        AudioManager& audioManager);
    ELevelEvent HandleOutOfBounds(
        Character& chrPlayer,
        const Level& lvlCurrent,
        float fFallDeathY);

private:
    bool UpdatePressurePlates(Level& lvlCurrent, const PushBlockSystem& pbsBlocks) const;
    bool IsPlayerOverlappingTile(const Character& chrPlayer, const Tile& tileCurrent) const;
    bool IsPlayerTouchingSpike(const Character& chrPlayer, const Tile& tileSpike) const;
    ELevelEvent HandleTile(
        Character& chrPlayer,
        Tile& tileCurrent,
        Level& lvlCurrent,
        const PushBlockSystem& pbsBlocks,
        AudioManager& audioManager);
    ELevelEvent HandleSpike(Character& chrPlayer, const Level& lvlCurrent, AudioManager& audioManager);
    void HandleBone(Character& chrPlayer, Tile& tileBone, AudioManager& audioManager);
    void HandleSteak(Character& chrPlayer, Tile& tileSteak);
    ELevelEvent HandleDoor(const Character& chrPlayer, AudioManager& audioManager) const;
    void HandleSwitch(
        Tile& tileSwitch,
        Level& lvlCurrent,
        const PushBlockSystem& pbsBlocks,
        AudioManager& audioManager);
    bool ApplyDamageAndRespawn(Character& chrPlayer, const Level& lvlCurrent, int iDamage) const;

    bool m_bSwitchActivated = false;
};
