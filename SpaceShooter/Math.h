#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;
class Math
{
public:
	const static bool isIntersected(FloatRect sprite1, FloatRect sprite2);
	static bool isContaining(Vector2i source, RectangleShape target);
};

