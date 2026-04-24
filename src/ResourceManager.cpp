#include "ResourceManager.hpp"

#include <SFML/Audio/Music.hpp>
#include <SFML/Audio/SoundBuffer.hpp>

namespace Core {

ResourceManager::ResourceManager() {
    // textures
    m_textures.directory = "assets/textures";
    m_textures.map.insert({ "target.png", new sf::Texture });

    // fonts
    m_fonts.directory = "assets/fonts";
    m_fonts.map.insert({ "DejaVuSans.ttf", new sf::Font });

    // sounds
    m_soundBuffers.directory = "assets/sounds";
    m_soundBuffers.map.insert({ "hit.wav", new sf::SoundBuffer });

    // music
    m_music.directory = "assets/sounds";
    m_music.map.insert({ "music.wav", new sf::Music });

    for (const auto& res : m_textures.map)
        res.second->loadFromFile(m_textures.directory + "/" + res.first);
    for (const auto& res : m_fonts.map)
        res.second->loadFromFile(m_fonts.directory + "/" + res.first);
    for (const auto& res : m_soundBuffers.map)
        res.second->loadFromFile(m_soundBuffers.directory + "/" + res.first);
    for (const auto& res : m_music.map)
        res.second->openFromFile(m_music.directory + "/" + res.first);
}

ResourceManager::~ResourceManager() {
    for (const auto& res : m_textures.map) delete res.second;
    for (const auto& res : m_fonts.map) delete res.second;
    for (const auto& res : m_soundBuffers.map) delete res.second;
    for (const auto& res : m_music.map) delete res.second;
}

sf::Texture* ResourceManager::GetTexture(std::string name) {
    return m_textures.map.at(name);
}

sf::Font* ResourceManager::GetFont(std::string name) {
    return m_fonts.map.at(name);
}

sf::SoundBuffer* ResourceManager::GetSoundBuffer(std::string name) {
    return m_soundBuffers.map.at(name);
}

sf::Music* ResourceManager::GetMusic(std::string name) {
    return m_music.map.at(name);
}

}
