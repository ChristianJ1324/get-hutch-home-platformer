#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>

class CHelper
{
public:
    CHelper() = default;
    ~CHelper() = default;

    void Tick()
    {
        const float fRawDeltaTime = m_clkGlobal.getElapsedTime().asSeconds();
        m_clkGlobal.restart();

        constexpr float k_fMaxDeltaTime = 1.f / 30.f;

        m_fDeltaTime = std::clamp(fRawDeltaTime, 0.f, k_fMaxDeltaTime);
    }

    float GetDeltaTime() const
    {
        return m_fDeltaTime;
    }

private:
    sf::Clock m_clkGlobal;
    float m_fDeltaTime = 0.f;
};
