#include "UIFactory.hpp"
#include "HUD.hpp"

#include <SFML/Graphics/RenderTarget.hpp>

#include <cstdio>
#include <stdio.h>

// testing
std::unique_ptr<Core::UIElement> m_sampleText;
std::unique_ptr<Core::UIElement> m_sampleText2;

using Alignment = Core::UIElement::Alignment;

HUD::HUD(sf::Time timeLimit)
{
    Core::UIElement::SetMargin({ 0, 0 });

    m_pointsText = Core::UIFactory::CreateText();
    m_pointsText->SetVerticalAlignment(Alignment::START).SetHorizontalAlignment(Alignment::START);

    m_timerText = Core::UIFactory::CreateText();
    m_timerText->SetVerticalAlignment(Alignment::START).SetHorizontalAlignment(Alignment::END);

    m_sampleText = Core::UIFactory::CreateText();
    m_sampleText->SetText("You can do this!")
        .SetHorizontalAlignment(Alignment::END)
        .SetVerticalAlignment(Alignment::END)
        .SetFillColor(sf::Color::Green);

    m_sampleText2 = Core::UIFactory::CreateText();
    m_sampleText2->SetText("Man wtf!")
        .SetHorizontalAlignment(Alignment::START)
        .SetVerticalAlignment(Alignment::END)
        .SetFillColor(sf::Color::Green);

    Reset(timeLimit);
}

HUD::~HUD()
{
}

void HUD::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(*m_pointsText);
    target.draw(*m_timerText);
    target.draw(*m_sampleText);
    target.draw(*m_sampleText2);
}

void HUD::SetTimeLeft(sf::Time time)
{
    snprintf(m_timerBuffer, 64, "%.2f", time.asSeconds());
    m_timerText->SetText(m_timerBuffer);
}

void HUD::SetPoints(uint32_t points)
{
    m_pointsText->SetText("Points: " + std::to_string(points));
    m_sampleText->SetText(std::string(points, 'a'));
}

void HUD::Reset(sf::Time timeLimit)
{
    SetTimeLeft(timeLimit);
    SetPoints(0);
}
