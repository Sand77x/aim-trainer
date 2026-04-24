#pragma once

#include <SFML/Window/Event.hpp>

namespace Core {

enum EventHandled {
    YES = true,
    NO = false,
};

struct Event {
    sf::Event event;
    Core::EventHandled isHandled = Core::EventHandled::NO;
};

}
