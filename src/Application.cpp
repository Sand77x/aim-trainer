#include "Application.hpp"
#include "ResourceManager.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/Music.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowStyle.hpp>

#include <memory>
#include <ranges>

namespace Core {

static sf::Clock m_clock;
static Application* s_application = nullptr;

static ResourceManager m_resourceManager;

Application::Application(const ApplicationSpec& spec)
: m_spec(spec)
{
    s_application = this;

    if (m_spec.windowSpec.title.empty())
        m_spec.windowSpec.title = m_spec.name;

    m_window = std::make_shared<Window>(m_spec.windowSpec);
    m_window->Create();
}

Application::~Application()
{
    m_window->Destroy();

    s_application = nullptr;
}

void Application::Run()
{
    m_isRunning = true;

    sf::Time lastTime = GetTime();

    Event event;
    while (m_isRunning)
    {
        while (m_window->PollEvents(event))
        {
            RaiseEvent(event);
        }

        if (m_window->ShouldClose())
        {
            Stop();
            break;
        }

        sf::Time currentTime = GetTime();
        sf::Time timeStep = currentTime - lastTime;
        lastTime = currentTime;

        for (const std::unique_ptr<Layer>& layer : m_layerStack)
            layer->OnUpdate(timeStep);

        m_window->Clear();

        for (const std::unique_ptr<Layer>& layer : m_layerStack)
            m_window->Draw(*layer);

        m_window->Update();
    }
}

void Application::Stop()
{
    m_isRunning = false;
}


void Application::Draw(const sf::Drawable& drawable)
{
    m_window->Draw(drawable);
}

void Application::RaiseEvent(Event& event)
{
    event.isHandled = EventHandled::NO;
    for (auto& layer : std::views::reverse(m_layerStack))
    {
        layer->OnEvent(event);
        if (event.isHandled)
            break;
    }
}

Application& Application::Get()
{
    return *s_application;
}

Window& Application::GetWindow() const
{
    return *m_window;
}

sf::Time Application::GetTime()
{
    return m_clock.getElapsedTime();
}

ResourceManager& Application::GetResourceManager()
{
    return m_resourceManager;
}

}
