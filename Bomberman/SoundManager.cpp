#include "SoundManager.h"

using namespace sf;

// Constructor
SoundManager::SoundManager() {
    if (bufferDeath.loadFromFile("JellyWobble.wav")) {
        soundDeath->setBuffer(bufferDeath);
    }
    if (bufferBomb.loadFromFile("Blip.wav")) {
        soundBomb->setBuffer(bufferBomb);
    }
    if (bufferExplosion.loadFromFile("Grenade.wav")) {
        soundExplosion->setBuffer(bufferExplosion);
    }
}

void SoundManager::Death()
{
    soundDeath->play();
}

void SoundManager::BombPlanted()
{
    soundBomb->play();
}

void SoundManager::Explosion()
{
    soundExplosion->play();
}