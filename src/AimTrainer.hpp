#pragma once

#include "HUD.hpp"
#include "Layer.hpp"

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Time.hpp>

#include <SFML/Window/Event.hpp>
#include <vector>

struct AimTrainerSpec {
    float screenMargin = 80.f;
    float targetRadius = 100.f;
    uint32_t maxTargets = 10;
    sf::Time spawnEveryMs = sf::milliseconds(500);
    sf::Time timeLimitSeconds = sf::seconds(30.f);
};

class AimTrainer : public Core::Layer {
public:
    AimTrainer(const AimTrainerSpec& spec = AimTrainerSpec());
    ~AimTrainer();

    void OnEvent(Core::Event& event) override;
    void OnUpdate(sf::Time ts) override;

    void Pause();
    void Resume();
    void Reset();
private:
    void OnRender(sf::RenderTarget& target, sf::RenderStates states) const override;

    Core::EventHandled OnLeftMouseButtonPressed(sf::Event& event);
    Core::EventHandled OnEscapeKeyPressed(sf::Event& event);

    void SpawnTarget();
    sf::CircleShape CreateTarget(float x, float y);

    uint32_t GetPoints() const;

    bool m_isRunning = true;
    sf::Time m_elapsedThisInterval;
    sf::Time m_timeLeft;

    uint32_t m_points;
    sf::Sound m_hitSound;
    sf::Texture* m_targetTexture;

    HUD m_hud;

    std::vector<sf::CircleShape> m_targets;

    AimTrainerSpec m_spec;
};
