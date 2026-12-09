#include "ScreenFade.h"

float ScreenFade::_fadeDuration = 0.f;
float ScreenFade::_fadeTimer = 0.f;
bool ScreenFade::_isFinished = true;
sf::Color ScreenFade::_fadeColor;
sf::RectangleShape ScreenFade::_rectShape;
FadeState ScreenFade::_fadeState;

void ScreenFade::init()
{
	_fadeState = FadeState::FadeOut;
	_fadeColor.a = 0;
	_rectShape.setPosition({ 0.f, 0.f });
	_rectShape.setFillColor(_fadeColor);
}

void ScreenFade::update(float dt)
{
	switch (_fadeState)
	{
	case FadeState::FadeIn:
		if (_fadeTimer < _fadeDuration)
		{
			_fadeTimer += dt;
			float percent = _fadeTimer / _fadeDuration;
			percent = std::max(percent, 0.f); // f***ing clamp doesn't work
			percent = std::min(percent, 1.f);
			_fadeColor.a = static_cast<std::uint8_t>(percent * 255.f);
		}
		else
		{
			_fadeColor.a = 255;
			fadeOut(1.f);
		}
		break;

	case FadeState::FadeOut:
		if (_fadeTimer < _fadeDuration)
		{
			_fadeTimer += dt;
			float percent = 1.f - (_fadeTimer / _fadeDuration);
			percent = std::max(percent, 0.f); // f***ing clamp doesn't work
			percent = std::min(percent, 1.f);
			_fadeColor.a = static_cast<std::uint8_t>(percent * 255.f);
		}
		else
		{
			_fadeColor.a = 0;
			_isFinished = true;
		}
		break;

	default:
		break;
	}
	_rectShape.setFillColor(_fadeColor);

}

void ScreenFade::draw(sf::RenderWindow& window)
{
	_rectShape.setSize(sf::Vector2f(window.getSize()));
	window.draw(_rectShape);
}

void ScreenFade::fadeIn(float duration, sf::Color color)
{
	if (_fadeState == FadeState::FadeIn) return;
	_fadeTimer = 0.f;
	_fadeDuration = duration;
	_fadeColor = color;
	_fadeColor.a = 0;
	_rectShape.setFillColor(_fadeColor);
	_fadeState = FadeState::FadeIn;
}

// possible avec un pointeur de fonction
void ScreenFade::instantInToOut(sf::Color color)
{
	if (_fadeState == FadeState::FadeIn) return;
	_fadeTimer = 1;
	_fadeDuration = 0;
	_fadeColor = color;
	_fadeColor.a = 255;
	_rectShape.setFillColor(_fadeColor);
	_fadeState = FadeState::FadeIn;
}

void ScreenFade::fadeOut(float duration)
{
	if (_fadeState == FadeState::FadeOut) return;
	_fadeTimer = 0.f;
	_fadeDuration = duration;
	_fadeState = FadeState::FadeOut;
	_rectShape.setFillColor(_fadeColor);
	_isFinished = false;
}