#include "Level.h"
#include <fstream>

bool Level::LoadLevel(const std::string& strFilePath)
{
    ClearLevelData();

    std::ifstream fileLevel(strFilePath);

    if (!fileLevel.is_open())
    {
        BuildFallbackLevel();
        return false;
    }

    std::string strLine;
    int iRow = 0;

    while (std::getline(fileLevel, strLine))
    {
        for (std::size_t uCol = 0; uCol < strLine.size(); ++uCol)
        {
            const char cSymbol = strLine[uCol];
            const float fXPos = static_cast<float>(uCol) * k_fTileSize;
            const float fYPos = static_cast<float>(iRow) * k_fTileSize;
            HandleLevelSymbol(cSymbol, fXPos, fYPos);
        }

        ++iRow;
    }

    return true;
}

void Level::ApplyTextures(const TextureManager& texManager)
{
    for (Tile& tileCurrent : m_vecTiles)
    {
        tileCurrent.SetTexture(GetTextureForTile(tileCurrent.GetType(), texManager));
    }
}

void Level::UpdateMovingPlatforms(float fDt)
{
    m_vecMovingPlatformMotions.clear();

    for (Tile& tileCurrent : m_vecTiles)
    {
        if (!tileCurrent.IsActive() || !tileCurrent.IsMovingPlatform())
        {
            continue;
        }

        const sf::FloatRect rectPreviousBounds = tileCurrent.GetBounds();
        const sf::Vector2f v2Delta = tileCurrent.Update(fDt);

        if (v2Delta.x == 0.f && v2Delta.y == 0.f)
        {
            continue;
        }

        SMovingPlatformMotion motionCurrent;
        motionCurrent.rectPreviousBounds = rectPreviousBounds;
        motionCurrent.v2Delta = v2Delta;
        m_vecMovingPlatformMotions.push_back(motionCurrent);
    }
}

void Level::Draw(sf::RenderWindow& wndTarget) const
{
    for (const Tile& tileCurrent : m_vecTiles)
    {
        tileCurrent.Draw(wndTarget);
    }
}

const std::vector<Tile>& Level::GetTiles() const
{
    return m_vecTiles;
}

std::vector<Tile>& Level::GetTiles()
{
    return m_vecTiles;
}

const std::vector<sf::Vector2f>& Level::GetPushBlockSpawns() const
{
    return m_vecPushBlockSpawns;
}

const std::vector<SMovingPlatformMotion>& Level::GetMovingPlatformMotions() const
{
    return m_vecMovingPlatformMotions;
}

sf::Vector2f Level::GetPlayerSpawn() const
{
    return m_v2PlayerSpawn;
}

void Level::ClearLevelData()
{
    m_vecTiles.clear();
    m_vecPushBlockSpawns.clear();
    m_vecMovingPlatformMotions.clear();
    m_v2PlayerSpawn = sf::Vector2f(64.f, 64.f);
}

void Level::HandleLevelSymbol(char cSymbol, float fXPos, float fYPos)
{
    switch (cSymbol)
    {
    case 'P':
        m_v2PlayerSpawn = sf::Vector2f(fXPos, fYPos);
        return;

    case 'O':
        m_vecPushBlockSpawns.emplace_back(fXPos, fYPos);
        return;

    case 'T':
        AddTileAt(TileType::Solid, fXPos, fYPos);
        AddTileAt(TileType::PressurePlate, fXPos, fYPos);
        return;

    case '.':
    case ' ':
        return;
    }

    bool bValidTile = false;
    const TileType eType = CharToTileType(cSymbol, bValidTile);

    if (bValidTile)
    {
        AddTileAt(eType, fXPos, fYPos);
    }
}

void Level::AddTileAt(TileType eType, float fXPos, float fYPos)
{
    m_vecTiles.emplace_back(
        eType,
        sf::Vector2f(fXPos, fYPos),
        sf::Vector2f(k_fTileSize, k_fTileSize));
}

const sf::Texture* Level::GetTextureForTile(TileType eType, const TextureManager& texManager) const
{
    switch (eType)
    {
    case TileType::Spike:
        return texManager.GetTexture("spike");
    case TileType::Bone:
        return texManager.GetTexture("bone");
    case TileType::Steak:
        return texManager.GetTexture("steak");
    case TileType::Door:
        return texManager.GetTexture("door");
    case TileType::Switch:
        return texManager.GetTexture("switch");
    default:
        return nullptr;
    }
}

void Level::BuildFallbackLevel()
{
    constexpr int k_iFallbackWidth = 20;
    constexpr int k_iFallbackHeight = 10;

    for (int iX = 0; iX < k_iFallbackWidth; ++iX)
    {
        const float fXPos = static_cast<float>(iX) * k_fTileSize;
        AddTileAt(TileType::Solid, fXPos, 0.f);
        AddTileAt(TileType::Solid, fXPos, static_cast<float>(k_iFallbackHeight - 1) * k_fTileSize);
    }

    for (int iY = 0; iY < k_iFallbackHeight; ++iY)
    {
        const float fYPos = static_cast<float>(iY) * k_fTileSize;
        AddTileAt(TileType::Solid, 0.f, fYPos);
        AddTileAt(TileType::Solid, static_cast<float>(k_iFallbackWidth - 1) * k_fTileSize, fYPos);
    }

    m_v2PlayerSpawn = sf::Vector2f(2.f * k_fTileSize, static_cast<float>(k_iFallbackHeight - 2) * k_fTileSize);
}

TileType Level::CharToTileType(char cSymbol, bool& bValidTile) const
{
    bValidTile = true;

    // keep the map text nice and short
    switch (cSymbol)
    {
    case '#':
        return TileType::Solid;
    case '=':
        return TileType::OneWay;
    case 'M':
        return TileType::MovingPlatform;
    case '^':
        return TileType::Spike;
    case 'B':
    case 'K':
        return TileType::Bone;
    case 'H':
        return TileType::Steak;
    case 'D':
        return TileType::Door;
    case 'S':
        return TileType::Switch;
    case 'X':
        return TileType::Barrier;
    case 'Y':
        return TileType::PressureBarrier;
    default:
        bValidTile = false;
        return TileType::Solid;
    }
}
