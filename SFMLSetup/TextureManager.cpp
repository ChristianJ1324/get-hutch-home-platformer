#include "TextureManager.h"
#include <utility>

bool TextureManager::LoadTexture(const std::string& strTextureId, const std::string& strFilePath)
{
    sf::Texture texLoaded;

    if (!texLoaded.loadFromFile(strFilePath))
    {
        return false;
    }

    m_mapTextures[strTextureId] = std::move(texLoaded);
    return true;
}

const sf::Texture* TextureManager::GetTexture(const std::string& strTextureId) const
{
    if (const auto itTexture = m_mapTextures.find(strTextureId); itTexture != m_mapTextures.end())
    {
        return &(itTexture->second);
    }

    // missing textures just fall back to the plain tile colours
    return nullptr;
}
