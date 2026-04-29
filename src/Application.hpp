#pragma once

#include "ResourceManager.hpp"
#include "Window.hpp"
#include "Layer.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Vector2.hpp>

#include <cassert>
#include <memory>
#include <string>

class Game;

namespace Core {

struct ApplicationSpec {
    std::string name = "Application";
    WindowSpec windowSpec;
};

class Application {
public:
    Application(const ApplicationSpec& spec = ApplicationSpec());
    ~Application();

    void Run();
    void Stop();

    void Draw(const sf::Drawable& drawable);

    template<typename TLayer, typename... Args>
    requires(std::is_base_of_v<Layer, TLayer>)
    void PushLayer(Args... args)
    {
        m_layerStack.push_back(std::make_unique<TLayer>(args...));
    }

    template<typename TLayer>
    requires(std::is_base_of_v<Layer, TLayer>)
    void PopLayer()
    {
        for (uint32_t i = 0; i < m_layerStack.size(); i++)
        {
            const auto& layer = m_layerStack[i];
            if (auto casted = dynamic_cast<TLayer*>(layer.get()))
            {
                m_layerStack.erase(m_layerStack.begin() + i);
                break;
            }
        }
    }

    template<typename TLayer>
    requires(std::is_base_of_v<Layer, TLayer>)
    TLayer* GetLayer()
    {
        for (const auto& layer : m_layerStack)
        {
            if (auto casted = dynamic_cast<TLayer*>(layer.get()))
                return casted;
        }

        return nullptr;
    }

    void RaiseEvent(Event& event);

    static Application& Get();
    static sf::Time GetTime();

    Window& GetWindow() const;
    static ResourceManager& GetResourceManager();
private:
    bool m_isRunning = false;

    ApplicationSpec m_spec;
    std::shared_ptr<Window> m_window;
    std::vector<std::unique_ptr<Layer>> m_layerStack;

    friend class Layer;
};

}
