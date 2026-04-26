#include "MainMenu.hpp"
#include "Application.hpp"
#include "AimTrainer.hpp"

#include <SFML/Window/Mouse.hpp>

MainMenu::MainMenu()
{
    sf::Font* font = Core::Application::Get().GetResourceManager().GetFont("DejaVuSans.ttf");
    m_startGameText.setFont(*font);
    m_startGameText.setCharacterSize(40.f);
    m_startGameText.setFillColor(sf::Color::White);
    m_startGameText.setOutlineColor(sf::Color::Green);
    m_startGameText.setOutlineThickness(0.f);
    m_startGameText.setString("Start Game");
}

MainMenu::~MainMenu()
{
}

void MainMenu::OnEvent(Core::Event& event)
{
    sf::Event& e = event.event;
    if (e.type == sf::Event::MouseButtonReleased)
    {
        if (e.mouseButton.button == sf::Mouse::Left)
            event.isHandled = OnLeftMouseButtonPressed(e);
    }
    else if (e.type == sf::Event::MouseMoved)
    {
        event.isHandled = OnMouseMoved(e);
    }
}

void MainMenu::OnUpdate(sf::Time ts)
{
}

void MainMenu::OnRender(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_startGameText);
}

Core::EventHandled MainMenu::OnLeftMouseButtonPressed(sf::Event& event)
{
    sf::Vector2f mousePos = Core::Application::Get().GetWindow().GetMousePosition();

    if (m_startGameText.getGlobalBounds().contains(mousePos))
    {
        TransitionTo<AimTrainer>();
    }

    return Core::EventHandled::YES;
}

Core::EventHandled MainMenu::OnMouseMoved(sf::Event& event)
{
    static bool isHovered = false;

    sf::Vector2f mousePos = Core::Application::Get().GetWindow().GetMousePosition();

    if (m_startGameText.getGlobalBounds().contains(mousePos))
    {
        if (!isHovered)
        {
            m_startGameText.setOutlineThickness(10.f);
            isHovered = true;
        }
    }
    else if (isHovered)
    {
        m_startGameText.setOutlineThickness(0.f);
        isHovered = false;
    }

    return Core::EventHandled::YES;
}
