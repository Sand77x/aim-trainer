#include "Application.hpp"
#include "Overlay.hpp"

#include <cstdio>

Overlay::Overlay()
{
    m_music = Core::Application::GetResourceManager().GetMusic("music.wav");
    m_music->setLoop(true);
    m_music->play();

    m_cursor.setRadius(30.f);
    m_cursor.setFillColor(sf::Color::White);
    m_cursor.setOutlineColor(sf::Color::Blue);
    m_cursor.setOutlineThickness(-5.f);
    m_cursor.setOrigin(30.f, 30.f);
}

Overlay::~Overlay()
{
    m_music->stop();
}

void Overlay::OnEvent(Core::Event& event)
{
}

void Overlay::OnUpdate(sf::Time ts)
{
    sf::Vector2f mousePos = Core::Application::Get().GetWindow().GetMousePosition();
    m_cursor.setPosition(mousePos.x, mousePos.y);
}

void Overlay::OnRender(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_cursor);
}
