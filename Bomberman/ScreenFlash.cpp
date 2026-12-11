#include "ScreenFlash.h"

float ScreenFlash::flashTimer = 0.f;
float ScreenFlash::flashDuration = 0.f;
sf::Color ScreenFlash::flashcolor;
sf::RectangleShape ScreenFlash::rectShape;

void ScreenFlash::init()
{
    flashcolor.a = 0;
    rectShape.setPosition({0.f, 0.f});
    rectShape.setFillColor(flashcolor);
}

void ScreenFlash::update(float dt)
{
    if (flashDuration > 0.f) {
        flashTimer -= dt;
        float percent = flashTimer / flashDuration;
        percent = std::max(percent, 0.f); // f***ing 2ndclamp doesn't work
		percent = std::min(percent, 1.f);
        flashcolor.a = static_cast<std::uint8_t>(percent * 255.f);
    }
    else {
        flashcolor.a = 0;
    }
    rectShape.setFillColor(flashcolor);
}

void ScreenFlash::draw(sf::RenderWindow& window)
{
    rectShape.setSize(sf::Vector2f(window.getSize()));
    window.draw(rectShape);
}

void ScreenFlash::flashStart(float duration, sf::Color color)
{
    flashDuration = duration;
    flashTimer = duration;
    flashcolor = color;
}