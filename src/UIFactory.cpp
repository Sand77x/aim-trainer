#include "UIFactory.hpp"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

#include <memory>

namespace Core {

std::unique_ptr<UIElement> UIFactory::CreateText()
{
    return std::unique_ptr<UIElement>(new UIElement(false));
}

std::unique_ptr<UIElement> UIFactory::CreateButton()
{
    return std::unique_ptr<UIElement>(new UIElement(true));
}

}
