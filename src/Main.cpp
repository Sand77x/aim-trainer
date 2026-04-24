#include "Application.hpp"
#include "AimTrainer.hpp"
#include "HUD.hpp"
#include "MainMenu.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/ContextSettings.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowStyle.hpp>

int main() {
    Core::ApplicationSpec appSpec;
    appSpec.name = "Aim Trainer";
    appSpec.windowSpec.width = 1920.f;
    appSpec.windowSpec.height = 1080.f;
    appSpec.windowSpec.isResizable = true;
    appSpec.windowSpec.vsync = false;
    appSpec.windowSpec.isFullscreen = false;

    AimTrainerSpec atSpec;
    atSpec.maxTargets = 20;
    atSpec.spawnEveryMs = sf::milliseconds(300.f);
    atSpec.targetRadius = 80.f;
    atSpec.timeLimitSeconds = sf::seconds(5.f);

    Core::Application application(appSpec);
    application.PushLayer<AimTrainer>(atSpec);
    /*application.PushLayer<MainMenu>();*/
    application.PushLayer<HUD>(atSpec.timeLimitSeconds);

#define USING_I3
#ifdef USING_I3
    application.GetWindow().GetHandle().setPosition(sf::Vector2i(200.f, 100.f));
#endif

    application.Run();

    return 0;
}
