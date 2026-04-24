#pragma once

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Font.hpp>

#include <string>
#include <unordered_map>

namespace Core {

template <typename T>
struct Resource {
    std::string directory;
    std::unordered_map<std::string, T> map;
};

class ResourceManager {
public:
    ResourceManager();
    ~ResourceManager();

    sf::Texture* GetTexture(std::string name);
    sf::Font* GetFont(std::string name);
    sf::SoundBuffer* GetSoundBuffer(std::string name);
    sf::Music* GetMusic(std::string name);
private:
    Resource<sf::Texture*> m_textures;
    Resource<sf::Font*> m_fonts;
    Resource<sf::SoundBuffer*> m_soundBuffers;
    Resource<sf::Music*> m_music;
};

}
