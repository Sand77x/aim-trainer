#include "Application.hpp"
#include "UIElement.hpp"

#include <SFML/Graphics/RenderTarget.hpp>

#include <iostream>

namespace Core {

// only applies if START and END aligned
static sf::Vector2f m_margin = sf::Vector2f(0.f, 0.f);

UIElement::UIElement(bool isButton) : m_isButton(isButton)
{
    m_text.setFont(*Core::Application::GetResourceManager().GetFont("DejaVuSans.ttf"));
    m_text.setCharacterSize(40.f);
    m_text.setFillColor(sf::Color::White);
}

UIElement& UIElement::SetCharacterSize(uint32_t size)
{
    m_text.setCharacterSize(size);
    Update();
    return *this;
}

UIElement& UIElement::SetFillColor(sf::Color color)
{
    m_text.setFillColor(color);
    return *this;
}

UIElement& UIElement::SetOutlineColor(sf::Color color)
{
    m_text.setOutlineColor(color);
    return *this;
}

UIElement& UIElement::SetOutlineThickness(float thickness)
{
    m_text.setOutlineThickness(thickness);
    Update();
    return *this;
}

UIElement& UIElement::SetPosition(sf::Vector2f position)
{
    m_text.setPosition(position);
    m_position = position;
    Update();
    return *this;
}

UIElement& UIElement::SetCallback(std::function<void()> callback)
{
    m_callback = callback;
    return *this;
}

UIElement& UIElement::SetText(const std::string& text)
{
    m_text.setString(text);
    if (text.length() != m_cachedCount)
    {
        m_cachedCount = text.length();
        Update();
    }

    return *this;
}

UIElement& UIElement::SetHorizontalAlignment(Alignment alignment)
{
    m_horizontalAlignment = alignment;
    Update();
    return *this;
}

UIElement& UIElement::SetVerticalAlignment(Alignment alignment)
{
    m_verticalAlignment = alignment;
    Update();
    return *this;
}

void UIElement::SetMargin(sf::Vector2f margin)
{
    m_margin = margin;
}

// automatically called when UIElement changes shape
void UIElement::Update()
{
    sf::FloatRect globalBounds = m_text.getGlobalBounds();
    sf::FloatRect localBounds = m_text.getLocalBounds(); // need this for some reason
    sf::Vector2f position = m_position;
    sf::Vector2f screenDimensions = Core::Application::Get().GetWindow().GetWindowSize();

    if (m_horizontalAlignment == START)
        position.x = m_margin.x;
    else if (m_horizontalAlignment == END)
        position.x = screenDimensions.x - globalBounds.width - localBounds.left - m_margin.x;
    else if (m_horizontalAlignment == MIDDLE)
        position.x = screenDimensions.x/2 - (globalBounds.width + localBounds.left)/2;
    else
        position.x = m_position.x;

    if (m_verticalAlignment == START)
        position.y = m_margin.y;
    else if (m_verticalAlignment == END)
        position.y = screenDimensions.y - globalBounds.height - localBounds.top - m_margin.y;
    else if (m_verticalAlignment == MIDDLE)
        position.y = screenDimensions.y/2 - (globalBounds.height + localBounds.top)/2;
    else
        position.y = m_position.y;

    m_text.setPosition(position);
}

void UIElement::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_text);
}

}
