#pragma once
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

enum class FadeState : uint8_t
{
	FadeIn,
	FadeOut,
};

class ScreenFade
{
	public:
		static void init();
		static void update(float dt);
		static void draw(sf::RenderWindow& window);
		static void fadeIn(float duration, sf::Color color);
		static void instantInToOut(sf::Color color);
		static void fadeOut(float duration);
		static bool _isFinished;
	
	private:
		static float _fadeDuration;
		static float _fadeTimer;
		static sf::Color _fadeColor;
		static sf::RectangleShape _rectShape;
		static FadeState _fadeState;
};
