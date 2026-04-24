#pragma once

#include "Event.hpp"

#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#include <memory>
#include <string>

namespace Core {

struct WindowSpec {
    std::string title;
    float width = 1280;
    float height = 960;
    bool isFullscreen = true;
    bool isResizable = false;
    bool vsync = true;
};

class Window {
public:
    Window(const WindowSpec& spec = WindowSpec());
    ~Window();

    void Create();
    void Destroy();
    void Update();

    void Clear(); // see if needed
    void Draw(const sf::Drawable& drawable) const;

    bool PollEvents(Event& event);

    sf::Vector2f GetMousePosition() const;
    sf::Vector2f GetWindowSize() const;
    bool ShouldClose() const;

    sf::RenderWindow& GetHandle() const;
private:
    void OnEvent(Event& event);

    Core::EventHandled OnWindowClosed(sf::Event& event);
    Core::EventHandled OnWindowResized(sf::Event& event);

    bool m_shouldClose = false;
    WindowSpec m_spec;
    std::unique_ptr<sf::RenderWindow> m_handle = nullptr;
};

}
