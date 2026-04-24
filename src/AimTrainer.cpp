#include "Application.hpp"
#include "AimTrainer.hpp"
#include "Event.hpp"
#include "HUD.hpp"
#include "ResourceManager.hpp"
#include "MainMenu.hpp"

#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Mouse.hpp>

#include <cstdlib>
#include <cmath>
#include <unistd.h>

AimTrainer::AimTrainer(const AimTrainerSpec& spec)
: m_spec(spec), m_points(0),
    m_elapsedThisInterval(sf::Time::Zero)
{
    m_targetTexture = Core::Application::GetResourceManager().GetTexture("target.png");

    sf::SoundBuffer* buffer = Core::Application::GetResourceManager().GetSoundBuffer("hit.wav");
    m_hitSound.setBuffer(*buffer);
    m_hitSound.setVolume(50.f);
    m_hitSound.setPitch(0.5f);
}

AimTrainer::~AimTrainer()
{
}

void AimTrainer::OnEvent(Core::Event& event)
{
    sf::Event& e = event.event;
    if (e.type == sf::Event::MouseButtonPressed)
    {
        if (e.mouseButton.button == sf::Mouse::Left)
            event.isHandled = OnLeftMouseButtonPressed(event.event);
    }
    else if (e.type == sf::Event::KeyReleased)
    {
        if (e.key.code == sf::Keyboard::Escape)
            event.isHandled = OnEscapeKeyPressed(event.event);
    }
}

void AimTrainer::OnUpdate(sf::Time ts)
{
    if (!m_isRunning) return;

    m_timeLeft -= ts;
    if (m_timeLeft <= sf::Time::Zero)
    {
        Reset();
        return;
    }

    Core::Application::Get().GetLayer<HUD>()->SetTimeLeft(m_timeLeft);

    m_elapsedThisInterval += ts;
    sf::Time diff = m_elapsedThisInterval - m_spec.spawnEveryMs;

    if (diff >= sf::Time::Zero)
    {
        if (m_targets.size() < m_spec.maxTargets)
        {
            SpawnTarget();
        }
        m_elapsedThisInterval = diff;
    }
}

void AimTrainer::OnRender()
{
    auto& application = Core::Application::Get();
    for (const sf::CircleShape& shape : m_targets)
    {
        application.Draw(shape);
    }
}

Core::EventHandled AimTrainer::OnLeftMouseButtonPressed(sf::Event& event)
{
    if (!m_isRunning) return Core::EventHandled::NO;

    sf::Vector2f mousePos = Core::Application::Get().GetWindow().GetMousePosition();
    for (int32_t i = m_targets.size() - 1; i >= 0; i--)
    {
        sf::Vector2f targetPos = m_targets.at(i).getPosition();

        int32_t dx = targetPos.x - mousePos.x;
        int32_t dy = targetPos.y - mousePos.y;

        if (dx*dx + dy*dy <= m_spec.targetRadius*m_spec.targetRadius)
        {
            m_targets.erase(m_targets.begin() + i);
            m_hitSound.play();

            m_points++;
            Core::Application::Get().GetLayer<HUD>()->SetPoints(m_points);

            break;
        }
    }

    return Core::EventHandled::YES;
}

Core::EventHandled AimTrainer::OnEscapeKeyPressed(sf::Event& event)
{
    TransitionTo<MainMenu>();

    return Core::EventHandled::YES;
}

void AimTrainer::SpawnTarget()
{
    sf::Vector2f windowSize = Core::Application::Get().GetWindow().GetWindowSize();

    float randomX = rand() % static_cast<uint32_t>(windowSize.x - m_spec.targetRadius*2 - m_spec.screenMargin*2) + m_spec.targetRadius + m_spec.screenMargin;
    float randomY = rand() % static_cast<uint32_t>(windowSize.y - m_spec.targetRadius*2 - m_spec.screenMargin*2) + m_spec.targetRadius + m_spec.screenMargin;

    m_targets.push_back(CreateTarget(randomX, randomY));
}

void AimTrainer::Reset()
{
    m_points = 0;
    m_elapsedThisInterval = sf::Time::Zero;
    m_timeLeft = m_spec.timeLimitSeconds;

    m_targets.clear();

    Core::Application::Get().GetLayer<HUD>()->Reset(m_timeLeft);
}

void AimTrainer::Pause()
{
    m_isRunning = false;
}

void AimTrainer::Resume()
{
    m_isRunning = true;
}

sf::CircleShape AimTrainer::CreateTarget(float x, float y)
{
    sf::CircleShape shape(m_spec.targetRadius);
    shape.setOrigin(m_spec.targetRadius, m_spec.targetRadius);
    shape.setPosition(x, y);
    shape.setFillColor(sf::Color::White);
    shape.setTexture(m_targetTexture);

    return shape;
}
