#pragma once

#include "Layer.hpp"

class MainMenu : public Core::Layer {
public:
    void OnEvent(Core::Event& event) override;

    void OnUpdate(sf::Time ts) override;
    void OnRender() override;
private:
    Core::EventHandled OnEscapeKeyPressed(sf::Event& event);
};
