#pragma once

#include "Layer.hpp"

#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/CircleShape.hpp>

class Overlay : public Core::Layer
{
public:
    Overlay();
    ~Overlay();

    void OnEvent(Core::Event& event) override;
    void OnUpdate(sf::Time ts) override;
private:
    void OnRender(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::CircleShape m_cursor;

    sf::Music* m_music;
};
