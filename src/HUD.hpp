#pragma once

#include "Layer.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Clock.hpp>

class HUD : public Core::Layer
{
public:
    HUD(sf::Time timeLimit);
    ~HUD();

    void OnEvent(Core::Event& event) override;

    void OnUpdate(sf::Time ts) override;
    void OnRender() override;

    void SetTimeLeft(sf::Time time);
    void SetPoints(uint32_t points);

    void Reset(sf::Time timeLimit);
private:
    sf::Text m_pointsText;
    sf::Text m_timerText;
    sf::CircleShape m_cursor;

    char m_timerBuffer[64]; // c style strings for timer
};
