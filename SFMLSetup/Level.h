#pragma once
#include <string>
#include <vector>
#include "Tile.h"
#include "TextureManager.h"

struct SMovingPlatformMotion
{
    sf::FloatRect rectPreviousBounds;
    sf::Vector2f v2Delta;
};

class Level
{
public:
    Level() = default;
    ~Level() = default;

    bool LoadLevel(const std::string& strFilePath);

    void ApplyTextures(const TextureManager& texManager);
    void UpdateMovingPlatforms(float fDt);

    void Draw(sf::RenderWindow& wndTarget) const;

    const std::vector<Tile>& GetTiles() const;
    std::vector<Tile>& GetTiles();
    const std::vector<sf::Vector2f>& GetPushBlockSpawns() const;
    const std::vector<SMovingPlatformMotion>& GetMovingPlatformMotions() const;

    sf::Vector2f GetPlayerSpawn() const;

private:
    void ClearLevelData();
    void HandleLevelSymbol(char cSymbol, float fXPos, float fYPos);
    void AddTileAt(TileType eType, float fXPos, float fYPos);
    const sf::Texture* GetTextureForTile(TileType eType, const TextureManager& texManager) const;
    void BuildFallbackLevel();
    TileType CharToTileType(char cSymbol, bool& bValidTile) const;

    static constexpr float k_fTileSize = 32.f;

    std::vector<Tile> m_vecTiles;
    std::vector<sf::Vector2f> m_vecPushBlockSpawns;
    std::vector<SMovingPlatformMotion> m_vecMovingPlatformMotions;
    sf::Vector2f m_v2PlayerSpawn = { 64.f, 64.f };
};
