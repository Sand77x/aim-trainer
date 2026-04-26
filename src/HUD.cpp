#include "Application.hpp"
#include "HUD.hpp"

#include <cstdio>
#include <stdio.h>

HUD::HUD(sf::Time timeLimit)
{
    sf::Font* font = Core::Application::GetResourceManager().GetFont("DejaVuSans.ttf");
    m_pointsText.setFont(*font);
    m_pointsText.setPosition(0.f, 0.f);
    m_pointsText.setCharacterSize(50.f);

    float windowWidth = Core::Application::Get().GetWindow().GetWindowSize().x;
    float padding = 5.f;
    m_timerText.setFont(*font);
    m_timerText.setCharacterSize(50.f);
    Reset(timeLimit);
    m_timerText.setPosition(windowWidth - m_timerText.getGlobalBounds().width - padding, 0.f);
}

HUD::~HUD()
{
}

void HUD::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_pointsText);
    target.draw(m_timerText);
}

void HUD::SetTimeLeft(sf::Time time)
{
    snprintf(m_timerBuffer, 64, "%.2f", time.asSeconds());
    m_timerText.setString(m_timerBuffer);
}

void HUD::SetPoints(uint32_t points)
{
    m_pointsText.setString("Points: " + std::to_string(points));
}

void HUD::Reset(sf::Time timeLimit)
{
    SetTimeLeft(timeLimit);
    SetPoints(0);
}
