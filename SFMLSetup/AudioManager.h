#pragma once
#include <SFML/Audio.hpp>
#include <array>
#include <optional>
#include <string>
#include <unordered_map>

class AudioManager
{
public:
    AudioManager() = default;
    ~AudioManager() = default;

    bool LoadSound(const std::string& strSoundId, const std::string& strFilePath);

    void PlaySound(const std::string& strSoundId);

private:
    std::unordered_map<std::string, sf::SoundBuffer> m_mapBuffers;
    static constexpr std::size_t k_uPoolSize = 16;
    std::array<std::optional<sf::Sound>, k_uPoolSize> m_arrSoundPool;
    std::size_t m_uNextSoundIndex = 0;
};
