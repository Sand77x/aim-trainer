#pragma once

#include "Event.hpp"

#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

#include <memory>

namespace Core {

class Layer : public sf::Drawable {
public:
    virtual ~Layer() = default;

    virtual void OnEvent(Event& event) {}
    virtual void OnUpdate(sf::Time ts) {}

    template<std::derived_from<Layer> T, typename... Args>
    void TransitionTo(Args&&... args)
    {
        QueueTransition(std::move(std::make_unique<T>(std::forward<Args>(args)...)));
    }
private:
    virtual void OnRender(sf::RenderTarget& target, sf::RenderStates states) const {}

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override
    {
        OnRender(target, states);
    }

    void QueueTransition(std::unique_ptr<Layer> layer);
};

}
