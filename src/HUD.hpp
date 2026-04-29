#pragma once

#include "UIElement.hpp"

#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Clock.hpp>

#include <memory>

class HUD : public sf::Drawable
{
public:
    HUD(sf::Time timeLimit = sf::seconds(60.f));
    ~HUD();

    void SetTimeLeft(sf::Time time);
    void SetPoints(uint32_t points);

    void Reset(sf::Time timeLimit);
private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    std::unique_ptr<Core::UIElement> m_pointsText;
    std::unique_ptr<Core::UIElement> m_timerText;

    char m_timerBuffer[64]; // c style strings for timer
};
