#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

class TextureManager
{
public:
    TextureManager() = default;
    ~TextureManager() = default;

    bool LoadTexture(const std::string& strTextureId, const std::string& strFilePath);

    const sf::Texture* GetTexture(const std::string& strTextureId) const;

private:
    std::unordered_map<std::string, sf::Texture> m_mapTextures;
};
