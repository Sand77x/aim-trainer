#pragma once

#include <SFML/Graphics/Text.hpp>

#include <functional>

namespace Core {

class UIElement : public sf::Drawable {
public:
    enum Alignment {
        NONE, START, END, MIDDLE
    };

    // wrappers for sf::Text methods
    UIElement& SetCharacterSize(uint32_t size);
    UIElement& SetFillColor(sf::Color color);
    UIElement& SetOutlineColor(sf::Color color);
    UIElement& SetOutlineThickness(float thickness);

    // methods for updating position
    UIElement& SetPosition(sf::Vector2f position);
    UIElement& SetHorizontalAlignment(Alignment alignment);
    UIElement& SetVerticalAlignment(Alignment alignment);
    static void SetMargin(sf::Vector2f margin);

    // other methods
    UIElement& SetCallback(std::function<void()> callback);
    UIElement& SetText(const std::string& text);

    // update position
    void Update();
private:
    UIElement(bool isButton);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::Text m_text;
    const bool m_isButton;
    sf::Vector2f m_position;
    std::function<void()> m_callback;

    Alignment m_verticalAlignment = NONE;
    Alignment m_horizontalAlignment = NONE;

    uint32_t m_cachedCount = 0;

    friend class UIFactory;
};

}
