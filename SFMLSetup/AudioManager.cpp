#include "AudioManager.h"
#include <utility>

bool AudioManager::LoadSound(const std::string& strSoundId, const std::string& strFilePath)
{
    sf::SoundBuffer sndBuffer;

    if (!sndBuffer.loadFromFile(strFilePath))
    {
        return false;
    }

    m_mapBuffers[strSoundId] = std::move(sndBuffer);
    return true;
}

void AudioManager::PlaySound(const std::string& strSoundId)
{
    const auto itBuffer = m_mapBuffers.find(strSoundId);

    if (itBuffer == m_mapBuffers.end())
    {
        return;
    }

    // small pool so quick repeats can overlap without any extra setup
    m_arrSoundPool[m_uNextSoundIndex].emplace(itBuffer->second);
    m_arrSoundPool[m_uNextSoundIndex]->play();

    m_uNextSoundIndex = (m_uNextSoundIndex + 1) % k_uPoolSize;
}
