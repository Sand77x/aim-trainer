#include "Window.hpp"
#include "Event.hpp"

#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/Window.hpp>
#include <SFML/Window/WindowStyle.hpp>

#include <memory>

namespace Core {

Window::Window(const WindowSpec& spec)
: m_spec(spec)
{
}

Window::~Window()
{
    Destroy();
}

void Window::Create()
{
    m_handle = std::make_unique<sf::RenderWindow>();

    sf::VideoMode videoMode(m_spec.width, m_spec.height);

    uint32_t windowStyle = sf::Style::Titlebar | sf::Style::Close;
    if (m_spec.isFullscreen) windowStyle |= sf::Style::Fullscreen;
    else if (m_spec.isResizable) windowStyle |= sf::Style::Resize;

    m_handle->create(videoMode, m_spec.title, windowStyle);

    m_handle->setMouseCursorVisible(false);
    m_handle->setVerticalSyncEnabled(m_spec.vsync);
    m_handle->setFramerateLimit(60);

    // check if needed
    m_handle->setView(sf::View(sf::FloatRect(0, 0, m_spec.width, m_spec.height)));
}

void Window::Destroy()
{
    if (m_handle && m_handle->isOpen())
        m_handle->close();

    m_handle = nullptr;
}

void Window::Update()
{
    m_handle->display();
}

bool Window::PollEvents(Event& event)
{
    bool res = m_handle->pollEvent(event.event);
    if (!res) return false;

    OnEvent(event);
    return true;
}

void Window::OnEvent(Event& event)
{
    sf::Event& e = event.event;
    if (e.type == sf::Event::Closed)
        event.isHandled = OnWindowClosed(event.event);
    else if (e.type == sf::Event::Resized)
        event.isHandled = OnWindowResized(event.event);
}

void Window::Clear()
{
    m_handle->clear(sf::Color::Black);
}

void Window::Draw(const sf::Drawable& drawable) const
{
    m_handle->draw(drawable);
}

sf::Vector2f Window::GetMousePosition() const
{
    return m_handle->mapPixelToCoords(sf::Mouse::getPosition(*m_handle));
}

sf::Vector2f Window::GetWindowSize() const
{
    return m_handle->getView().getSize();
}

bool Window::ShouldClose() const
{
    return m_shouldClose;
}

sf::RenderWindow& Window::GetHandle() const
{
    return *m_handle.get();
}

EventHandled Window::OnWindowResized(sf::Event& event)
{
    uint32_t width = event.size.width;
    uint32_t height = event.size.height;

    sf::View view = m_handle->getView();
    float widthRatio = width/static_cast<float>(height);
    float heightRatio = height/static_cast<float>(width);

    float originalWidthRatio = m_spec.width/m_spec.height;
    float originalHeightRatio = m_spec.height/m_spec.width;

    if (widthRatio >= originalWidthRatio)
    {
        float widthPercent = originalWidthRatio/widthRatio;
        view.setViewport(sf::FloatRect({(1-widthPercent)/2.f, 0.f}, {widthPercent, 1.f}));
    }
    else
    {
        float heightPercent = originalHeightRatio/heightRatio;
        view.setViewport(sf::FloatRect({0.f, (1-heightPercent)/2.f}, {1.f, heightPercent}));
    }

    m_handle->setView(view);
    return EventHandled::YES;
}

EventHandled Window::OnWindowClosed(sf::Event& event)
{
    m_shouldClose = true;
    return EventHandled::NO;
}

}
