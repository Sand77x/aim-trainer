#pragma once

#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Clock.hpp>

class HUD : public sf::Drawable
{
public:
    HUD(sf::Time timeLimit = sf::seconds(60.f));
    ~HUD();

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    void SetTimeLeft(sf::Time time);
    void SetPoints(uint32_t points);

    void Reset(sf::Time timeLimit);
private:
    sf::Text m_pointsText;
    sf::Text m_timerText;

    char m_timerBuffer[64]; // c style strings for timer
};
