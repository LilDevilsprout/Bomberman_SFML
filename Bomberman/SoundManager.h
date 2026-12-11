#pragma once
#include <iostream>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio/Music.hpp>
#include <vector>

class SoundManager
{
public:
	SoundManager();

	void Death();
	void BombPlanted();
	void Explosion();
	void Music();

private:
	sf::SoundBuffer bufferDeath;
	std::unique_ptr<sf::Sound> soundDeath = std::make_unique<sf::Sound>(bufferDeath);
	sf::SoundBuffer bufferBomb;
	std::unique_ptr<sf::Sound> soundBomb = std::make_unique<sf::Sound>(bufferBomb);
	sf::SoundBuffer bufferExplosion;
	std::unique_ptr<sf::Sound> soundExplosion = std::make_unique<sf::Sound>(bufferExplosion);
	std::unique_ptr<sf::Music> music = std::make_unique<sf::Music>();
};

