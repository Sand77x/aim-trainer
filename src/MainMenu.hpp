#pragma once

#include "Layer.hpp"
#include <SFML/Graphics/Text.hpp>

class MainMenu : public Core::Layer {
public:
    MainMenu();
    ~MainMenu();

    void OnEvent(Core::Event& event) override;
    void OnUpdate(sf::Time ts) override;
private:
    void OnRender(sf::RenderTarget& target, sf::RenderStates states) const override;

    Core::EventHandled OnLeftMouseButtonPressed(sf::Event& event);
    Core::EventHandled OnMouseMoved(sf::Event& event);

    sf::Text m_startGameText;
};
