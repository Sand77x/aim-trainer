#pragma once

#include "UIElement.hpp"

#include <SFML/Graphics/Text.hpp>

#include <memory>

namespace Core {

class UIFactory {
public:
    static std::unique_ptr<UIElement> CreateButton();
    static std::unique_ptr<UIElement> CreateText();
private:
    static sf::Font fontUsed;
};

}
