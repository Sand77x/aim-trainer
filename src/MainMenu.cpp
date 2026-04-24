#include "MainMenu.hpp"
#include "AimTrainer.hpp"
#include "Application.hpp"

void MainMenu::OnEvent(Core::Event& event)
{
    sf::Event& e = event.event;
    if (e.type == sf::Event::KeyReleased)
    {
        if (e.key.code == sf::Keyboard::Escape)
            event.isHandled = OnEscapeKeyPressed(e);
    }
}

static sf::Color color = sf::Color::Cyan;
static sf::CircleShape funnyCircle(100.f);

void MainMenu::OnUpdate(sf::Time ts)
{
    color.g++;
    funnyCircle.setFillColor(color);
}

void MainMenu::OnRender()
{
    Core::Application::Get().Draw(funnyCircle);
}

Core::EventHandled MainMenu::OnEscapeKeyPressed(sf::Event& event)
{
    TransitionTo<AimTrainer>();

    return Core::EventHandled::YES;
}
